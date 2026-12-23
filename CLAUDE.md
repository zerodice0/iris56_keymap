# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## Repository Overview

**IMPORTANT - Repository Structure:**
- This directory (`keyboards/keebio/iris/keymaps/zerodice0`) is managed as a **separate Git repository**
- Repository URL: https://github.com/zerodice0/iris56_keymap
- Parent QMK firmware repository: the `iris-perf` branch of https://github.com/zerodice0/qmk_firmware (QMK 0.35.2 plus opt-in Iris optimizations), checked out next to this repository as `../qmk_firmware`. This keymap is symlinked into `keyboards/keebio/iris/keymaps/zerodice0`.
- After changing the QMK core or rebasing the fork, run `util/iris_sim/check.sh <new.elf> --base <old.elf>` in the fork.
- The parent QMK repository has this directory excluded in its `.gitignore`
- **All Git operations should target THIS repository (iris56_keymap), not the parent QMK repository**

This is a custom QMK firmware keymap for the **Keebio Iris Rev7** split keyboard, made for **macOS** (no OS detection). The keymap implements a 5-layer system with layer switching via thumb keys (LEFT_UNDER/RIGHT_UNDER), tri-layer activation, and macOS shortcuts.

## Architecture & Design

### Layer System
The firmware uses **5 keyboard layers** controlled through custom keycodes and tri-layer logic:

| Layer | Name | Purpose | Trigger |
|-------|------|---------|---------|
| 0 | `_BASIC` | Default QWERTY layout | Base |
| 1 | `_LEFT_UNDER` | Number pad, arrows, symbols | Hold LEFT_UNDER thumb key |
| 2 | `_RIGHT_UNDER` | Function keys, media, RGB | Hold RIGHT_UNDER thumb key |
| 3 | `_BOTH_UNDER` | System commands (tri-layer) | Hold both LEFT_UNDER + RIGHT_UNDER |
| 4 | `_LEFT_UP` | Mouse control, macOS navigation | MO(4) from BASIC layer |

**Key Design Pattern**: Layers 1 & 2 activate independently via the thumb keys. When BOTH are held simultaneously, layer 3 automatically activates via `update_tri_layer()` logic in the `process_record_user()` function.

### macOS Shortcuts

The firmware always sends macOS shortcuts. These are plain `#define` aliases near the top of keymap.c, not custom keycodes:

- **Screenshot shortcuts**: `SC_FULL`, `SC_AREA`, `SC_MENU`, `SC_CLIP_FULL`, `SC_CLIP_AREA` (Cmd+Shift+3/4/5, plus Ctrl for the clipboard)
- **Language switching**: `LANG_SW` sends F19, which macOS must have bound to "Select next source in Input menu"
- **Mouse wheel**: `MW_RIGHT`, `MW_UP`, `MW_DOWN`, `MW_LEFT` follow natural scrolling
- **Browser navigation**: `GO_BACK` (Cmd+[), `GO_FORWARD` (Cmd+])
- **Finder navigation**: `GO_UPPER` (Cmd+↑), `GO_LOWER` (Cmd+↓)
- **Emoji picker**: `KC_EMOJI` (Cmd+Ctrl+Space)
- **Alt+Cmd combo**: `KC_AG` (one-shot modifier)

### Key Implementation Details

**File Structure**: `debounce.c` holds the custom debounce (eager press, 5 ms deferred release). `keymap.c` contains:
- Layer definitions as `const uint16_t PROGMEM keymaps[][]` array
- Custom keycode enum (BASIC, LEFT_UNDER, RIGHT_UNDER, BOTH_UNDER, LEFT_UP)
- `process_record_user()` function implementing layer switching logic

**Layer Switching Logic** (`process_record_user()`):
- LEFT_UNDER/RIGHT_UNDER keycodes trigger `layer_on()`/`layer_off()`
- Both call `update_tri_layer()` to check for simultaneous activation
- BOTH_UNDER has simpler direct layer toggle (no tri-layer check)

## Building & Testing

### Build Command
```bash
qmk compile -kb keebio/iris/rev7 -km zerodice0
```

### Flash Firmware
```bash
qmk flash -kb keebio/iris/rev7 -km zerodice0
```
(Enter bootloader mode by pressing the reset button on the keyboard)

### Test Specific Features
- **Layer switching**: Hold thumb keys and check if correct layer activates
- **Tri-layer**: Hold both thumb keys simultaneously, verify layer 3 activates
- **Macros**: Test custom keycodes (screenshot captures, browser navigation)
- **macOS integration**: Verify shortcuts work correctly in macOS environment

## Common Development Tasks

### Adding a New Custom Keycode

1. Add an entry to the `custom_keycodes` enum in keymap.c
2. Add the same name to `IRIS_WIDE_KEYS`. The Rev7 keymap stores one byte per key, so every keycode above 0xFF needs an entry there; the build fails if one is missing
3. If the entry comes after `LEFT_UP`, extend the range in `IRIS_SUPPORTED_KEY`
4. Handle it in the `process_record_user()` switch statement
5. Add it to a layer

### Modifying a Layer

Edit the corresponding `[_LAYER_NAME] = IRIS_LAYOUT(...)` block. Maintain visual alignment using comments for row separators.

Rev7 supports basic keys, modified keys, `MO`, `OSM`, `QK_BOOT`, `BL_STEP` and the `RM_*` keys. `LT`, `MT`, `TT`, `TG`, `TO`, `OSL` and Swap Hands stop the build unless `ACTION_MO_OSM_ONLY ?= no` is set in rules.mk.

## Important Notes

- **Repository Management**: This is a **separate Git repository** (iris56_keymap), not part of the QMK firmware repository
- **macOS only**: OS detection was removed; other systems receive the macOS shortcuts
- **QMK Framework**: Full QMK documentation is at https://docs.qmk.fm/
- **No External Dependencies**: Pure C code with QMK framework only; no special build tools needed beyond `qmk cli`
- **Persistent Configuration**: Use rules.mk and config.h files to enable features like MOUSEKEY_ENABLE or RGB_MATRIX_ENABLE
- **Split Protocol**: `SPLIT_MATRIX_NOTIFY` (Rev7) replaces the stock serial protocol. Flash both halves with the same firmware while the TRRS cable is unplugged.
- **Key Order**: `SPLIT_KEY_ORDER` (Rev7) holds a master-half key until the other half confirms it has nothing older. It needs `SPLIT_MATRIX_NOTIFY` and `MATRIX_IDLE_COL2ROW`.
- **LED Timing**: `WS2812_FRAME_DELTA` and `RGB_MATRIX_IDLE_FRAMES` (Rev7) skip unchanged LED data and resend every LED within about 1 s. The halves send half a frame apart; back-to-back sends would add about 1 ms to a master key press.
- **Firmware Size**: Rev7 build uses 26,656/28,672 bytes (92%, 2,016 bytes free; QMK 0.35.2 fork, avr-gcc 15.2) - monitor size when adding features
- **Two Boards**: Iris CE Rev1 (RP2040) builds this same keymap. Keep AVR-only code inside `#ifdef __AVR__` and Rev7-only build options inside the `KEYBOARD` check in rules.mk, and compile both boards after changes
- **Private Documentation**: `release_notes/` and `.claude/` directories are excluded from version control (see .gitignore)
