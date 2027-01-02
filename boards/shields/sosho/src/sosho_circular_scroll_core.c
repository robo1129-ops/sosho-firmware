#include "sosho_circular_scroll_core.h"

#include <stdlib.h>
#include <string.h>

/* Default Cirque active window: x 128..1920, y 64..1472, round overlay. */
#define CENTER_X 1024
#define CENTER_Y 768
#define RADIUS_X 896
#define RADIUS_Y 704

/* Positions below are normalised so that the rim is at radius 1000. */
#define RING_START 720     /* a touch outside this can start scrolling */
#define CENTER_DEAD 180    /* angle is too unstable this close to centre */
#define DECIDE_DISTANCE 90 /* movement needed to choose scroll or pointer */
#define STEP_ANGLE 180     /* 18 degrees per wheel notch: 20 per turn */
#define MAX_ANGLE_JUMP 900

#define POINTER_DIVIDER 2  /* absolute counts per pointer count */
#define MAX_RAW_JUMP 400
#define TAP_MS 200
#define TAP_RAW_DISTANCE 60
#define DRAG_WAIT_MS 180
#define LOST_LIFT_MS 300
/* Pressure (0..63) needed to start a touch, and to keep one going. A finger
 * hovering just above the pad reports small values that must be ignored. */
#define TOUCH_Z 10
#define RELEASE_Z 5

static int32_t norm_x(int32_t x) { return (x - CENTER_X) * 1000 / RADIUS_X; }
static int32_t norm_y(int32_t y) { return (y - CENTER_Y) * 1000 / RADIUS_Y; }

static bool farther_than(int32_t x, int32_t y, int32_t distance) {
    return (int64_t)x * x + (int64_t)y * y >= (int64_t)distance * distance;
}

/* atan2 in tenths of a degree, accurate to about 0.3 degrees. */
static int32_t angle_of(int32_t y, int32_t x) {
    int32_t ax = abs(x), ay = abs(y);
    int32_t big = ax > ay ? ax : ay;
    int32_t small = ax > ay ? ay : ax;

    if (big == 0) {
        return 0;
    }
    /* atan(q) ~= 45q + 15.6q(1 - q) degrees, for q in 0..1 */
    int32_t q = small * 1000 / big;
    int32_t a = (450 * q + 156 * q / 1000 * (1000 - q)) / 1000;

    if (ay > ax) {
        a = 900 - a;
    }
    if (x < 0) {
        a = 1800 - a;
    }
    return y < 0 ? -a : a;
}

static int32_t wrap_angle(int32_t a) {
    if (a > 1800) {
        return a - 3600;
    }
    return a < -1800 ? a + 3600 : a;
}

static void button(struct sosho_cs_output *out, uint8_t value) {
    if (out->button_count < sizeof(out->buttons)) {
        out->buttons[out->button_count++] = value;
    }
}

static int32_t scaled(int32_t delta, int32_t *rem) {
    int32_t total = delta + *rem;
    int32_t result = total / POINTER_DIVIDER;

    *rem = total - result * POINTER_DIVIDER;
    return result;
}

static void turn(struct sosho_cs_state *s, int32_t x, int32_t y, struct sosho_cs_output *out) {
    int32_t nx = norm_x(x), ny = norm_y(y);

    if (!farther_than(nx, ny, CENTER_DEAD)) {
        s->have_angle = false;
        return;
    }

    int32_t angle = angle_of(ny, nx);
    if (s->have_angle) {
        int32_t delta = wrap_angle(angle - s->angle);
        if (abs(delta) <= MAX_ANGLE_JUMP) {
            s->angle_sum += delta;
        }
    }
    s->angle = angle;
    s->have_angle = true;

    int32_t notches = s->angle_sum / STEP_ANGLE;
    s->angle_sum -= notches * STEP_ANGLE;
    /* Clockwise scrolls down, which is a negative HID wheel value. */
    out->wheel = -notches;
}

static void lift(struct sosho_cs_state *s, uint32_t now_ms, bool may_tap,
                 struct sosho_cs_output *out) {
    bool tap = may_tap && s->mode != SOSHO_CS_SCROLL && now_ms - s->down_ms <= TAP_MS &&
               s->travel <= TAP_RAW_DISTANCE;

    if (s->dragging) {
        button(out, 0);
        if (tap) { /* second quick tap: a double click */
            button(out, 1);
            button(out, 0);
        }
        s->button_held = false;
        s->dragging = false;
    } else if (tap) {
        button(out, 1);
        s->button_held = true;
        s->release_ms = now_ms + DRAG_WAIT_MS;
    }
    s->mode = SOSHO_CS_IDLE;
}

void sosho_cs_sample(struct sosho_cs_state *s, int32_t x, int32_t y, int32_t z, uint32_t now_ms,
                     struct sosho_cs_output *out) {
    memset(out, 0, sizeof(*out));

    if (z < (s->mode == SOSHO_CS_IDLE ? TOUCH_Z : RELEASE_Z)) {
        if (s->mode != SOSHO_CS_IDLE) {
            lift(s, now_ms, true, out);
        }
        return;
    }
    if (x <= 0 || y <= 0) {
        return;
    }
    s->sample_ms = now_ms;

    if (s->mode == SOSHO_CS_IDLE) {
        s->start_x = s->last_x = x;
        s->start_y = s->last_y = y;
        s->down_ms = now_ms;
        s->travel = 0;
        s->rem_x = s->rem_y = 0;
        s->angle_sum = 0;
        s->have_angle = false;
        if (s->button_held) { /* touch right after a tap: drag, never scroll */
            s->dragging = true;
            s->mode = SOSHO_CS_POINTER;
        } else {
            s->mode = farther_than(norm_x(x), norm_y(y), RING_START) ? SOSHO_CS_PENDING
                                                                     : SOSHO_CS_POINTER;
        }
        return;
    }

    int32_t from_x = x - s->start_x, from_y = y - s->start_y;
    while (farther_than(from_x, from_y, s->travel + 1)) {
        s->travel++;
    }

    if (s->mode == SOSHO_CS_PENDING) {
        int32_t sx = norm_x(s->start_x), sy = norm_y(s->start_y);
        int32_t mx = norm_x(x) - sx, my = norm_y(y) - sy;

        if (!farther_than(mx, my, DECIDE_DISTANCE)) {
            return;
        }
        int64_t radial = (int64_t)mx * sx + (int64_t)my * sy;
        int64_t tangential = (int64_t)my * sx - (int64_t)mx * sy;
        if (llabs(tangential) >= llabs(radial)) {
            s->mode = SOSHO_CS_SCROLL;
            s->angle = angle_of(sy, sx);
            s->have_angle = true;
        } else {
            s->mode = SOSHO_CS_POINTER; /* last_x/y still hold the first contact */
        }
    }

    if (s->mode == SOSHO_CS_SCROLL) {
        turn(s, x, y, out);
    } else {
        int32_t dx = x - s->last_x, dy = y - s->last_y;

        if (abs(dx) <= MAX_RAW_JUMP && abs(dy) <= MAX_RAW_JUMP) {
            out->dx = scaled(dx, &s->rem_x);
            out->dy = scaled(dy, &s->rem_y);
        }
    }
    s->last_x = x;
    s->last_y = y;
}

void sosho_cs_tick(struct sosho_cs_state *s, uint32_t now_ms, struct sosho_cs_output *out) {
    memset(out, 0, sizeof(*out));

    if (s->mode != SOSHO_CS_IDLE) {
        if (now_ms - s->sample_ms >= LOST_LIFT_MS) {
            lift(s, now_ms, false, out);
        }
    } else if (s->button_held && (int32_t)(now_ms - s->release_ms) >= 0) {
        s->button_held = false;
        button(out, 0);
    }
}

uint32_t sosho_cs_next_tick(const struct sosho_cs_state *s, uint32_t now_ms) {
    uint32_t due;

    if (s->mode != SOSHO_CS_IDLE) {
        due = s->sample_ms + LOST_LIFT_MS;
    } else if (s->button_held) {
        due = s->release_ms;
    } else {
        return 0;
    }
    return (int32_t)(due - now_ms) > 0 ? due - now_ms : 1;
}
