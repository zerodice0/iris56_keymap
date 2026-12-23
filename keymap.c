// Copyright 2023 Danny Nguyen (@nooges)
// SPDX-License-Identifier: GPL-2.0-or-later

#include <stdint.h>
#include QMK_KEYBOARD_H

#ifdef SPLIT_KEY_ORDER
    #include "transport.h"
#endif

#ifdef RGB_MATRIX_ENABLE
    #include "rgb_matrix.h"
#endif

// The AVR sections below are for Rev7 (ATmega32U4). Iris CE (RP2040) builds this
// same keymap with the stock QMK scanner and LED driver.
#ifdef __AVR__
    #include <avr/sleep.h>
    #include <util/atomic.h>
    #include "timer.h"
#endif

#if defined(__AVR__) && defined(RGB_MATRIX_ENABLE)
    #include "rgb_matrix_drivers.h"
    #include "ws2812.h"

#ifndef WS2812_FRAME_DELTA
static void ws2812_set_local_color(int index, uint8_t r, uint8_t g, uint8_t b) {
    // QMK remaps right-side indices, but on the left it can still pass indices for the other half.
    if ((unsigned int)index < WS2812_LED_COUNT) {
        ws2812_set_color(index, r, g, b);
    }
}
#endif

const rgb_matrix_driver_t rgb_matrix_driver = {
    .init = ws2812_init,
#ifdef WS2812_FRAME_DELTA
    .set_color = ws2812_set_color,
#else
    .set_color = ws2812_set_local_color,
#endif
    .set_color_all = ws2812_set_color_all,
    .flush = ws2812_flush,
};
#endif

#define _BASIC 0
#define _LEFT_UNDER 1
#define _RIGHT_UNDER 2
#define _BOTH_UNDER 3
#define _LEFT_UP 4

enum custom_keycodes {
  BASIC = SAFE_RANGE,
  LEFT_UNDER,
  RIGHT_UNDER,
  BOTH_UNDER,
  LEFT_UP,
};

#define KC_EMOJI LGUI(LCTL(KC_SPACE))
#define KC_AG OSM(MOD_LALT|MOD_LGUI)

#define GO_BACK LGUI(KC_LBRC)    // Go Backward on MacOS Browser
#define GO_FORWARD LGUI(KC_RBRC) // Go Forward on MacOS Browser
#define GO_UPPER LGUI(KC_UP)     // Go Upper on MacOS Finder
#define GO_LOWER LGUI(KC_DOWN)   // Go Lower on MacOS Finder

#define TAP_P LGUI(KC_GRV)

// Screenshot shortcuts (macOS)
#define SC_FULL      LSG(KC_3)       // Full screen
#define SC_AREA      LSG(KC_4)       // Area selection
#define SC_MENU      LSG(KC_5)       // Screenshot menu
#define SC_CLIP_FULL LSG(LCTL(KC_3)) // Full screen to clipboard
#define SC_CLIP_AREA LSG(LCTL(KC_4)) // Area to clipboard

// macOS "Select next source in Input menu" is bound to F19.
#define LANG_SW KC_F19

// Mouse wheel, macOS natural scrolling
#define MW_RIGHT     MS_WHLR
#define MW_UP        MS_WHLU
#define MW_DOWN      MS_WHLD
#define MW_LEFT      MS_WHLL

#ifdef __AVR__
// ============================================================================
// Matrix Scan
// ============================================================================
// Every column pin of either half. B5 and D7 are a column on one half and a row
// on the other; an unselected row also idles high, so one mask set fits both.
static inline bool matrix_columns_idle(void) {
    return (PINB & _BV(5)) && (PINC & _BV(7)) &&
           (PIND & (_BV(4) | _BV(6) | _BV(7))) == (_BV(4) | _BV(6) | _BV(7)) &&
           (PINF & (_BV(1) | _BV(4))) == (_BV(1) | _BV(4));
}

// QMK waits a fixed 30us after each row. Wait only until the columns are really
// back high, with the same 30us as the upper bound. `key_pressed` is not enough
// to skip the wait: a contact closing right after the read leaves its column low,
// and eager debounce would report that as a key on the next row.
void matrix_output_unselect_delay(uint8_t line, bool key_pressed) {
    for (uint8_t i = 0; i < 30 && !matrix_columns_idle(); i++) {
        wait_us(1);
    }
}

// Constant indices let AVR test the board-defined column I/O bits directly.
_Static_assert(MATRIX_COLS == 6, "Iris row scanner reads six columns");

#ifdef MATRIX_IDLE_COL2ROW
_Static_assert(MATRIX_ROWS_PER_HAND == 5, "Iris idle matrix drives five rows");
#define PORT_PIN(port, pin) (((pin) >> PORT_SHIFTER) == PIN##port##_ADDRESS ? _BV((pin) & 7) : 0)
#define PORT_MASK5(port, pins) (PORT_PIN(port, (pins)[0]) | PORT_PIN(port, (pins)[1]) | PORT_PIN(port, (pins)[2]) | PORT_PIN(port, (pins)[3]) | PORT_PIN(port, (pins)[4]))
#define PORT_MASK6(port, pins) (PORT_MASK5(port, pins) | PORT_PIN(port, (pins)[5]))
#define PORT_COLS_HIGH(port, mask) (!(mask) || (PIN##port & (mask)) == (mask))
#define COLS_HIGH(port, pins) PORT_COLS_HIGH(port, PORT_MASK6(port, pins))
#define HALF_COLS_HIGH(pins) (COLS_HIGH(B, pins) && COLS_HIGH(C, pins) && COLS_HIGH(D, pins) && COLS_HIGH(E, pins) && COLS_HIGH(F, pins))

bool matrix_idle_columns_high(void) {
    // B5 and D7 serve as rows on the opposite half, so never combine these masks.
    return is_keyboard_left() ? HALF_COLS_HIGH(((const pin_t[])MATRIX_COL_PINS)) : HALF_COLS_HIGH(((const pin_t[])MATRIX_COL_PINS_RIGHT));
}

#define DRIVE_ROWS(port) do { \
    const uint8_t mask = left ? PORT_MASK5(port, ((const pin_t[])MATRIX_ROW_PINS)) : PORT_MASK5(port, ((const pin_t[])MATRIX_ROW_PINS_RIGHT)); \
    if (mask && selected) { \
        PORT##port &= (uint8_t)~mask; \
        DDR##port |= mask; \
    } else if (mask) { \
        DDR##port &= (uint8_t)~mask; \
        PORT##port |= mask; \
    } \
} while (0)

void matrix_idle_select_rows(bool selected) {
    const bool left = is_keyboard_left();
    ATOMIC_BLOCK(ATOMIC_FORCEON) {
        DRIVE_ROWS(B);
        DRIVE_ROWS(C);
        DRIVE_ROWS(D);
        DRIVE_ROWS(E);
        DRIVE_ROWS(F);
    }
}
#define INIT_MATRIX_PORT(port) do { \
    const uint8_t mask = left ? PORT_MASK5(port, ((const pin_t[])MATRIX_ROW_PINS)) | PORT_MASK6(port, ((const pin_t[])MATRIX_COL_PINS)) \
                              : PORT_MASK5(port, ((const pin_t[])MATRIX_ROW_PINS_RIGHT)) | PORT_MASK6(port, ((const pin_t[])MATRIX_COL_PINS_RIGHT)); \
    if (mask) { \
        DDR##port &= (uint8_t)~mask; \
        PORT##port |= mask; \
    } \
} while (0)

void matrix_init_pins(void) {
    const bool left = is_keyboard_left();
    ATOMIC_BLOCK(ATOMIC_FORCEON) {
        INIT_MATRIX_PORT(B);
        INIT_MATRIX_PORT(C);
        INIT_MATRIX_PORT(D);
        INIT_MATRIX_PORT(E);
        INIT_MATRIX_PORT(F);
    }
}

#undef INIT_MATRIX_PORT
#undef DRIVE_ROWS
#undef HALF_COLS_HIGH
#undef COLS_HIGH
#endif
// All matrix pins are in the low I/O space; a column sample takes two cycles.
#define READ_COL(pins, i, value)                             \
    asm volatile("sbis %1, %2\n\tori %0, %3"                 \
                 : "+d"(value)                              \
                 : "I"(_SFR_IO_ADDR(PINx_ADDRESS((pins)[i]))), \
                   "I"((pins)[i] & 0xf), "M"(_BV(i))         \
                 : "cc", "memory")
#define READ_COLS(pins, value)      \
    do {                            \
        READ_COL(pins, 0, value);    \
        READ_COL(pins, 1, value);    \
        READ_COL(pins, 2, value);    \
        READ_COL(pins, 3, value);    \
        READ_COL(pins, 4, value);    \
        READ_COL(pins, 5, value);    \
    } while (0)

#ifdef MATRIX_SCAN_ROWS_FAST
static __attribute__((noinline)) matrix_row_t iris_sample_cols(bool left) {
    matrix_row_t sample = 0;
    if (left) {
        READ_COLS(((const pin_t[])MATRIX_COL_PINS), sample);
    } else {
        READ_COLS(((const pin_t[])MATRIX_COL_PINS_RIGHT), sample);
    }
    return sample;
}

static inline __attribute__((always_inline)) matrix_row_t iris_scan_row(pin_t pin, bool left) {
    ATOMIC_BLOCK(ATOMIC_FORCEON) {
        gpio_write_pin_low(pin);
        gpio_set_pin_output(pin);
    }
    matrix_output_select_delay();
    const matrix_row_t sample = iris_sample_cols(left);

    ATOMIC_BLOCK(ATOMIC_FORCEON) {
        gpio_set_pin_input_high(pin);
    }
    matrix_output_unselect_delay(0, sample != 0);
    return sample;
}

static inline __attribute__((always_inline)) matrix_row_t iris_scan_update(matrix_row_t *raw, uint8_t i, bool left) {
    const pin_t left_pin  = ((const pin_t[])MATRIX_ROW_PINS)[i];
    const pin_t right_pin = ((const pin_t[])MATRIX_ROW_PINS_RIGHT)[i];
    matrix_row_t sample;
    if (left_pin == right_pin) {
        sample = iris_scan_row(left_pin, left);
    } else if (left) {
        sample = iris_scan_row(left_pin, true);
    } else {
        sample = iris_scan_row(right_pin, false);
    }
    const matrix_row_t diff = raw[i] ^ sample;
    raw[i] = sample;
    return diff;
}

bool matrix_scan_rows_fast(matrix_row_t raw[]) {
    const bool left = is_keyboard_left();
    matrix_row_t diff = iris_scan_update(raw, 0, left);
    diff |= iris_scan_update(raw, 1, left);
    diff |= iris_scan_update(raw, 2, left);
    diff |= iris_scan_update(raw, 3, left);
    diff |= iris_scan_update(raw, 4, left);
    return diff != 0;
}
#endif

void matrix_read_cols_on_row(matrix_row_t current_matrix[], uint8_t row) {
    static const pin_t PROGMEM row_pins[][MATRIX_ROWS_PER_HAND] = {MATRIX_ROW_PINS, MATRIX_ROW_PINS_RIGHT};
    const bool left = is_keyboard_left();
    const pin_t pin = pgm_read_byte(&row_pins[!left][row]);

    ATOMIC_BLOCK(ATOMIC_FORCEON) {
        gpio_set_pin_output(pin);
        gpio_write_pin_low(pin);
    }
    matrix_output_select_delay();

    matrix_row_t value = 0;
    if (left) {
        READ_COLS(((const pin_t[])MATRIX_COL_PINS), value);
    } else {
        READ_COLS(((const pin_t[])MATRIX_COL_PINS_RIGHT), value);
    }

    ATOMIC_BLOCK(ATOMIC_FORCEON) {
        gpio_set_pin_input_high(pin);
    }
    matrix_output_unselect_delay(row, value != 0);
    current_matrix[row] = value;
}

#undef READ_COLS
#undef READ_COL
#endif // __AVR__

#if defined(ACTION_MO_OSM_ONLY) && !defined(IRIS_PACKED_KEYMAP)
#error "ACTION_MO_OSM_ONLY relies on the keycode check in IRIS_PACKED_KEYMAP"
#endif

#if defined(__AVR__) && defined(IRIS_PACKED_KEYMAP)
// Key types that ACTION_MO_OSM_ONLY still handles.
#ifdef ACTION_MO_OSM_ONLY
#define IRIS_SUPPORTED_KEY(k) (IS_QK_BASIC(k) || IS_QK_MODS(k) || IS_QK_MOMENTARY(k) || IS_QK_ONE_SHOT_MOD(k) || \
                              ((k) >= RM_ON && (k) <= RM_SPDD) || (k) == BL_STEP || (k) == QK_BOOT || \
                              ((k) >= BASIC && (k) <= LEFT_UP))
#else
#define IRIS_SUPPORTED_KEY(k) true
#endif

// One table defines both the wide keycodes and their tokens in the byte range
// between ordinary HID keys and the media keys.
#define IRIS_MO_LEFT_UP MO(_LEFT_UP)
#define IRIS_WIDE_KEYS(X, K) \
    X(K, KC_TILD) X(K, KC_EXLM) X(K, KC_AT) X(K, KC_HASH) X(K, KC_DLR) X(K, KC_PERC) \
    X(K, KC_CIRC) X(K, KC_AMPR) X(K, KC_ASTR) X(K, KC_LPRN) X(K, KC_RPRN) X(K, KC_PLUS) \
    X(K, KC_PIPE) X(K, KC_LCBR) X(K, KC_RCBR) X(K, KC_UNDS) X(K, KC_GT) X(K, TAP_P) \
    X(K, GO_BACK) X(K, GO_FORWARD) X(K, GO_UPPER) X(K, GO_LOWER) X(K, KC_EMOJI) X(K, KC_AG) \
    X(K, SC_FULL) X(K, SC_AREA) X(K, SC_MENU) X(K, SC_CLIP_FULL) X(K, SC_CLIP_AREA) \
    X(K, IRIS_MO_LEFT_UP) X(K, BL_STEP) X(K, RM_TOGG) X(K, RM_NEXT) X(K, RM_PREV) \
    X(K, RM_HUEU) X(K, RM_HUED) X(K, RM_SATU) X(K, RM_SATD) X(K, RM_VALU) X(K, RM_VALD) \
    X(K, RM_SPDU) X(K, RM_SPDD) X(K, QK_BOOT) X(K, LEFT_UNDER) X(K, RIGHT_UNDER)

enum {
    IRIS_TOKEN_BEFORE_FIRST = KC_F24,
#define IRIS_TOKEN(_, CODE) IRIS_TOKEN_##CODE,
    IRIS_WIDE_KEYS(IRIS_TOKEN, ~)
#undef IRIS_TOKEN
    IRIS_TOKEN_END,
    IRIS_TOKEN_FIRST = IRIS_TOKEN_BEFORE_FIRST + 1,
};

_Static_assert(IRIS_TOKEN_END <= (int)KC_MUTE, "Iris keymap tokens overlap the media keys");
_Static_assert(MATRIX_ROWS * MATRIX_COLS <= UINT8_MAX + 1, "Iris keymap offset exceeds one byte");

#define IRIS_DECODE(_, CODE) CODE,
static const uint16_t PROGMEM iris_keymap_wide_codes[] = {IRIS_WIDE_KEYS(IRIS_DECODE, ~)};
#undef IRIS_DECODE

#define IRIS_PACK_MATCH(K, CODE) ((K) == (uint32_t)(CODE)) ? IRIS_TOKEN_##CODE :
#define IRIS_PACK_VALUE(K) (IRIS_WIDE_KEYS(IRIS_PACK_MATCH, K) \
    (((K) <= UINT8_MAX && ((K) < IRIS_TOKEN_FIRST || (K) >= IRIS_TOKEN_END)) ? (K) : UINT32_MAX))
#define IRIS_PACK(K) (IRIS_PACK_VALUE((uint32_t)(K)) + 0 * sizeof(struct { \
    _Static_assert(IRIS_PACK_VALUE((uint32_t)(K)) <= UINT8_MAX, "Add the keycode to IRIS_WIDE_KEYS: " #K); \
    _Static_assert(IRIS_SUPPORTED_KEY((uint16_t)(K)), "Needs ACTION_MO_OSM_ONLY = no: " #K); \
    char unused; \
}))

// Apply the packing expression to the physical keys, then let QMK map the
// positions (including its KC_NO matrix holes) with the usual board layout.
#define IRIS_LAYOUT( \
    a01, a02, a03, a04, a05, a06, a07, a08, a09, a10, a11, a12, \
    a13, a14, a15, a16, a17, a18, a19, a20, a21, a22, a23, a24, \
    a25, a26, a27, a28, a29, a30, a31, a32, a33, a34, a35, a36, \
    a37, a38, a39, a40, a41, a42, a43, a44, a45, a46, a47, a48, a49, a50, \
    a51, a52, a53, a54, a55, a56) \
    LAYOUT( \
        IRIS_PACK(a01), IRIS_PACK(a02), IRIS_PACK(a03), IRIS_PACK(a04), IRIS_PACK(a05), IRIS_PACK(a06), \
        IRIS_PACK(a07), IRIS_PACK(a08), IRIS_PACK(a09), IRIS_PACK(a10), IRIS_PACK(a11), IRIS_PACK(a12), \
        IRIS_PACK(a13), IRIS_PACK(a14), IRIS_PACK(a15), IRIS_PACK(a16), IRIS_PACK(a17), IRIS_PACK(a18), \
        IRIS_PACK(a19), IRIS_PACK(a20), IRIS_PACK(a21), IRIS_PACK(a22), IRIS_PACK(a23), IRIS_PACK(a24), \
        IRIS_PACK(a25), IRIS_PACK(a26), IRIS_PACK(a27), IRIS_PACK(a28), IRIS_PACK(a29), IRIS_PACK(a30), \
        IRIS_PACK(a31), IRIS_PACK(a32), IRIS_PACK(a33), IRIS_PACK(a34), IRIS_PACK(a35), IRIS_PACK(a36), \
        IRIS_PACK(a37), IRIS_PACK(a38), IRIS_PACK(a39), IRIS_PACK(a40), IRIS_PACK(a41), IRIS_PACK(a42), \
        IRIS_PACK(a43), IRIS_PACK(a44), IRIS_PACK(a45), IRIS_PACK(a46), IRIS_PACK(a47), IRIS_PACK(a48), \
        IRIS_PACK(a49), IRIS_PACK(a50), IRIS_PACK(a51), IRIS_PACK(a52), IRIS_PACK(a53), IRIS_PACK(a54), \
        IRIS_PACK(a55), IRIS_PACK(a56))
#define IRIS_KEYMAP_ENTRY uint8_t
#else
#define IRIS_LAYOUT LAYOUT
#define IRIS_KEYMAP_ENTRY uint16_t
#endif

const IRIS_KEYMAP_ENTRY PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {

  [_BASIC] = IRIS_LAYOUT(
  //┌────────┬────────┬────────┬────────┬────────┬────────┐                          ┌────────┬────────┬────────┬────────┬────────┬────────┐
     KC_ESC,  KC_1,    KC_2,    KC_3,    KC_4,    KC_5,                               KC_6,    KC_7,    KC_8,    KC_9,    KC_0,    KC_BSPC,
  //├────────┼────────┼────────┼────────┼────────┼────────┤                          ├────────┼────────┼────────┼────────┼────────┼────────┤
     KC_TAB,  KC_Q,    KC_W,    KC_E,    KC_R,    KC_T,                               KC_Y,    KC_U,    KC_I,    KC_O,    KC_P,    KC_DEL,
  //├────────┼────────┼────────┼────────┼────────┼────────┤                          ├────────┼────────┼────────┼────────┼────────┼────────┤
     KC_LCTL, KC_A,    KC_S,    KC_D,    KC_F,    KC_G,                               KC_H,    KC_J,    KC_K,    KC_L,    KC_SCLN, KC_QUOT,
  //├────────┼────────┼────────┼────────┼────────┼────────┼────────┐        ┌────────┼────────┼────────┼────────┼────────┼────────┼────────┤
     KC_LSFT, KC_Z,    KC_X,    KC_C,    KC_V,    KC_B,    MO(4),            KC_AG,   KC_N,    KC_M,    KC_COMM, KC_DOT,  KC_SLSH, KC_RSFT,
  //└────────┴────────┴────────┴───┬────┴───┬────┴───┬────┴───┬────┘        └───┬────┴───┬────┴───┬────┴───┬────┴────────┴────────┴────────┘
                                    KC_LGUI, LEFT_UNDER,KC_ENT,              KC_SPC,   RIGHT_UNDER, KC_RALT
                                // └────────┴────────┴────────┘                 └────────┴────────┴────────┘
  ),

  [_LEFT_UNDER] = IRIS_LAYOUT(
  //┌────────┬────────┬────────┬────────┬────────┬────────┐                          ┌────────┬────────┬────────┬────────┬────────┬────────┐
     KC_TILD, KC_EXLM, KC_AT,   KC_HASH, KC_DLR,  KC_PERC,                            KC_CIRC, KC_AMPR, KC_ASTR, KC_LPRN, KC_RPRN, KC_BSPC,
  //├────────┼────────┼────────┼────────┼────────┼────────┤                          ├────────┼────────┼────────┼────────┼────────┼────────┤
     KC_GRV,  KC_1,    KC_2,    KC_3,    KC_4,    KC_5,                               KC_6,    KC_7,    KC_8,    KC_9,    KC_0,    KC_GRV,
  //├────────┼────────┼────────┼────────┼────────┼────────┤                          ├────────┼────────┼────────┼────────┼────────┼────────┤
     KC_DEL,  _______, KC_LEFT, KC_RGHT, KC_UP,   KC_LBRC,                            KC_RBRC, KC_P4,   KC_P5,   KC_P6,   KC_PLUS, KC_PIPE,
  //├────────┼────────┼────────┼────────┼────────┼────────┼────────┐        ┌────────┼────────┼────────┼────────┼────────┼────────┼────────┤
     KC_EMOJI,_______, _______, _______, KC_DOWN, KC_LCBR, KC_LPRN,          KC_RPRN, KC_RCBR, KC_P1,   KC_P2,   KC_P3,   KC_MINS, LANG_SW,
  //└────────┴────────┴────────┴───┬────┴───┬────┴───┬────┴───┬────┘        └───┬────┴───┬────┴───┬────┴───┬────┴────────┴────────┴────────┘
                                    _______, _______, KC_DEL,                    KC_DEL,  _______, KC_P0
                                // └────────┴────────┴────────┘                 └────────┴────────┴────────┘
  ),

  [_RIGHT_UNDER] = IRIS_LAYOUT(
  //┌────────┬────────┬────────┬────────┬────────┬────────┐                          ┌────────┬────────┬────────┬────────┬────────┬────────┐
     KC_F12,  KC_F1,   KC_F2,   KC_F3,   KC_F4,   KC_F5,                              KC_F6,   KC_F7,   KC_F8,   KC_F9,   KC_F10,  KC_F11,
  //├────────┼────────┼────────┼────────┼────────┼────────┤                          ├────────┼────────┼────────┼────────┼────────┼────────┤
     TAP_P, KC_EXLM, KC_AT,   KC_HASH, KC_DLR,  KC_PERC,                            KC_CIRC, KC_AMPR, KC_ASTR, KC_LPRN, KC_RPRN, KC_GRV,
  //├────────┼────────┼────────┼────────┼────────┼────────┤                          ├────────┼────────┼────────┼────────┼────────┼────────┤
     _______, KC_MPRV, KC_MNXT, KC_VOLU, KC_PGUP, KC_UNDS,                            KC_EQL,  KC_HOME, RM_HUEU, RM_SATU, RM_VALU, KC_BSLS,
  //├────────┼────────┼────────┼────────┼────────┼────────┼────────┐        ┌────────┼────────┼────────┼────────┼────────┼────────┼────────┤
     KC_MUTE, KC_MSTP, KC_MPLY, KC_VOLD, KC_PGDN, KC_MINS, KC_CAPS,          _______, KC_PLUS, KC_END,  RM_HUED, RM_SATD, RM_VALD, _______,
  //└────────┴────────┴────────┴───┬────┴───┬────┴───┬────┴───┬────┘        └───┬────┴───┬────┴───┬────┴───┬────┴────────┴────────┴────────┘
                                    _______, _______, _______,                   _______, _______, _______
                                // └────────┴────────┴────────┘                 └────────┴────────┴────────┘
  ),

  [_BOTH_UNDER] = IRIS_LAYOUT(
  //├────────┼────────┼────────┼────────┼────────┼────────┼────────┐        ┌────────┼────────┼────────┼────────┼────────┼────────┼────────┤
     RM_NEXT, _______, _______, _______, _______, _______,                         _______, _______, _______, _______, _______, QK_BOOT,
  //┌────────┬────────┬────────┬────────┬────────┬────────┐                          ┌────────┬────────┬────────┬────────┬────────┬────────┐
     KC_LPRN, KC_RPRN, KC_EQL,  KC_GT,   KC_LCBR, KC_RCBR,                            _______, _______, _______, _______, _______, _______,
  //├────────┼────────┼────────┼────────┼────────┼────────┤                          ├────────┼────────┼────────┼────────┼────────┼────────┤
     _______, _______, KC_MINS, KC_GT,   _______, _______,                            _______, _______, _______, _______, _______, _______,
  //├────────┼────────┼────────┼────────┼────────┼────────┤                          ├────────┼────────┼────────┼────────┼────────┼────────┤
     _______, _______, _______, _______, _______, _______, _______,          _______, _______, _______, _______, _______, _______, _______,
  //└────────┴────────┴────────┴───┬────┴───┬────┴───┬────┴───┬────┘        └───┬────┴───┬────┴───┬────┴───┬────┴────────┴────────┴────────┘
                                    _______, _______, _______,                   _______, _______, _______
                                // └────────┴────────┴────────┘                 └────────┴────────┴────────┘
  ),

  [_LEFT_UP] = IRIS_LAYOUT(
  //┌────────┬────────┬────────┬────────┬────────┬────────┐                          ┌────────┬────────┬────────┬────────┬────────┬────────┐
     _______, _______, _______, _______, RM_TOGG, RM_NEXT,                    SC_CLIP_AREA, SC_CLIP_FULL, SC_MENU, SC_AREA, SC_FULL, _______,
  //├────────┼────────┼────────┼────────┼────────┼────────┤                          ├────────┼────────┼────────┼────────┼────────┼────────┤
     _______, _______, _______, _______, RM_PREV, BL_STEP,                            MS_BTN1, MS_BTN2, MS_BTN3, MS_BTN4, GO_BACK, GO_FORWARD,
  //├────────┼────────┼────────┼────────┼────────┼────────┤                          ├────────┼────────┼────────┼────────┼────────┼────────┤
     MS_BTN2, _______, _______, _______, RM_SPDU, _______,                            MS_LEFT, MS_DOWN, MS_UP, MS_RGHT, GO_UPPER, GO_LOWER,
  //├────────┼────────┼────────┼────────┼────────┼────────┼────────┐        ┌────────┼────────┼────────┼────────┼────────┼────────┼────────┤
     MS_BTN1, _______, _______, _______, RM_SPDD, _______, _______,        _______, MW_RIGHT, MW_UP, MW_DOWN, MW_LEFT, _______, _______,
  //└────────┴────────┴────────┴───┬────┴───┬────┴───┬────┴───┬────┘        └───┬────┴───┬────┴───┬────┴───┬────┴────────┴────────┴────────┘
                                    _______, _______, _______,                   _______, _______, _______
                                // └────────┴────────┴────────┘                 └────────┴────────┴────────┘
  ),

};

#if defined(__AVR__) && defined(IRIS_PACKED_KEYMAP)
#define KEYMAP_READ_PACKED keymap_read_packed
static inline uint16_t keymap_read_packed(uint8_t layer, uint8_t row, uint8_t col) {
    const uint8_t offset = row * MATRIX_COLS + col;
    const uint8_t token = pgm_read_byte((const uint8_t *)&keymaps[layer] + offset);
    const uint8_t index = token - IRIS_TOKEN_FIRST;
    if (index < IRIS_TOKEN_END - IRIS_TOKEN_FIRST) {
        const uint8_t byte_index = index * sizeof(iris_keymap_wide_codes[0]);
        return pgm_read_word((const uint8_t *)&iris_keymap_wide_codes + byte_index);
    }
    return token;
}
#endif

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
  const bool pressed = record->event.pressed;

  switch (keycode) {
    case BASIC:
      if (pressed) {
        set_single_persistent_default_layer(_BASIC);
      }
      return false;

    case LEFT_UNDER:
    case RIGHT_UNDER: {
      const uint8_t layer = keycode == LEFT_UNDER ? _LEFT_UNDER : _RIGHT_UNDER;
      if (pressed) {
        layer_on(layer);
      } else {
        layer_off(layer);
      }
      update_tri_layer(_LEFT_UNDER, _RIGHT_UNDER, _BOTH_UNDER);
      return false;
    }

    case BOTH_UNDER:
      if (pressed) {
        layer_on(_BOTH_UNDER);
      } else {
        layer_off(_BOTH_UNDER);
      }
      return false;
  }
  return true;
}

#ifdef __AVR__
#    ifdef SPLIT_MATRIX_NOTIFY
bool split_notify_skip_sleep(void);
#        ifdef KEYBOARD_IDLE_SCHEDULER
bool keyboard_idle_continue(uint8_t now);
bool keyboard_idle_has_budget(uint8_t now);
uint8_t lufa_idle_usb_begin(void);
void lufa_idle_usb_end(uint8_t endpoint);
#        endif
#    endif
// One scan per wakeup: idle until the next interrupt (1 ms timer, USB or split
// serial) instead of spinning.
void housekeeping_task_user(void) {
#    ifdef SPLIT_KEY_ORDER
    // Only foreground matrix processing queues events. INT0 still has to be
    // checked at every sleep boundary because it can signal a new peer alert.
    if (is_keyboard_master() && split_key_order_pending()) return;
#    endif
#    if defined(KEYBOARD_IDLE_SCHEDULER) && defined(SPLIT_MATRIX_NOTIFY)
    const bool left = is_keyboard_left();
#        define IDLE_COL_MASK(port) (left ? PORT_MASK6(port, ((const pin_t[])MATRIX_COL_PINS)) : PORT_MASK6(port, ((const pin_t[])MATRIX_COL_PINS_RIGHT)))
    const uint8_t cols_b = IDLE_COL_MASK(B), cols_c = IDLE_COL_MASK(C), cols_d = IDLE_COL_MASK(D), cols_e = IDLE_COL_MASK(E), cols_f = IDLE_COL_MASK(F);
#        undef IDLE_COL_MASK
    const uint8_t ep = lufa_idle_usb_begin();
    SMCR = _BV(SE); // IDLE; leave SE armed only inside this loop.
    uint8_t now;
    do {
        cli();
        // An alert serviced after the last wake check must not be slept through.
        if (split_notify_skip_sleep()) {
            sei();
            break;
        }
        sei();
        sleep_cpu();
        now = *(const volatile uint8_t *)&timer_count;
    } while (keyboard_idle_has_budget(now) &&
             PORT_COLS_HIGH(B, cols_b) && PORT_COLS_HIGH(C, cols_c) && PORT_COLS_HIGH(D, cols_d) &&
             PORT_COLS_HIGH(E, cols_e) && PORT_COLS_HIGH(F, cols_f) && keyboard_idle_continue(now));
    SMCR = 0;
    lufa_idle_usb_end(ep);
#    else
    cli();
#        ifdef SPLIT_MATRIX_NOTIFY
    if (split_notify_skip_sleep()) {
        sei();
        return;
    }
#        endif
    set_sleep_mode(SLEEP_MODE_IDLE);
    sleep_enable();
    // AVR executes the instruction immediately following SEI before servicing an interrupt.
    sei();
    sleep_cpu();
    sleep_disable();
#    endif
}
#endif
#ifdef MATRIX_IDLE_COL2ROW
#    undef PORT_COLS_HIGH
#    undef PORT_MASK6
#    undef PORT_MASK5
#    undef PORT_PIN
#endif
