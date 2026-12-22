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
endif
OS_DETECTION_ENABLE = yes

# 눌림은 즉시 전송하고 뗌만 5ms 디바운스 (기본 sym_defer_g는 눌림도 5ms 지연)
# QMK asym_eager_defer_pk와 같은 동작을 비트 병렬로 구현 (debounce.c)
DEBOUNCE_TYPE = custom
SRC += debounce.c

LTO_ENABLE = yes

