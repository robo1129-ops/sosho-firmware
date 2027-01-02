/*
 * Circular ("wheel pad") scrolling for a round absolute-mode touch pad.
 * Plain C with no Zephyr dependency, so it can be tested on its own.
 */
#pragma once

#include <stdbool.h>
#include <stdint.h>

enum sosho_cs_mode {
    SOSHO_CS_IDLE,
    SOSHO_CS_PENDING, /* touched the outer ring, direction not known yet */
    SOSHO_CS_POINTER,
    SOSHO_CS_SCROLL,  /* stays until the finger is lifted */
};

struct sosho_cs_state {
    enum sosho_cs_mode mode;
    int32_t start_x, start_y;
    int32_t last_x, last_y;
    int32_t angle; /* tenths of a degree, clockwise on screen */
    int32_t angle_sum;
    int32_t rem_x, rem_y;
    int32_t travel; /* furthest raw distance from the first contact */
    uint32_t down_ms, sample_ms, release_ms;
    bool have_angle;
    bool button_held; /* tapped: button stays down waiting for a drag */
    bool dragging;
};

struct sosho_cs_output {
    int32_t dx, dy, wheel;
    uint8_t buttons[3]; /* button states to report, in order */
    uint8_t button_count;
};

/* Feed one absolute sample. z == 0 means the finger is not on the pad. */
void sosho_cs_sample(struct sosho_cs_state *s, int32_t x, int32_t y, int32_t z, uint32_t now_ms,
                     struct sosho_cs_output *out);

/* Handle timeouts: a tap's button release, or samples that stopped arriving. */
void sosho_cs_tick(struct sosho_cs_state *s, uint32_t now_ms, struct sosho_cs_output *out);

/* Milliseconds until sosho_cs_tick() is needed, or 0 for never. */
uint32_t sosho_cs_next_tick(const struct sosho_cs_state *s, uint32_t now_ms);
