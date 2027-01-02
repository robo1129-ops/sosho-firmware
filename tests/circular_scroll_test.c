/* Host or simulator test for the circular scroll gesture. */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../boards/shields/sosho/src/sosho_circular_scroll_core.h"

static int failures;
#define CHECK(cond)                                                                                \
    do {                                                                                           \
        if (!(cond)) {                                                                             \
            printf("FAIL line %d: %s\n", __LINE__, #cond);                                         \
            failures++;                                                                            \
        }                                                                                          \
    } while (0)

static struct sosho_cs_state s;
static uint32_t now;
static int sum_x, sum_y, sum_wheel, presses, releases;

static void take(const struct sosho_cs_output *o) {
    sum_x += o->dx;
    sum_y += o->dy;
    sum_wheel += o->wheel;
    for (int i = 0; i < o->button_count; i++) {
        o->buttons[i] ? presses++ : releases++;
    }
}
static void sample(int x, int y, int z) {
    struct sosho_cs_output o;
    now += 10;
    sosho_cs_sample(&s, x, y, z, now, &o);
    take(&o);
}
static void wait_ms(int ms) {
    struct sosho_cs_output o;
    now += ms;
    sosho_cs_tick(&s, now, &o);
    take(&o);
}
static void lift(void) { sample(0, 0, 0); }
static void reset(void) {
    memset(&s, 0, sizeof(s));
    now = 1000;
    sum_x = sum_y = sum_wheel = presses = releases = 0;
}
/* radius 1.0 is the rim; degrees grow clockwise on screen. */
static void at(double radius, double degrees) {
    double a = degrees * 3.14159265358979 / 180.0;
    sample((int)(1024 + cos(a) * radius * 896), (int)(768 + sin(a) * radius * 704), 30);
}
static void circle(double radius, int from, int to) {
    int step = to > from ? 3 : -3;
    for (int d = from; d != to + step; d += step) {
        at(radius, d);
    }
}

int main(void) {
    for (int start = 0; start < 360; start += 45) {
        reset(); /* a full clockwise turn scrolls down without moving the pointer */
        circle(0.9, start, start + 360);
        lift();
        CHECK(sum_wheel <= -19 && sum_wheel >= -20);
        CHECK(sum_x == 0 && sum_y == 0 && presses == 0);

        reset(); /* counter-clockwise scrolls up */
        circle(0.9, start, start - 360);
        lift();
        CHECK(sum_wheel >= 19 && sum_wheel <= 20);
        CHECK(sum_x == 0 && sum_y == 0);
    }

    reset(); /* drifting inward keeps scrolling until the finger lifts */
    circle(0.9, 0, 90);
    circle(0.45, 90, 450);
    CHECK(sum_wheel <= -24);
    CHECK(sum_x == 0 && sum_y == 0 && s.mode == SOSHO_CS_SCROLL);
    lift();
    CHECK(s.mode == SOSHO_CS_IDLE);

    reset(); /* passing near the centre must not jump */
    circle(0.9, 0, 60);
    int before = sum_wheel;
    at(0.05, 60);
    at(0.05, 240);
    at(0.9, 240);
    CHECK(sum_wheel == before);

    reset(); /* a circle inside the ring only moves the pointer */
    circle(0.4, 0, 360);
    circle(0.9, 0, 360); /* reaching the edge later does not start scrolling */
    lift();
    CHECK(sum_wheel == 0);
    CHECK(sum_x != 0 || sum_y != 0);

    reset(); /* starting on the edge but swiping inward moves the pointer */
    for (int x = 1850; x >= 850; x -= 20) {
        sample(x, 768, 30);
    }
    lift();
    CHECK(sum_wheel == 0 && sum_x == -500 && sum_y == 0 && presses == 0);

    reset(); /* a tap clicks: press now, release shortly after */
    sample(1000, 700, 30);
    sample(1005, 702, 30);
    lift();
    CHECK(presses == 1 && releases == 0);
    wait_ms(200);
    CHECK(releases == 1 && sosho_cs_next_tick(&s, now) == 0);

    reset(); /* a tap on the edge clicks too */
    at(0.9, 10);
    lift();
    wait_ms(200);
    CHECK(presses == 1 && releases == 1 && sum_wheel == 0);

    reset(); /* tap, then touch and move: drag with the button held */
    sample(1000, 700, 30);
    lift();
    for (int x = 1000; x <= 1400; x += 20) {
        sample(x, 700, 30);
    }
    CHECK(presses == 1 && releases == 0 && sum_x == 200);
    lift();
    CHECK(releases == 1);

    reset(); /* two quick taps: a double click */
    sample(1000, 700, 30);
    lift();
    sample(1000, 700, 30);
    lift();
    wait_ms(200);
    CHECK(presses == 2 && releases == 2);

    reset(); /* a hovering finger does nothing */
    for (int x = 600; x <= 1400; x += 20) {
        sample(x, 700, 6);
    }
    lift();
    CHECK(sum_x == 0 && sum_y == 0 && sum_wheel == 0 && presses == 0);

    reset(); /* pressure may dip during a touch; falling to hover ends it */
    sample(1000, 700, 20);
    sample(1100, 700, 7);
    CHECK(s.mode == SOSHO_CS_POINTER && sum_x == 50);
    sample(1200, 700, 3);
    CHECK(s.mode == SOSHO_CS_IDLE && sum_x == 50);

    reset(); /* a long rest is not a tap */
    for (int i = 0; i < 40; i++) {
        sample(1000, 700, 30);
    }
    lift();
    CHECK(presses == 0);

    reset(); /* if the lift packet is lost, the touch still ends */
    circle(0.9, 0, 90);
    wait_ms(350);
    CHECK(s.mode == SOSHO_CS_IDLE);
    sum_x = sum_y = 0;
    sample(900, 700, 30); /* a new touch elsewhere does not jump */
    CHECK(sum_x == 0 && sum_y == 0);

    printf(failures ? "%d failures\n" : "all circular scroll tests passed\n", failures);
    return failures != 0;
}
