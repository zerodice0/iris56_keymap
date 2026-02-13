// Copyright 2023 Danny Nguyen (@nooges)
// SPDX-License-Identifier: GPL-2.0-or-later

#include <stdint.h>
#include QMK_KEYBOARD_H

#ifdef RGB_MATRIX_ENABLE
    #include "rgb_matrix.h"
#endif

/**
 * ============================================================================
 * macOS KEYBOARD SHORTCUTS
 * ============================================================================
 *
 * This keymap implements fixed macOS shortcuts.
 *
 * CUSTOM KEYCODES:
 * ---------------
 * SC_FULL      - Screenshot: Full screen
 *                macOS: Cmd+Shift+3
 *
 * SC_AREA      - Screenshot: Area selection
 *                macOS: Cmd+Shift+4
 *
 * SC_MENU      - Screenshot: Menu/Options
 *                macOS: Cmd+Shift+5 (Screenshot menu)
 *
 * SC_CLIP_FULL - Screenshot to clipboard: Full screen
 *                macOS: Cmd+Ctrl+Shift+3
 *
 * SC_CLIP_AREA - Screenshot to clipboard: Area selection
 *                macOS: Cmd+Ctrl+Shift+4
 *
 * LANG_SW      - Language/Input source switching
 *                macOS: F19
 *
 * MW_RIGHT     - Mouse wheel right
 *                Wheel right
 *
 * MW_UP        - Mouse wheel up
 *                Wheel up
 *
 * MW_DOWN      - Mouse wheel down
 *                Wheel down
 *
 * MW_LEFT      - Mouse wheel left
 *                Wheel left
 *
 * USAGE NOTES:
 * -----------
 * - macOS shortcuts are used unconditionally.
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
  // macOS-oriented screenshot keycodes
  SC_FULL,      // Screenshot: Full screen capture
  SC_AREA,      // Screenshot: Area selection
  SC_MENU,      // Screenshot: Menu/Options (macOS only)
  SC_CLIP_FULL, // Screenshot to clipboard: Full screen
  SC_CLIP_AREA, // Screenshot to clipboard: Area selection
  // macOS-oriented language switching
  LANG_SW,      // Language/Input source switching
  // macOS-oriented mouse wheel keycodes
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

// macOS language/input-switch key used for LANG_SW
// This project assumes F19 is configured in macOS Input Source shortcuts.
#ifndef MAC_LANG_SW_KEY
#define MAC_LANG_SW_KEY KC_F19
#endif

// BACKWARD COMPATIBILITY: Old macOS-specific screenshot shortcuts
// These aliases map old keycodes to the new macOS-oriented custom keycodes
// User can replace these in keymap with SC_* keycodes directly
#define KC_SG3  SC_FULL        // Full screen screenshot
#define KC_SG4  SC_AREA        // Area selection screenshot
#define KC_SG5  SC_MENU        // Screenshot menu
#define KC_SGC3 SC_CLIP_FULL   // Full screen to clipboard
#define KC_SGC4 SC_CLIP_AREA   // Area selection to clipboard

// ============================================================================
// macOS Helper Functions
// ============================================================================
// These functions return the macOS keycode behavior.

/**
 * get_screenshot_full - Full screen screenshot
 * macOS:   Cmd+Shift+3
 * Windows/Linux are not supported in this profile
 */
uint16_t get_screenshot_full(void) {
    return LSG(KC_3);  // Cmd+Shift+3
}

/**
 * get_screenshot_area - Area selection screenshot
 * macOS:   Cmd+Shift+4
 * Windows/Linux are not supported in this profile
 */
uint16_t get_screenshot_area(void) {
    return LSG(KC_4);   // Cmd+Shift+4
}

/**
 * get_screenshot_menu - Screenshot menu/options
 * macOS:   Cmd+Shift+5 (Screenshot menu)
 * Windows/Linux are not supported in this profile
 */
uint16_t get_screenshot_menu(void) {
    return LSG(KC_5);   // Cmd+Shift+5
}

/**
 * get_screenshot_clip_full - Full screen screenshot to clipboard
 * macOS:   Cmd+Ctrl+Shift+3
 * Windows/Linux are not supported in this profile
 */
uint16_t get_screenshot_clip_full(void) {
    return LSG(LCTL(KC_3));  // Cmd+Ctrl+Shift+3
}

/**
 * get_screenshot_clip_area - Area selection screenshot to clipboard
 * macOS:   Cmd+Ctrl+Shift+4
 * Windows/Linux are not supported in this profile
 */
uint16_t get_screenshot_clip_area(void) {
    return LSG(LCTL(KC_4));  // Cmd+Ctrl+Shift+4
}

/**
 * get_language_switch - Language/Input source switching
 * macOS: F19 (Input source switching)
 */
uint16_t get_language_switch(void) {
    return MAC_LANG_SW_KEY;
}

/**
 * get_mouse_wheel - Mouse wheel direction mapping
 * Natural scrolling (MS_WHLR, MS_WHLU, MS_WHLD, MS_WHLL)
 */
uint16_t get_mouse_wheel(uint16_t direction) {
    switch (direction) {
        case MW_RIGHT:
            return MS_WHLR;
        case MW_UP:
            return MS_WHLU;
        case MW_DOWN:
            return MS_WHLD;
        case MW_LEFT:
            return MS_WHLL;
        default:
            return KC_NO;
    }
}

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
  switch (keycode) {
    // ========================================================================
    // macOS Screenshot Keycodes
    // ========================================================================
    case SC_FULL:
      if (record->event.pressed) {
        tap_code16(get_screenshot_full());
      }
      return false;

    case SC_AREA:
      if (record->event.pressed) {
        tap_code16(get_screenshot_area());
      }
      return false;

    case SC_MENU:
      if (record->event.pressed) {
        tap_code16(get_screenshot_menu());
      }
      return false;

    case SC_CLIP_FULL:
      if (record->event.pressed) {
        tap_code16(get_screenshot_clip_full());
      }
      return false;

    case SC_CLIP_AREA:
      if (record->event.pressed) {
        tap_code16(get_screenshot_clip_area());
      }
      return false;

    // ========================================================================
    // macOS Language Switching
    // ========================================================================
    case LANG_SW:
      if (record->event.pressed) {
        tap_code16(get_language_switch());
      }
      return false;

    // ========================================================================
    // macOS Mouse Wheel
    // ========================================================================
    case MW_RIGHT:
    case MW_UP:
    case MW_DOWN:
    case MW_LEFT:
      if (record->event.pressed) {
        register_code16(get_mouse_wheel(keycode));
      } else {
        unregister_code16(get_mouse_wheel(keycode));
      }
      return false;

    // ========================================================================
    // Layer Switching (existing code)
    // ========================================================================
    case BASIC:
      if (record->event.pressed) {
        set_single_persistent_default_layer(_BASIC);
      }
      return false;
      break;
    case LEFT_UNDER:
      if (record->event.pressed) {
        layer_on(_LEFT_UNDER);
        update_tri_layer(_LEFT_UNDER, _RIGHT_UNDER, _BOTH_UNDER);
      } else {
        layer_off(_LEFT_UNDER);
        update_tri_layer(_LEFT_UNDER, _RIGHT_UNDER, _BOTH_UNDER);
      }
      return false;
      break;
    case RIGHT_UNDER:
      if (record->event.pressed) {
        layer_on(_RIGHT_UNDER);
        update_tri_layer(_LEFT_UNDER, _RIGHT_UNDER, _BOTH_UNDER);
      } else {
        layer_off(_RIGHT_UNDER);
        update_tri_layer(_LEFT_UNDER, _RIGHT_UNDER, _BOTH_UNDER);
      }
      return false;
      break;
    case BOTH_UNDER:
      if (record->event.pressed) {
        layer_on(_BOTH_UNDER);
      } else {
        layer_off(_BOTH_UNDER);
      }
      return false;
      break;
  }
  return true;
}
