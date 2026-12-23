# IRIS Keyboard zerodice0 Keymap Configuration
A firmware repository with additional key assignments based on the default keymap.

## Introduction to IRIS Keyboard
![IRIS Keyboard](https://keeb.io/cdn/shop/files/keyset-iris_1100x_8dba1734-1572-455b-aab2-1380992644e1.png?height=714&v=1707776710&width=952)
Iris is Keebio's most popular split keyboard that helps place your hands in a more natural position. Thousands of users have improved issues such as Repetitive Stress Injury (RSI), Carpal Tunnel Syndrome, and hypermobility through the Iris keyboard.
Iris comes in various versions, allowing users to choose a style that perfectly fits their individual needs.

You can purchase parts including the board, keycaps, and plates from [KEEB.IO](https://keeb.io/collections/all/products/iris). Since customs duties may apply for purchases over $150, it's recommended to buy only the essential parts (board and plates) from KEEB.IO and purchase keycaps and switches from AliExpress or other sources.

#### Parts to order from KEEB.IO
- PCB board
- Aluminum top/bottom plates (plate kit)
- Middle layer (optional)

#### Parts that can be ordered from AliExpress/Daiso, etc.
- Keycaps
- Switches
- Anti-slip rubber pads
- Keyboard link cable (C to C)

## Basic Keymap Setup
#### QMK Configurator
Simple keyboard settings can be configured using the [QMK Configurator](https://config.qmk.fm/#/keebio/iris/rev7/LAYOUT).

#### VIA
The default rules.mk file installed on the PCB board has the `VIA_ENABLE` option set to `FALSE`. Therefore, to use VIA, you need to download and install the appropriate firmware from [VIA Firmware](https://caniusevia.com/docs/download_firmware/) to enable key configuration using VIA.

## Keymap Configuration and QMK Firmware Build
The [QMK Firmware](https://github.com/qmk/qmk_firmware) repository explains how to configure keymaps and build QMK Firmware. You can change key assignments by modifying the `keymap.c` file and change settings by modifying the `rule.mk` file. The firmware installed on the PCB board by default does not have options such as `MOUSEKEY_ENABLE` for using mouse keys or `VIA_ENABLE` for using VIA. Therefore, to customize the keyboard to better suit your needs, it's recommended to learn how to build firmware using QMK Firmware.

## About the Firmware Distributed Through This Repository
This firmware is made for **macOS**. It does not detect the operating system: every host receives the macOS shortcuts below.

The firmware follows the basic keymap installed on the PCB board and includes additional shortcut key assignments:
1. FN3 key assigned instead of HOME
2. CMD+OPT(ALT) keys assigned instead of END
3. Mission Control executed with FN1 + FN2 + 6
4. Launchpad executed with FN1 + FN2 + 7
5. Mouse cursor movement with FN3 + H,J,K,L
6. Mouse wheel scrolling with FN3 + N,M,<,>
7. Mouse button clicks with FN3 + Y,U,I,O
8. Navigate to previous/next page in CHROME with FN3 + P, DEL
9. Navigate to parent/child folder in FINDER with FN3 + ;, '
10. macOS screenshot shortcuts:
    - **SC_FULL** (FN3+0): Full screen capture
    - **SC_AREA** (FN3+9): Area selection capture
    - **SC_MENU** (FN3+8): Screenshot menu/options
    - **SC_CLIP_FULL** (FN3+7): Full screen to clipboard
    - **SC_CLIP_AREA** (FN3+6): Area selection to clipboard
11. Language switching with **LANG_SW** (FN1 + bottom-right): sends F19
12. Mouse wheel keys (**MW_RIGHT/UP/DOWN/LEFT**) follow macOS natural scrolling

## macOS Shortcuts

| Key | Sends |
|---|---|
| `SC_FULL` | Cmd+Shift+3 (full screen) |
| `SC_AREA` | Cmd+Shift+4 (area) |
| `SC_MENU` | Cmd+Shift+5 (screenshot menu) |
| `SC_CLIP_FULL` | Cmd+Ctrl+Shift+3 (full screen to clipboard) |
| `SC_CLIP_AREA` | Cmd+Ctrl+Shift+4 (area to clipboard) |
| `LANG_SW` | F19 |

To switch the input language, set System Settings > Keyboard > Keyboard Shortcuts > Input Sources > "Select next source in Input menu" to F19 (press `LANG_SW` while recording the shortcut).

On Windows and Linux the screenshot keys do not work, `LANG_SW` needs F19 to be bound to input switching, and the wheel keys scroll in the opposite direction.

## Split Keyboard Stability

This firmware includes stability enhancements for split keyboard communication:

### Applied Settings
| Setting | Value | Purpose |
|---------|-------|---------|
| `RGB_MATRIX_MAXIMUM_BRIGHTNESS` | 100 (default: 120) | Reduce power consumption to stabilize communication |
| `SPLIT_WATCHDOG_ENABLE` | defined in `config.h` | Restart the slave half when it cannot reach the master after power-on |
| `SPLIT_WATCHDOG_TIMEOUT` | 3000ms | How long the slave waits for the first contact before restarting |

### Issue Resolved
- **Symptom**: Slave keyboard stops responding during LED effect switching
- **Cause**: Power overconsumption + communication overload from multiple RM_NEXT keys
- **Solution**: Brightness limit + watchdog + removed duplicate RM_NEXT keys (3→1)

## Firmware Optimization

This firmware has been optimized for size while maintaining full functionality:

### Current Build Stats (2026-12-23)
- **Firmware Size**: 26,656 / 28,672 bytes (92%, 2,016 bytes free; Rev7, QMK 0.35.2 fork, avr-gcc 15.2)
- **Static RAM**: 921 / 2,560 bytes
- **Supported Boards**: Iris Rev7 (HEX), Iris CE Rev1 (UF2)

### Optimization Applied
| Optimization | Impact |
|-------------|--------|
| `CONSOLE_ENABLE = no` | ~1,000-1,500 bytes saved |
| `const` → `#define` conversion | Minor savings |
| Selective RGB Matrix effects | 30 effects; the other board defaults are turned off in `config.h` |
| Eager key press (`debounce.c`) | A press is sent immediately; only the release waits for the 5 ms debounce |
| Per-half LED transfer (Rev7) | Each half sends data for its own 34 LEDs instead of all 68 |
| Changed LEDs only (Rev7) | Animation frames that did not change are not sent, and a changed frame stops at the last changed LED. All LEDs are resent at least once per second |
| Staggered LED transfer (Rev7) | The two halves send LED data half a frame apart, so a key press does not wait for both |
| Idle between scans (Rev7) | The CPU sleeps until the next interrupt instead of spinning, also between animation frames |
| Background RGB save (Rev7) | Saving an RGB setting to EEPROM no longer pauses key scanning |
| Key order across halves (Rev7) | Near-simultaneous presses on the two halves are sent in the order they were detected |
| Unused key features off | Magic, Space Cadet and Grave Escape keycodes are not available |
| Packed keymap (Rev7) | Each key takes one byte. Keycodes above 0xFF must be listed in `IRIS_WIDE_KEYS` in `keymap.c`; the build fails if one is missing |
| Only `MO` and `OSM` layer/tap keys (Rev7) | `LT`, `MT`, `TT`, `TG`, `TO`, `OSL` and Swap Hands fail to build. Set `ACTION_MO_OSM_ONLY ?= no` in `rules.mk` to use them |

Because a press is sent on the first contact, a worn switch or electrical noise can show up as an extra key press. If that happens, set `DEBOUNCE_TYPE = sym_defer_g`, remove `SRC += debounce.c` and set both `MATRIX_IDLE_COL2ROW ?= no` and `KEYBOARD_IDLE_SCHEDULER ?= no` in `rules.mk` to go back to the previous behavior.

### RGB Matrix Effects (30 enabled)
- **Basic (5)**: Solid Color, Alphas Mods, Gradient Up/Down, Gradient Left/Right, Breathing
- **Cycle (8)**: All, Left/Right, Up/Down, Out/In, Out/In Dual, Pinwheel, Spiral, Rainbow Moving Chevron
- **Hue (3)**: Breathing, Pendulum, Wave
- **Special (7)**: Raindrops, Jellybean Raindrops, Pixel Rain, Pixel Flow, Pixel Fractal, Typing Heatmap, Digital Rain
- **Reactive (7)**: Simple, Standard, Wide, Cross, Nexus, Splash, Solid Splash

## Build Instructions

### Build Commands
```bash
# Rev7 (ATmega32u4 - HEX file)
# Requires the iris-perf branch of https://github.com/zerodice0/qmk_firmware (QMK 0.35.2)
qmk compile -kb keebio/iris/rev7 -km zerodice0

# CE Rev1 (RP2040 - UF2 file)
qmk compile -kb keebio/iris_ce/rev1 -km zerodice0
```

### Flash Firmware
```bash
# Rev7 - Unplug the TRRS cable, flash both halves with the same firmware, then reconnect.
# The split protocol differs from stock QMK, so mixed halves do not work together.
qmk flash -kb keebio/iris/rev7 -km zerodice0

# CE Rev1 - Copy UF2 to RPI-RP2 drive
```

For detailed build instructions, please check the [QMK Documentation](https://docs.qmk.fm/#/).

## License
This project is licensed under the MIT License - see the [LICENSE](LICENSE) file for details.

## Note
For Korean documentation, please refer to [README-KR.md](README-KR.md).
