# Build Options
#   change yes to no to disable
#
BOOTMAGIC_ENABLE = no       # Enable Bootmagic Lite
MOUSEKEY_ENABLE = yes        # Mouse keys
EXTRAKEY_ENABLE = yes       # Audio control and System control
CONSOLE_ENABLE = no         # Console for debug (disabled for firmware size)
COMMAND_ENABLE = no         # Commands for debug and configuration
NKRO_ENABLE = no            # Enable N-Key Rollover
BACKLIGHT_ENABLE = no       # Enable keyboard backlight functionality
RGBLIGHT_ENABLE = no        # Enable keyboard RGB underglow
AUDIO_ENABLE = no           # Audio output
SPLIT_KEYBOARD = yes
ENCODER_ENABLE = no
SPACE_CADET_ENABLE = no     # 키맵에서 쓰지 않음 (키 이벤트마다 도는 검사 제거)
GRAVE_ESC_ENABLE = no       # 키맵에서 쓰지 않음 (키 이벤트마다 도는 검사 제거)
MAGIC_ENABLE = no           # 키맵에서 쓰지 않음 (EEPROM에 저장된 설정은 계속 적용됨)
RGB_MATRIX_ENABLE = yes
ifeq ($(strip $(KEYBOARD)), keebio/iris/rev7)
    # keymap.c의 드라이버로 자기 반쪽 LED만 전송
    RGB_MATRIX_DRIVER = custom
    WS2812_DRIVER_REQUIRED = yes

    RGB_MATRIX_SKIP_STATIC_FRAMES ?= yes
    RGB_MATRIX_IDLE_FRAMES ?= $(RGB_MATRIX_SKIP_STATIC_FRAMES)
    WS2812_DEFER_LATCH_WAIT ?= yes
    WS2812_FRAME_DELTA ?= $(if $(filter no,$(WS2812_DEFER_LATCH_WAIT) $(RGB_MATRIX_IDLE_FRAMES)),no,yes)
    OPT_DEFS += $(if $(filter yes,$(WS2812_FRAME_DELTA)),-DWS2812_FRAME_DELTA)
    HSV_EXACT_NO_DIVISION ?= yes
    MATRIX_IDLE_COL2ROW ?= yes
    MATRIX_SCAN_ROWS_FAST ?= $(MATRIX_IDLE_COL2ROW)
    OPT_DEFS += $(if $(filter yes,$(MATRIX_SCAN_ROWS_FAST)),-DMATRIX_SCAN_ROWS_FAST)
    RGB_MATRIX_LED_CONFIG_PROGMEM ?= yes
    RGB_MATRIX_PIXEL_FLOW_LOCAL ?= yes
    RGB_MATRIX_PIXEL_FRACTAL_BITS ?= yes
    RGB_MATRIX_REACTIVE_INDEX_ONLY ?= yes
    CONSUMER_USAGE_PROGMEM ?= yes
    NO_INTERNAL_SERIAL ?= yes
    RGB_MATRIX_SHARE_DISTANCE_RUNNER ?= yes
    RGB_MATRIX_PRECOMPUTED_PHASES ?= yes
    SPLIT_MATRIX_NOTIFY ?= yes
    SPLIT_KEY_ORDER ?= $(if $(filter no,$(SPLIT_MATRIX_NOTIFY) $(MATRIX_IDLE_COL2ROW)),no,yes)
    SPLIT_TRANSACTION_TABLE_PROGMEM ?= yes
    KEYBOARD_IDLE_SCHEDULER ?= yes
    AVR_TIMER_FAST_ISR ?= yes
    KEYBOARD_IDLE_FAST_IO ?= $(if $(filter no,$(AVR_TIMER_FAST_ISR) $(KEYBOARD_IDLE_SCHEDULER) $(SPLIT_MATRIX_NOTIFY)),no,yes)
    OPT_DEFS += $(if $(filter yes,$(KEYBOARD_IDLE_FAST_IO)),-DKEYBOARD_IDLE_FAST_IO)
    LUFA_DISABLE_UNUSED_SOF ?= yes
    AVR_SHORT_CRT ?= yes
    # keymap.c가 키맵을 1바이트 토큰으로 압축하고, 아래 옵션이 지원하지 않는 키를 컴파일 때 막음
    IRIS_PACKED_KEYMAP ?= yes
    ACTION_MO_OSM_ONLY ?= $(IRIS_PACKED_KEYMAP)
    ACTION_CACHE_STATIC_KEYMAP ?= $(if $(filter no,$(ACTION_MO_OSM_ONLY) $(SOURCE_LAYER_CACHE_COMPACT)),no,yes)
    LUFA_COMPACT_HID_REQUESTS ?= yes
    LUFA_SHARED_REPORT_CACHE ?= yes
    SOURCE_LAYER_CACHE_COMPACT ?= yes
    MOUSEKEY_COMPACT_ACTION ?= yes
    KEYBOARD_IDLE_LOOP_GATE ?= $(if $(filter no,$(KEYBOARD_IDLE_SCHEDULER) $(SPLIT_KEY_ORDER) $(MOUSEKEY_ENABLE) $(MOUSEKEY_COMPACT_ACTION)),no,yes)
    OPT_DEFS += $(if $(filter yes,$(KEYBOARD_IDLE_LOOP_GATE)),-DKEYBOARD_IDLE_LOOP_GATE)
    HOST_SHARED_EXTRA_REPORT ?= yes
    EXTRAFLAGS += -flto-partition=none -fno-move-loop-stores
    OPT_DEFS += $(foreach option,SPLIT_MATRIX_NOTIFY SPLIT_KEY_ORDER SPLIT_TRANSACTION_TABLE_PROGMEM KEYBOARD_IDLE_SCHEDULER AVR_TIMER_FAST_ISR LUFA_DISABLE_UNUSED_SOF IRIS_PACKED_KEYMAP ACTION_MO_OSM_ONLY LUFA_COMPACT_HID_REQUESTS LUFA_SHARED_REPORT_CACHE SOURCE_LAYER_CACHE_COMPACT MOUSEKEY_COMPACT_ACTION HOST_SHARED_EXTRA_REPORT,$(if $(filter yes,$($(option))),-D$(option)))
    OPT_DEFS += $(if $(filter yes,$(ACTION_CACHE_STATIC_KEYMAP)),-DACTION_CACHE_STATIC_KEYMAP)
    OPT_DEFS += $(if $(and $(filter yes,$(LUFA_DISABLE_UNUSED_SOF)),$(filter no,$(CONSOLE_ENABLE))),-DNO_SOF_EVENTS)
    # 버스 전원만 쓰므로 자체 전원 상태 응답은 필요 없음
    OPT_DEFS += $(if $(filter yes,$(LUFA_COMPACT_HID_REQUESTS)),-DNO_DEVICE_SELF_POWER)
    OPT_DEFS += $(foreach option,RGB_MATRIX_SKIP_STATIC_FRAMES RGB_MATRIX_IDLE_FRAMES WS2812_DEFER_LATCH_WAIT HSV_EXACT_NO_DIVISION MATRIX_IDLE_COL2ROW RGB_MATRIX_PIXEL_FLOW_LOCAL RGB_MATRIX_PIXEL_FRACTAL_BITS RGB_MATRIX_REACTIVE_INDEX_ONLY CONSUMER_USAGE_PROGMEM NO_INTERNAL_SERIAL RGB_MATRIX_SHARE_DISTANCE_RUNNER,$(if $(filter yes,$($(option))),-D$(option)))
endif

# 눌림은 즉시 전송하고 뗌만 5ms 디바운스 (기본 sym_defer_g는 눌림도 5ms 지연)
# QMK asym_eager_defer_pk와 같은 동작을 비트 병렬로 구현 (debounce.c)
DEBOUNCE_TYPE = custom
SRC += debounce.c

LTO_ENABLE = yes

