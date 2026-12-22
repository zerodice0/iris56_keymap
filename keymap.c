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
#endif

#if defined(__AVR__) && defined(RGB_MATRIX_ENABLE)
    #include "rgb_matrix_drivers.h"
    #include "ws2812.h"

static void ws2812_set_local_color(int index, uint8_t r, uint8_t g, uint8_t b) {
    // QMK remaps right-side indices, but on the left it can still pass indices for the other half.
    if ((unsigned int)index < WS2812_LED_COUNT) {
        ws2812_set_color(index, r, g, b);
    }
}

const rgb_matrix_driver_t rgb_matrix_driver = {
    .init = ws2812_init,
    .set_color = ws2812_set_local_color,
    .set_color_all = ws2812_set_color_all,
    .flush = ws2812_flush,
};
#endif

/**
 * ============================================================================
 * OS-AGNOSTIC KEYBOARD SHORTCUTS
 * ============================================================================
 *
 * This keymap implements OS-aware keyboard shortcuts that automatically adapt
 * to the detected operating system (macOS, Windows, Linux).
 *
 * CUSTOM KEYCODES:
 * ---------------
 * SC_FULL      - Screenshot: Full screen
 *                macOS:   Cmd+Shift+3
 *                Windows: Win+Shift+S (Snipping Tool)
 *                Linux:   PrtScn
 *
 * SC_AREA      - Screenshot: Area selection
 *                macOS:   Cmd+Shift+4
 *                Windows: Win+Shift+S (Snipping Tool)
 *                Linux:   Shift+PrtScn
 *
 * SC_MENU      - Screenshot: Menu/Options
 *                macOS:   Cmd+Shift+5 (Screenshot menu)
 *                Windows: Win+Shift+S (Snipping Tool)
 *                Linux:   PrtScn
 *
 * SC_CLIP_FULL - Screenshot to clipboard: Full screen
 *                macOS:   Cmd+Ctrl+Shift+3
 *                Windows: Win+Shift+S (saves to clipboard)
 *                Linux:   Ctrl+PrtScn
 *
 * SC_CLIP_AREA - Screenshot to clipboard: Area selection
 *                macOS:   Cmd+Ctrl+Shift+4
 *                Windows: Win+Shift+S (saves to clipboard)
 *                Linux:   Ctrl+Shift+PrtScn
 *
 * LANG_SW      - Language/Input source switching
 *                macOS:   Ctrl+Space
 *                iOS:     Caps Lock
 *                Windows: Right Alt
 *                Linux:   Shift+Space
 *
 * MW_RIGHT     - Mouse wheel right
 *                macOS/iOS:   Wheel right
 *                Windows/Linux: Wheel left (reversed)
 *
 * MW_UP        - Mouse wheel up
 *                macOS/iOS:   Wheel up
 *                Windows/Linux: Wheel down (reversed)
 *
 * MW_DOWN      - Mouse wheel down
 *                macOS/iOS:   Wheel down
 *                Windows/Linux: Wheel up (reversed)
 *
 * MW_LEFT      - Mouse wheel left
 *                macOS/iOS:   Wheel left
 *                Windows/Linux: Wheel right (reversed)
 *
 * USAGE NOTES:
 * -----------
 * - OS detection happens automatically after USB connection
 * - If OS not detected, defaults to macOS shortcuts
 * - User can manually place these keycodes anywhere in their keymap
 *
 * MIGRATION FROM OLD SHORTCUTS:
 * ----------------------------
 * KC_SG3   -> SC_FULL       (Full screen screenshot)
 * KC_SG4   -> SC_AREA       (Area selection screenshot)
 * KC_SG5   -> SC_MENU       (Screenshot menu)
 * KC_SGC3  -> SC_CLIP_FULL  (Full screen to clipboard)
 * KC_SGC4  -> SC_CLIP_AREA  (Area to clipboard)
 *
 * ============================================================================
 */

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
  // OS-agnostic screenshot keycodes
  SC_FULL,      // Screenshot: Full screen capture
  SC_AREA,      // Screenshot: Area selection
  SC_MENU,      // Screenshot: Menu/Options (macOS only)
  SC_CLIP_FULL, // Screenshot to clipboard: Full screen
  SC_CLIP_AREA, // Screenshot to clipboard: Area selection
  // OS-agnostic language switching
  LANG_SW,      // Language/Input source switching
  // OS-agnostic mouse wheel keycodes
  MW_RIGHT,     // Mouse wheel right
  MW_UP,        // Mouse wheel up
  MW_DOWN,      // Mouse wheel down
  MW_LEFT,      // Mouse wheel left
};

// Legacy macOS-specific macros (optimized from const for firmware size)
#define KC_EMOJI LGUI(LCTL(KC_SPACE))
#define KC_AG OSM(MOD_LALT|MOD_LGUI)

#define GO_BACK LGUI(KC_LBRC)    // Go Backward on MacOS Browser
#define GO_FORWARD LGUI(KC_RBRC) // Go Forward on MacOS Browser
#define GO_UPPER LGUI(KC_UP)     // Go Upper on MacOS Finder
#define GO_LOWER LGUI(KC_DOWN)   // Go Lower on MacOS Finder

#define TAP_P LGUI(KC_GRV)

// BACKWARD COMPATIBILITY: Old macOS-specific screenshot shortcuts
// These aliases map old keycodes to new OS-agnostic custom keycodes
// User can replace these in keymap with SC_* keycodes directly
#define KC_SG3  SC_FULL        // Full screen screenshot
#define KC_SG4  SC_AREA        // Area selection screenshot
#define KC_SG5  SC_MENU        // Screenshot menu
#define KC_SGC3 SC_CLIP_FULL   // Full screen to clipboard
#define KC_SGC4 SC_CLIP_AREA   // Area selection to clipboard

// ============================================================================
// OS-Agnostic Keycode Table
// ============================================================================
// Indexed by custom keycode (SC_FULL..MW_LEFT) and os_variant_t.
// Undetected (OS_UNSURE) uses the macOS shortcuts, except for the mouse wheel.
#define OS_KEYS(unsure, linux_, windows, macos, ios) \
    { [OS_UNSURE] = unsure, [OS_LINUX] = linux_, [OS_WINDOWS] = windows, [OS_MACOS] = macos, [OS_IOS] = ios }
#define WIN_SNIP G(S(KC_S))

static const uint16_t PROGMEM os_keycodes[][OS_IOS + 1] = {
    [SC_FULL - SC_FULL]      = OS_KEYS(LSG(KC_3),       KC_PSCR,       WIN_SNIP, LSG(KC_3),       LSG(KC_3)),
    [SC_AREA - SC_FULL]      = OS_KEYS(LSG(KC_4),       S(KC_PSCR),    WIN_SNIP, LSG(KC_4),       LSG(KC_4)),
    [SC_MENU - SC_FULL]      = OS_KEYS(LSG(KC_5),       KC_PSCR,       WIN_SNIP, LSG(KC_5),       LSG(KC_5)),
    [SC_CLIP_FULL - SC_FULL] = OS_KEYS(LSG(LCTL(KC_3)), C(KC_PSCR),    WIN_SNIP, LSG(LCTL(KC_3)), LSG(LCTL(KC_3))),
    [SC_CLIP_AREA - SC_FULL] = OS_KEYS(LSG(LCTL(KC_4)), C(S(KC_PSCR)), WIN_SNIP, LSG(LCTL(KC_4)), LSG(LCTL(KC_4))),
    [LANG_SW - SC_FULL]      = OS_KEYS(LCTL(KC_SPC),    LSFT(KC_SPC),  KC_RALT,  LCTL(KC_SPC),    KC_CAPS),
    [MW_RIGHT - SC_FULL]     = OS_KEYS(MS_WHLL,         MS_WHLL,       MS_WHLL,  MS_WHLR,         MS_WHLR),
    [MW_UP - SC_FULL]        = OS_KEYS(MS_WHLD,         MS_WHLD,       MS_WHLD,  MS_WHLU,         MS_WHLU),
    [MW_DOWN - SC_FULL]      = OS_KEYS(MS_WHLU,         MS_WHLU,       MS_WHLU,  MS_WHLD,         MS_WHLD),
    [MW_LEFT - SC_FULL]      = OS_KEYS(MS_WHLR,         MS_WHLR,       MS_WHLR,  MS_WHLL,         MS_WHLL),
};

static os_variant_t current_os = OS_UNSURE;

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
#define READ_COL(pins, i, value) \
    if (!gpio_read_pin((pins)[i])) (value) |= _BV(i)
#define READ_COLS(pins, value)       \
    do {                            \
        READ_COL(pins, 0, value);   \
        READ_COL(pins, 1, value);   \
        READ_COL(pins, 2, value);   \
        READ_COL(pins, 3, value);   \
        READ_COL(pins, 4, value);   \
        READ_COL(pins, 5, value);   \
    } while (0)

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

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {

  [_BASIC] = LAYOUT(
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

  [_LEFT_UNDER] = LAYOUT(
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

  [_RIGHT_UNDER] = LAYOUT(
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

  [_BOTH_UNDER] = LAYOUT(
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

  [_LEFT_UP] = LAYOUT(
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

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
  const bool pressed = record->event.pressed;

  switch (keycode) {
    case SC_FULL ... MW_LEFT: {
      const uint16_t os_keycode = pgm_read_word(&os_keycodes[keycode - SC_FULL][current_os]);
      if (pressed) {
        register_code16(os_keycode);
      } else {
        unregister_code16(os_keycode);
      }
      return false;
    }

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

// OS detection callback - automatically invoked when OS is detected
// Note: LED visual feedback removed to save firmware space (~142 bytes)
bool process_detected_host_os_user(os_variant_t detected_os) {
    current_os = detected_os;
    return true;
}

#ifdef __AVR__
#    ifdef SPLIT_MATRIX_NOTIFY
bool split_notify_skip_sleep(void);
#        ifdef KEYBOARD_IDLE_SCHEDULER
bool keyboard_idle_continue(void);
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
    do {
        cli();
        // An alert serviced after the last wake check must not be slept through.
        if (split_notify_skip_sleep()) {
            sei();
            break;
        }
        sei();
        sleep_cpu();
    } while (PORT_COLS_HIGH(B, cols_b) && PORT_COLS_HIGH(C, cols_c) && PORT_COLS_HIGH(D, cols_d) &&
             PORT_COLS_HIGH(E, cols_e) && PORT_COLS_HIGH(F, cols_f) && keyboard_idle_continue());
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
