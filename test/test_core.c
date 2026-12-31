// Runs on any computer: cc -std=gnu11 test/test_core.c <path to>/P5RCore.c -lm && ./a.out
#include "P5RCore.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int fails, checks;
#define CHECK(x) do { checks++; if (!(x)) { fails++; printf("FAIL line %d: %s\n", __LINE__, #x); } } while (0)
static p5r_core c; static double now;
static int seen, edges[32], prev; static double rxSum, maxRx;
static void run(double secs) {
    seen = 0; rxSum = 0; maxRx = 0;
    for (int n = (int)lround(secs * 120); n > 0; n--) {
        now += 1.0 / 120; p5r_tick(&c, now);
        int f = c.out.flags | (c.out.lt ? P5R_LT : 0) | (c.out.rt ? P5R_RT : 0);
        for (int b = 0; b < 20; b++) if ((f & ~prev) >> b & 1) edges[b]++;
        prev = f; seen |= f; rxSum += c.out.rx / 32766.0 / 120; maxRx = fmax(maxRx, fabs(c.out.rx / 32766.0));
    }
}
static int e(int flag) { int b = 0; while (!(flag >> b & 1)) b++; return edges[b]; }
static void fresh(p5r_mode m) { p5r_init(&c, 874, 402); p5r_set_mode(&c, m); p5r_take_events(&c); memset(edges, 0, sizeof edges); prev = 0; now += 10; run(.1); }
static void drag(uintptr_t id, float x0, float y0, float x1, float y1, int n) {
    for (int i = 1; i <= n; i++) { p5r_move(&c, id, x0 + (x1 - x0) * i / n, y0 + (y1 - y0) * i / n, now); run(1 / 120.0); }
}
static void noop(void* x, char op, const float* v) { (void)op; (void)v; ++*(int*)x; }
int main(void) {
    now = 1000;
    // Every button on every screen presses exactly its own input, even for an instant tap, and lets go
    for (int m = 0; m < P5R_MODE_COUNT; m++) for (int i = 0; i < p5r_button_count(m); i++) {
        const p5r_button* b = p5r_get_button(m, i); float x, y, d;
        fresh(m); p5r_button_frame(&c, b, &x, &y, &d);
        p5r_down(&c, 7, x, y, now); p5r_up(&c, 7, false, now + .001); run(.3);
        CHECK(seen == b->flags); CHECK(e(b->flags) == 1);
        if (b->kind == P5R_LATCH) CHECK(c.out.rt == 255); else CHECK(c.out.flags == 0 && !c.out.lt && !c.out.rt);
        const p5r_icon_part* p; int n = p5r_icon(b->icon, &p), ops = 0; CHECK(n > 0);
        for (int k = 0; k < n; k++) CHECK(p5r_parse_path(p[k].d, noop, &ops));
        CHECK(ops > 0);
        for (int j = 0; j < i; j++) { float x2, y2, d2; p5r_button_frame(&c, p5r_get_button(m, j), &x2, &y2, &d2); CHECK(hypotf(x - x2, y - y2) > (d + d2) / 2 + 4); }
        CHECK(x - d / 2 > 30 && x + d / 2 < 844 && y - d / 2 > 8 && y + d / 2 < 382);
    }
    // Holding works for as long as the finger is down
    fresh(P5R_EXPLORE); p5r_down(&c, 1, 660, 234, now); run(3); CHECK(c.out.lt == 255); p5r_up(&c, 1, false, now); run(.1); CHECK(c.out.lt == 0);
    // Dash: tap on, tap off; long hold ends on release
    fresh(P5R_EXPLORE); p5r_down(&c, 1, 650, 330, now); run(.05); p5r_up(&c, 1, false, now); run(1); CHECK(c.out.rt == 255);
    p5r_down(&c, 1, 650, 330, now); run(.05); p5r_up(&c, 1, false, now); run(.2); CHECK(c.out.rt == 0);
    p5r_down(&c, 1, 650, 330, now); run(1); p5r_up(&c, 1, false, now); run(.2); CHECK(c.out.rt == 0);
    // Run, dash and turn the camera at the same time
    fresh(P5R_EXPLORE); p5r_down(&c, 1, 5, 250, now); drag(1, 5, 250, 5, 170, 10);
    CHECK(c.out.ly == 0x7FFE && abs(c.out.lx) < 400);
    p5r_down(&c, 2, 650, 330, now); p5r_up(&c, 2, false, now); p5r_down(&c, 3, 500, 200, now); drag(3, 500, 200, 600, 200, 20);
    CHECK(c.out.ly == 0x7FFE && c.out.rt == 255 && c.out.rx > 9000);
    // Finger keeps running across the whole screen, stick stays at full tilt and never becomes a camera
    drag(1, 5, 170, 700, 170, 40); CHECK(c.out.lx > 32000);
    p5r_up(&c, 1, false, now); run(.05); CHECK(c.out.lx == 0 && c.out.ly == 0);
    p5r_up(&c, 3, false, now); run(.5); CHECK(c.out.rx == 0);
    // Up is up, right is right, and the camera stops with the finger
    fresh(P5R_EXPLORE); p5r_down(&c, 1, 500, 250, now); drag(1, 500, 250, 500, 180, 10); CHECK(c.out.ry > 0 && c.out.rx == 0); run(.3); CHECK(c.out.ry == 0);
    // Longer swipe turns further
    p5r_up(&c, 1, false, now); double sum[2];
    for (int k = 0; k < 2; k++) { fresh(P5R_EXPLORE); p5r_down(&c, 1, 450, 200, now); double t = 0; for (int i = 1; i <= 30; i++) { p5r_move(&c, 1, 450 + i * 2 * (k + 1), 200, now); run(1/120.); t += rxSum; } run(.3); sum[k] = t + rxSum; }
    CHECK(sum[1] > sum[0] * 1.5);
    // Looking around while holding Third Eye
    fresh(P5R_EXPLORE); p5r_down(&c, 1, 660, 234, now); drag(1, 660, 234, 580, 234, 10); CHECK(c.out.lt == 255 && c.out.rx < 0);
    // Double tap on the right side = B, single tap = nothing
    fresh(P5R_EXPLORE); p5r_down(&c, 1, 500, 200, now); run(.05); p5r_up(&c, 1, false, now); run(.5); CHECK(e(P5R_B) == 0);
    for (int k = 0; k < 2; k++) { p5r_down(&c, 1, 500, 200, now); run(.05); p5r_up(&c, 1, false, now); run(.05); } run(.2); CHECK(e(P5R_B) == 1);
    // Swipes make separate d-pad presses, the axis locks so no accidental gun (up)
    fresh(P5R_BATTLE); p5r_down(&c, 1, 400, 200, now); drag(1, 400, 200, 500, 150, 12); p5r_up(&c, 1, false, now); run(1);
    CHECK(e(P5R_RIGHT) == 3 && e(P5R_UP) == 0 && e(P5R_LEFT) == 0 && c.out.flags == 0);
    fresh(P5R_MENU); p5r_down(&c, 1, 300, 100, now); drag(1, 300, 100, 310, 165, 6); drag(1, 310, 165, 310, 130, 6); p5r_up(&c, 1, false, now); run(1);
    CHECK(e(P5R_DOWN) == 2 && e(P5R_UP) == 1);
    // Talk: tap = A, swipe is not a tap
    fresh(P5R_TALK); for (int k = 0; k < 3; k++) { p5r_down(&c, 1, 300, 200, now); run(.04); p5r_up(&c, 1, false, now); run(.15); } CHECK(e(P5R_A) == 3);
    p5r_down(&c, 1, 300, 200, now); drag(1, 300, 200, 300, 240, 5); p5r_up(&c, 1, false, now); run(.3); CHECK(e(P5R_A) == 3 && e(P5R_DOWN) == 1);
    // Tabs switch, release everything held and send no input
    fresh(P5R_EXPLORE); p5r_down(&c, 1, 100, 300, now); drag(1, 100, 300, 160, 300, 5); p5r_down(&c, 2, 437 - 32, 20, now); run(.1);
    CHECK(c.mode == P5R_BATTLE && c.out.lx == 0 && c.out.flags == 0); CHECK(p5r_take_events(&c) & P5R_EV_MODE);
    p5r_move(&c, 1, 300, 300, now); p5r_up(&c, 1, false, now); p5r_up(&c, 2, false, now); run(.2); CHECK(c.out.flags == 0 && e(P5R_RIGHT) == 0);
    // Menu button sends Y and moves to the menu screen
    fresh(P5R_EXPLORE); p5r_down(&c, 1, 790, 46, now); p5r_up(&c, 1, false, now); run(.3); CHECK(e(P5R_Y) == 1 && c.mode == P5R_MENU);
    // Exit needs a hold
    fresh(P5R_TALK); p5r_down(&c, 1, 437 + 158, 20, now); run(.4); p5r_up(&c, 1, false, now); run(1); CHECK(!(p5r_take_events(&c) & P5R_EV_EXIT));
    p5r_down(&c, 1, 437 + 158, 20, now); run(1); CHECK(p5r_take_events(&c) & P5R_EV_EXIT); run(1); CHECK(!(p5r_take_events(&c) & P5R_EV_EXIT)); CHECK(e(P5R_A) == 0);
    // Cancelled touches and floods of touches never leave anything stuck
    unsigned r = 1;
    for (int round = 0; round < 300; round++) {
        fresh(round % 4);
        for (int k = 0; k < 200; k++) {
            r = r * 1103515245u + 12345u; uintptr_t id = 1 + (r >> 16) % 13; r = r * 1103515245u + 12345u;
            float x = (r >> 8) % 874; r = r * 1103515245u + 12345u; float y = (r >> 8) % 402;
            if (k % 3 == 0) p5r_down(&c, id, x, y, now); else if (k % 3 == 1) p5r_move(&c, id, x, y, now); else p5r_up(&c, id, r >> 20 & 1, now);
            run(1 / 120.);
        }
        for (uintptr_t id = 1; id <= 13; id++) p5r_up(&c, id, true, now);
        run(1.2); int latch = 0; for (int i = 0; i < P5R_MAX_BUTTONS; i++) latch |= c.latched[i];
        CHECK(c.out.flags == 0 && c.out.lt == 0 && c.out.lx == 0 && c.out.ly == 0 && c.out.rx == 0 && c.out.ry == 0 && (latch || c.out.rt == 0));
    }
    // Other screens: nothing off screen
    float sizes[][2] = {{667,375},{844,390},{932,430},{956,440},{1180,820},{568,320}};
    for (int k = 0; k < 6; k++) for (int m = 0; m < 4; m++) { p5r_init(&c, sizes[k][0], sizes[k][1]);
        for (int i = 0; i < p5r_button_count(m); i++) { float x, y, d; p5r_button_frame(&c, p5r_get_button(m, i), &x, &y, &d);
            CHECK(x - d / 2 >= 0 && y - d / 2 >= 0 && x + d / 2 <= c.w && y + d / 2 <= c.h);
            for (int j = 0; j < i; j++) { float x2, y2, d2; p5r_button_frame(&c, p5r_get_button(m, j), &x2, &y2, &d2); CHECK(hypotf(x - x2, y - y2) > (d + d2) / 2); } } }
    printf("%d checks, %d failed\n", checks, fails);
    return fails != 0;
}
