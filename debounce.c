// SPDX-License-Identifier: GPL-2.0-or-later
#include "debounce.h"
#include "timer.h"
#include <string.h>

#ifndef DEBOUNCE
#    define DEBOUNCE 5
#endif

_Static_assert(DEBOUNCE == 5, "These bit planes encode a 5 ms debounce interval");

typedef struct {
    matrix_row_t lo, mid, hi, releasing;
} debounce_row_t;

static debounce_row_t timers[MATRIX_ROWS_PER_HAND];
static fast_timer_t last_time;
static bool busy;

#ifdef MATRIX_IDLE_COL2ROW
bool debounce_is_busy(void) {
    return busy;
}
#endif

void debounce_init(void) {
    memset(timers, 0, sizeof(timers));
    busy = false;
}

bool debounce(matrix_row_t raw[], matrix_row_t cooked[], bool changed) {
    if (!busy && !changed) {
        return false;
    }

    const fast_timer_t now = timer_read_fast();
    const fast_timer_t elapsed = TIMER_DIFF_FAST(now, last_time);
    last_time = now;
    if (!changed && !elapsed) {
        return false;
    }

    const matrix_row_t d0 = -(matrix_row_t)(elapsed & 1);
    const matrix_row_t d1 = -(matrix_row_t)((elapsed >> 1) & 1);
    const matrix_row_t d2 = -(matrix_row_t)((elapsed >> 2) & 1);
    matrix_row_t active = 0;
    matrix_row_t toggled = 0;
    for (uint8_t r = 0; r < MATRIX_ROWS_PER_HAND; ++r) {
        debounce_row_t *const t = &timers[r];
        const matrix_row_t sample = raw[r];
        const matrix_row_t previous = cooked[r];
        matrix_row_t lo = t->lo, mid = t->mid, hi = t->hi;
        const matrix_row_t before = lo | mid | hi;

#ifdef __AVR__
        if (!before) {
            const matrix_row_t start = (sample ^ previous) & ((1u << MATRIX_COLS) - 1);
            if (!start) continue;

            t->lo = start;
            t->hi = start;
            t->releasing = start & ~sample;
            const matrix_row_t pressed = start & sample;
            cooked[r] = previous ^ pressed;
            active |= start;
            toggled |= pressed;
            continue;
        }
#endif

#ifdef __AVR__
        if (elapsed == 1) {
            const matrix_row_t borrow = ~lo & before;
            hi ^= borrow & ~mid;
            mid ^= borrow;
            lo = borrow;
        } else
#endif
        if (elapsed >= DEBOUNCE) {
            lo = mid = hi = 0;
        } else if (elapsed) {
            // Subtract from all timers in a row at once. Clear lanes that underflow.
            const matrix_row_t b0 = d0 & ~lo;
            const matrix_row_t b1 = (d1 & b0) | ((d1 | b0) & ~mid);
            const matrix_row_t valid = ~((d2 & b1) | ((d2 | b1) & ~hi));
            lo = (lo ^ d0) & valid;
            mid = (mid ^ d1 ^ b0) & valid;
            hi = (hi ^ d2 ^ b1) & valid;
        }

        const matrix_row_t pending = lo | mid | hi;
        const matrix_row_t releasing = t->releasing;
        const matrix_row_t released = (before & ~pending) & releasing & ~sample;
        const matrix_row_t next = previous & ~released;
        const matrix_row_t start = (sample ^ next) & ~pending & ((1u << MATRIX_COLS) - 1);
        // Repressing cancels a deferred release. A release timer holds a cooked press.
        const matrix_row_t keep = ~(releasing & sample);
        t->lo = (lo & keep) | start;
        t->mid = mid & keep;
        t->hi = (hi & keep) | start;
        t->releasing = ((releasing & pending) | start) & ~sample;
        active |= (pending & keep) | start;
        const matrix_row_t edges = released | (start & sample);
        cooked[r] = previous ^ edges;
        toggled |= edges;
    }
    busy = active != 0;
    return toggled != 0;
}
