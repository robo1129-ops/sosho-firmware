/*
 * Virtual input device for the SO-SHO trackpad. It reads absolute samples from
 * the Cirque Pinnacle and reports pointer, wheel and button events, so the
 * gesture is resolved on this half before anything crosses the split link.
 */
#define DT_DRV_COMPAT sosho_input_circular_scroll

#include <zephyr/device.h>
#include <zephyr/dt-bindings/input/input-event-codes.h>
#include <zephyr/input/input.h>
#include <zephyr/kernel.h>
#include <zephyr/sys/util.h>

#include "sosho_circular_scroll_core.h"

BUILD_ASSERT(DT_NUM_INST_STATUS_OKAY(DT_DRV_COMPAT) == 1, "one circular scroll pad only");

static const struct device *const self = DEVICE_DT_INST_GET(0);
static struct sosho_cs_state state;
static int32_t sample_x, sample_y;
static void tick(struct k_work *work);
/* Statically initialised: samples may arrive as soon as the pad starts. */
static K_WORK_DELAYABLE_DEFINE(tick_work, tick);
static K_MUTEX_DEFINE(lock);

/* Called with the lock held. Never blocks: this may run on the input thread. */
static void report(const struct sosho_cs_output *out) {
    if (out->dx != 0 || out->dy != 0) {
        input_report_rel(self, INPUT_REL_X, out->dx, false, K_NO_WAIT);
        input_report_rel(self, INPUT_REL_Y, out->dy, true, K_NO_WAIT);
    }
    if (out->wheel != 0) {
        input_report_rel(self, INPUT_REL_WHEEL, out->wheel, true, K_NO_WAIT);
    }
    for (uint8_t i = 0; i < out->button_count; i++) {
        /* Losing a button release would leave the button stuck down. */
        input_report_key(self, INPUT_BTN_0, out->buttons[i], true, K_MSEC(5));
    }

    uint32_t delay = sosho_cs_next_tick(&state, k_uptime_get_32());
    if (delay != 0) {
        k_work_reschedule(&tick_work, K_MSEC(delay));
    }
}

static void tick(struct k_work *work) {
    struct sosho_cs_output out;

    ARG_UNUSED(work);
    k_mutex_lock(&lock, K_FOREVER);
    sosho_cs_tick(&state, k_uptime_get_32(), &out);
    report(&out);
    k_mutex_unlock(&lock);
}

static void on_sample(struct input_event *event, void *user_data) {
    struct sosho_cs_output out;

    ARG_UNUSED(user_data);
    if (event->type != INPUT_EV_ABS) {
        return;
    }
    if (event->code == INPUT_ABS_X) {
        sample_x = event->value;
    } else if (event->code == INPUT_ABS_Y) {
        sample_y = event->value;
    } else if (event->code == INPUT_ABS_Z) { /* last event of a sample */
        k_mutex_lock(&lock, K_FOREVER);
        sosho_cs_sample(&state, sample_x, sample_y, event->value, k_uptime_get_32(), &out);
        report(&out);
        k_mutex_unlock(&lock);
    }
}

INPUT_CALLBACK_DEFINE(DEVICE_DT_GET(DT_INST_PHANDLE(0, source)), on_sample, NULL);

/* After the Pinnacle (CONFIG_INPUT_INIT_PRIORITY, 50), which it depends on. */
DEVICE_DT_INST_DEFINE(0, NULL, NULL, NULL, NULL, POST_KERNEL, 60, NULL);
