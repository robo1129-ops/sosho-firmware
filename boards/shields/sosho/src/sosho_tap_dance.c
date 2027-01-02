/*
 * Tap dance whose definitions can be changed from the web editor.
 *
 * ZMK's tap dance is fixed in the devicetree, so this behavior reads its
 * actions from settings instead: one, two or three taps, and hold.
 */
#define DT_DRV_COMPAT sosho_behavior_runtime_tap_dance

#include <errno.h>
#include <string.h>

#include <zephyr/device.h>
#include <zephyr/kernel.h>
#include <zephyr/settings/settings.h>
#include <zephyr/sys/byteorder.h>
#include <zephyr/sys/util.h>

#include <drivers/behavior.h>
#include <zmk/behavior.h>
#include <zmk/event_manager.h>
#include <zmk/events/position_state_changed.h>

#include "sosho_tap_dance.h"

#define KIND_NONE 0
#define KIND_KEY 1
#define KIND_MOMENTARY_LAYER 2
#define KIND_TOGGLE_LAYER 3
#define HOLD 3
#define ACTIVE_DANCES 4

static uint8_t blobs[SOSHO_MAX_TAP_DANCES][SOSHO_TAP_DANCE_BLOB_SIZE];
static bool defined[SOSHO_MAX_TAP_DANCES];

static const char *const keys[SOSHO_MAX_TAP_DANCES] = {
    "sosho_td/0", "sosho_td/1", "sosho_td/2", "sosho_td/3",
    "sosho_td/4", "sosho_td/5", "sosho_td/6", "sosho_td/7",
};

static bool valid_blob(uint8_t id, const uint8_t *data, uint16_t length) {
    if (data == NULL || length != SOSHO_TAP_DANCE_BLOB_SIZE || data[0] != 'T' || data[1] != id) {
        return false;
    }
    uint16_t term = sys_get_le16(&data[2]);
    if (term < 50 || term > 1000) {
        return false;
    }
    for (int i = 0; i < 4; i++) {
        if (data[4 + i * 5] > KIND_TOGGLE_LAYER) {
            return false;
        }
    }
    return true;
}

static int settings_set(const char *name, size_t length, settings_read_cb read_cb, void *cb_arg) {
    if (name == NULL || name[0] < '0' || name[0] >= '0' + SOSHO_MAX_TAP_DANCES || name[1] != '\0' ||
        length != SOSHO_TAP_DANCE_BLOB_SIZE) {
        return -ENOENT;
    }
    uint8_t id = name[0] - '0';
    uint8_t data[SOSHO_TAP_DANCE_BLOB_SIZE];
    if (read_cb(cb_arg, data, sizeof(data)) != sizeof(data) || !valid_blob(id, data, sizeof(data))) {
        return -EINVAL;
    }
    memcpy(blobs[id], data, sizeof(data));
    defined[id] = true;
    return 0;
}

SETTINGS_STATIC_HANDLER_DEFINE(sosho_td, "sosho_td", NULL, settings_set, NULL, NULL);

int sosho_tap_dance_set(uint8_t id, const uint8_t *data, uint16_t length) {
    if (id >= SOSHO_MAX_TAP_DANCES || !valid_blob(id, data, length)) {
        return -EINVAL;
    }
    memcpy(blobs[id], data, length);
    defined[id] = true;
    return settings_save_one(keys[id], blobs[id], length);
}

int sosho_tap_dance_get(uint8_t id, uint8_t *dst, uint16_t capacity, uint16_t *length) {
    if (id >= SOSHO_MAX_TAP_DANCES || capacity < SOSHO_TAP_DANCE_BLOB_SIZE) {
        return -EINVAL;
    }
    *length = defined[id] ? SOSHO_TAP_DANCE_BLOB_SIZE : 0;
    memcpy(dst, blobs[id], *length);
    return 0;
}

int sosho_tap_dance_delete(uint8_t id) {
    if (id >= SOSHO_MAX_TAP_DANCES) {
        return -EINVAL;
    }
    defined[id] = false;
    int err = settings_delete(keys[id]);
    return err == -ENOENT ? 0 : err;
}

struct action {
    uint8_t kind;
    uint32_t param;
};

struct dance {
    bool used;
    bool pressed;
    /* An action is held down until the key is released. */
    bool holding;
    uint8_t id;
    uint8_t count;
    struct action held;
    struct zmk_behavior_binding_event event;
    struct k_work_delayable timer;
};

static struct dance dances[ACTIVE_DANCES];

static struct action action_at(uint8_t id, int slot) {
    const uint8_t *entry = &blobs[id][4 + slot * 5];
    return (struct action){.kind = entry[0], .param = sys_get_le32(&entry[1])};
}

static uint16_t term_of(uint8_t id) { return sys_get_le16(&blobs[id][2]); }

static uint8_t max_taps(uint8_t id) {
    for (int slot = 2; slot > 0; slot--) {
        if (action_at(id, slot).kind != KIND_NONE) {
            return slot + 1;
        }
    }
    return 1;
}

static void invoke(const struct dance *dance, struct action action, bool pressed) {
    if (action.kind == KIND_NONE) {
        return;
    }
    struct zmk_behavior_binding binding = {.param1 = action.param};
    if (action.kind == KIND_KEY) {
        binding.behavior_dev = DEVICE_DT_NAME(DT_INST(0, zmk_behavior_key_press));
    } else if (action.kind == KIND_MOMENTARY_LAYER) {
        binding.behavior_dev = DEVICE_DT_NAME(DT_INST(0, zmk_behavior_momentary_layer));
    } else {
        binding.behavior_dev = DEVICE_DT_NAME(DT_INST(0, zmk_behavior_toggle_layer));
    }
    struct zmk_behavior_binding_event event = dance->event;
    event.timestamp = k_uptime_get();
    zmk_behavior_invoke_binding(&binding, event, pressed);
}

/* Send the action for the number of taps so far. If that number has no action,
 * repeat the single-tap action that many times. */
static void tap(const struct dance *dance, bool keep_down) {
    struct action action = action_at(dance->id, dance->count - 1);
    int times = 1;
    if (action.kind == KIND_NONE) {
        action = action_at(dance->id, 0);
        times = dance->count;
    }
    for (int i = 0; i < times; i++) {
        invoke(dance, action, true);
        if (!keep_down || i < times - 1) {
            invoke(dance, action, false);
        }
    }
    if (keep_down) {
        ((struct dance *)dance)->held = action;
    }
}

static void engage(struct dance *dance) {
    struct action hold = action_at(dance->id, HOLD);
    dance->holding = true;
    if (hold.kind != KIND_NONE && dance->count == 1) {
        dance->held = hold;
        invoke(dance, hold, true);
    } else {
        tap(dance, true);
    }
}

static void finish(struct dance *dance) {
    k_work_cancel_delayable(&dance->timer);
    dance->used = false;
}

static void resolve(struct dance *dance) {
    k_work_cancel_delayable(&dance->timer);
    if (dance->pressed) {
        engage(dance);
    } else {
        tap(dance, false);
        finish(dance);
    }
}

static void timer_expired(struct k_work *work) {
    struct dance *dance = CONTAINER_OF(k_work_delayable_from_work(work), struct dance, timer);
    if (dance->used && !dance->holding) {
        resolve(dance);
    }
}

static struct dance *find(uint32_t position) {
    for (int i = 0; i < ACTIVE_DANCES; i++) {
        if (dances[i].used && dances[i].event.position == position) {
            return &dances[i];
        }
    }
    return NULL;
}

static int pressed(struct zmk_behavior_binding *binding, struct zmk_behavior_binding_event event) {
    uint32_t id = binding->param1;
    if (id >= SOSHO_MAX_TAP_DANCES || !defined[id]) {
        return ZMK_BEHAVIOR_OPAQUE;
    }

    struct dance *dance = find(event.position);
    if (dance == NULL) {
        for (int i = 0; i < ACTIVE_DANCES && dance == NULL; i++) {
            if (!dances[i].used) {
                dance = &dances[i];
            }
        }
        if (dance == NULL) {
            return ZMK_BEHAVIOR_OPAQUE;
        }
        dance->used = true;
        dance->holding = false;
        dance->id = id;
        dance->count = 0;
    }
    dance->event = event;
    dance->pressed = true;
    dance->count++;

    /* Nothing longer to wait for: act at once so the last tap has no delay. */
    if (dance->count >= max_taps(dance->id) &&
        !(dance->count == 1 && action_at(dance->id, HOLD).kind != KIND_NONE)) {
        k_work_cancel_delayable(&dance->timer);
        dance->holding = true;
        tap(dance, true);
    } else {
        k_work_reschedule(&dance->timer, K_MSEC(term_of(dance->id)));
    }
    return ZMK_BEHAVIOR_OPAQUE;
}

static int released(struct zmk_behavior_binding *binding, struct zmk_behavior_binding_event event) {
    ARG_UNUSED(binding);
    struct dance *dance = find(event.position);
    if (dance == NULL) {
        return ZMK_BEHAVIOR_OPAQUE;
    }
    dance->pressed = false;
    if (dance->holding) {
        invoke(dance, dance->held, false);
        finish(dance);
    } else if (dance->count >= max_taps(dance->id)) {
        tap(dance, false);
        finish(dance);
    } else {
        k_work_reschedule(&dance->timer, K_MSEC(term_of(dance->id)));
    }
    return ZMK_BEHAVIOR_OPAQUE;
}

/* Another key decides a pending dance before that key is handled. The shield
 * sources are linked ahead of the keymap, so this listener runs first. */
static int position_listener(const zmk_event_t *eh) {
    const struct zmk_position_state_changed *ev = as_zmk_position_state_changed(eh);
    if (ev == NULL || !ev->state) {
        return ZMK_EV_EVENT_BUBBLE;
    }
    for (int i = 0; i < ACTIVE_DANCES; i++) {
        if (dances[i].used && !dances[i].holding && dances[i].event.position != ev->position) {
            resolve(&dances[i]);
        }
    }
    return ZMK_EV_EVENT_BUBBLE;
}

ZMK_LISTENER(sosho_tap_dance, position_listener);
ZMK_SUBSCRIPTION(sosho_tap_dance, zmk_position_state_changed);

#if IS_ENABLED(CONFIG_ZMK_BEHAVIOR_METADATA)
#define VALUE(n) {.display_name = "Tap Dance " #n, .type = BEHAVIOR_PARAMETER_VALUE_TYPE_VALUE, .value = n}
static const struct behavior_parameter_value_metadata dance_values[] = {
    VALUE(0), VALUE(1), VALUE(2), VALUE(3), VALUE(4), VALUE(5), VALUE(6), VALUE(7),
};
static const struct behavior_parameter_metadata_set dance_set = {
    .param1_values = dance_values,
    .param1_values_len = ARRAY_SIZE(dance_values),
};
static const struct behavior_parameter_metadata dance_metadata = {.sets_len = 1, .sets = &dance_set};
#endif

static const struct behavior_driver_api dance_api = {
    .binding_pressed = pressed,
    .binding_released = released,
#if IS_ENABLED(CONFIG_ZMK_BEHAVIOR_METADATA)
    .parameter_metadata = &dance_metadata,
#endif
};

static int dance_init(const struct device *dev) {
    ARG_UNUSED(dev);
    for (int i = 0; i < ACTIVE_DANCES; i++) {
        k_work_init_delayable(&dances[i].timer, timer_expired);
    }
    return 0;
}

BEHAVIOR_DT_INST_DEFINE(0, dance_init, NULL, NULL, NULL, POST_KERNEL,
                        CONFIG_KERNEL_INIT_PRIORITY_DEFAULT, &dance_api);
