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
    WS2812_DEFER_LATCH_WAIT ?= yes
    HSV_EXACT_NO_DIVISION ?= yes
    MATRIX_IDLE_COL2ROW ?= yes
    RGB_MATRIX_LED_CONFIG_PROGMEM ?= yes
    RGB_MATRIX_PIXEL_FLOW_LOCAL ?= yes
    RGB_MATRIX_PIXEL_FRACTAL_BITS ?= yes
    RGB_MATRIX_REACTIVE_INDEX_ONLY ?= yes
    CONSUMER_USAGE_PROGMEM ?= yes
    NO_INTERNAL_SERIAL ?= yes
    RGB_MATRIX_SHARE_DISTANCE_RUNNER ?= yes
    SPLIT_MATRIX_NOTIFY ?= yes
    SPLIT_KEY_ORDER ?= $(if $(filter no,$(SPLIT_MATRIX_NOTIFY) $(MATRIX_IDLE_COL2ROW)),no,yes)
    SPLIT_TRANSACTION_TABLE_PROGMEM ?= yes
    KEYBOARD_IDLE_SCHEDULER ?= yes
    AVR_TIMER_FAST_ISR ?= yes
    LUFA_DISABLE_UNUSED_SOF ?= yes
    OPT_DEFS += $(foreach option,SPLIT_MATRIX_NOTIFY SPLIT_KEY_ORDER SPLIT_TRANSACTION_TABLE_PROGMEM KEYBOARD_IDLE_SCHEDULER AVR_TIMER_FAST_ISR LUFA_DISABLE_UNUSED_SOF,$(if $(filter yes,$($(option))),-D$(option)))
    OPT_DEFS += $(foreach option,RGB_MATRIX_SKIP_STATIC_FRAMES WS2812_DEFER_LATCH_WAIT HSV_EXACT_NO_DIVISION MATRIX_IDLE_COL2ROW RGB_MATRIX_PIXEL_FLOW_LOCAL RGB_MATRIX_PIXEL_FRACTAL_BITS RGB_MATRIX_REACTIVE_INDEX_ONLY CONSUMER_USAGE_PROGMEM NO_INTERNAL_SERIAL RGB_MATRIX_SHARE_DISTANCE_RUNNER,$(if $(filter yes,$($(option))),-D$(option)))
endif
OS_DETECTION_ENABLE = yes

# 눌림은 즉시 전송하고 뗌만 5ms 디바운스 (기본 sym_defer_g는 눌림도 5ms 지연)
# QMK asym_eager_defer_pk와 같은 동작을 비트 병렬로 구현 (debounce.c)
DEBOUNCE_TYPE = custom
SRC += debounce.c

LTO_ENABLE = yes

