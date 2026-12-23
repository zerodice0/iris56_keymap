# IRIS 키보드 zerodice0 키맵 세팅
기본 키맵을 기반으로 추가적인 키를 할당해놓은 펌웨어 레포지터리입니다.

## IRIS 키보드 소개
![IRIS 키보드](https://keeb.io/cdn/shop/files/keyset-iris_1100x_8dba1734-1572-455b-aab2-1380992644e1.png?height=714&v=1707776710&width=952)
Iris는 손을 더 자연스러운 위치에 놓을 수 있도록 도와주는 Keebio의 가장 인기 있는 스플릿 키보드입니다. 수천 명의 사용자들이 Iris를 통해 반복성 스트레스 손상(RSI), 손목 터널 증후군, 과운동성(hypermobility) 등의 문제를 개선했습니다.
Iris는 다양한 버전으로 제공되어, 사용자 개개인의 필요에 완벽하게 맞는 스타일을 선택할 수 있습니다.

[KEEB.IO](https://keeb.io/collections/all/products/iris)에서 보드와 키캡, 상하판을 비롯한 부품을 구매할 수 있습니다. $150를 넘어가게되면 관세를 지불해야 할 수 있으므로, 보드와 상하판 등 필수적인 부품만 KEEB.IO에서 구매하고 키캡과 스위치는 알리익스프레스 등에서 구매하는 것을 추천합니다.

#### KEEB.IO에서 주문해야하는 부품
- PCB 보드
- 알류미늄 상/하판(플레이트 킷)
- 미들 레이어 (옵션, 없어도 되긴 함)

#### 알리익스프레스/다이소 등에서 주문해도 되는 부품
- 키캡
- 스위치
- 미끄럼 방지용 고무패드
- 키보드 링크 케이블(C to C)

## 기본적인 키맵 세팅
#### QMK Configurator
[QMK Configurator](https://config.qmk.fm/#/keebio/iris/rev7/LAYOUT)에서 간단한 키보드 설정이 가능합니다.

#### VIA 
PCB 보드에 기본적으로 설치되어있는 rules.mk에는 `VIA_ENABLE` 옵션이 `FALSE` 설정되어있습니다. 따라서 VIA를 사용하기 위해서는 [VIA Firmware](https://caniusevia.com/docs/download_firmware/)에서 보드에 맞는 펌웨어를 다운받아 설치해야 VIA를 사용한 키 설정이 가능합니다.

## 키맵 설정 및 QMK Firmware 빌드
[QMK Firmware](https://github.com/qmk/qmk_firmware) 레포지터리에서 키맵 설정 및 QMK Firmware 빌드 방법을 설명합니다. `keymap.c` 파일을 수정하여 키 할당을 변경하고, `rule.mk` 파일을 수정해서 설정을 변경합니다. PCB 보드에 기본적으로 설치되어있는 펌웨어에는 마우스 키를 사용하기 위한 `MOUSEKEY_ENABLE` 옵션이나 VIA를 사용하기 위한 `VIA_ENABLE` 옵션이 설정되어있지 않습니다. 따라서 보다 자신에게 맞는 사용방법을 익히기 위해서는 QMK Firmware를 사용해서 펌웨어 빌드 방법을 익히는 것이 좋습니다.

## 이 레포지터리를 통해 배포되는 펌웨어는?
이 펌웨어는 **macOS**용입니다. 운영체제를 감지하지 않으며, 어느 기기에 연결해도 아래의 macOS 단축키를 보냅니다.

기본적으로는 PCB 보드에 설치되어있는 기본 키맵을 따르며, 추가적으로 단축키를 할당했습니다.
1. HOME 대신 FN3 할당
2. END 대신 CMD+OPT(ALT) 키 할당
3. FN1 + FN2 + 6으로 미션 컨트롤 실행
4. FN1 + FN2 + 7로 런치패드 실행
5. FN3 + H,J,K,L 로 마우스 커서 이동
6. FN3 + N,M,<,> 로 마우스 휠 스크롤
7. FN3 + Y,U,I,O 로 마우스 버튼 클릭
8. FN3 + P, DEL 로 CHROME 이전 페이지/다음 페이지로 이동
9. FN3 + ;, '로 FINDER 상위 폴더/하위 폴더로 이동
10. macOS 스크린샷 단축키:
    - **SC_FULL** (FN3+0): 전체 화면 캡쳐
    - **SC_AREA** (FN3+9): 영역 선택 캡쳐
    - **SC_MENU** (FN3+8): 스크린샷 메뉴/옵션
    - **SC_CLIP_FULL** (FN3+7): 클립보드로 전체 화면 캡쳐
    - **SC_CLIP_AREA** (FN3+6): 클립보드로 영역 선택 캡쳐
11. **LANG_SW** (FN1 + 오른쪽 하단)로 언어 전환: F19를 전송
12. 마우스 휠 키 (**MW_RIGHT/UP/DOWN/LEFT**)는 macOS의 자연스러운 스크롤 방향을 따름

## macOS 단축키

| 키 | 보내는 값 |
|---|---|
| `SC_FULL` | Cmd+Shift+3 (전체 화면) |
| `SC_AREA` | Cmd+Shift+4 (영역 선택) |
| `SC_MENU` | Cmd+Shift+5 (스크린샷 메뉴) |
| `SC_CLIP_FULL` | Cmd+Ctrl+Shift+3 (전체 화면을 클립보드로) |
| `SC_CLIP_AREA` | Cmd+Ctrl+Shift+4 (영역 선택을 클립보드로) |
| `LANG_SW` | F19 |

한/영을 전환하려면 시스템 설정 > 키보드 > 키보드 단축키 > 입력 소스에서 「입력 메뉴에서 다음 소스 선택」을 F19로 지정합니다. 단축키를 입력받는 상태에서 `LANG_SW`를 누르면 됩니다.

Windows와 Linux에서는 스크린샷 키가 동작하지 않고, `LANG_SW`를 쓰려면 F19를 언어 전환 키로 지정해야 하며, 휠 키의 스크롤 방향이 반대입니다.

## Split 키보드 안정성

이 펌웨어는 Split 키보드 통신 안정성을 위한 설정이 포함되어 있습니다:

### 적용된 설정
| 설정 | 값 | 목적 |
|------|-----|------|
| `RGB_MATRIX_MAXIMUM_BRIGHTNESS` | 100 (기본값: 120) | 전력 소비 감소로 통신 안정화 |
| `SPLIT_WATCHDOG_ENABLE` | `config.h`에 정의 | 전원이 켜진 뒤 slave가 master와 통신하지 못하면 slave 재시작 |
| `SPLIT_WATCHDOG_TIMEOUT` | 3000ms | slave가 첫 통신을 기다리는 시간. 지나면 재시작 |

### 해결된 문제
- **증상**: LED 효과 전환 시 slave 키보드가 응답하지 않음
- **원인**: 전력 과다 소비 + 다중 RM_NEXT 키로 인한 통신 과부하
- **해결**: 밝기 제한 + watchdog 활성화 + RM_NEXT 키 중복 제거 (3개→1개)

## 펌웨어 최적화

이 펌웨어는 전체 기능을 유지하면서 용량 최적화가 적용되었습니다:

### 현재 빌드 정보 (2026-12-23)
- **펌웨어 용량**: 26,656 / 28,672 bytes (92%, 2,016 bytes 여유, Rev7, QMK 0.35.2 포크, avr-gcc 15.2)
- **정적 RAM**: 921 / 2,560 bytes
- **지원 보드**: Iris Rev7 (HEX), Iris CE Rev1 (UF2)

### 적용된 최적화
| 최적화 항목 | 효과 |
|------------|------|
| `CONSOLE_ENABLE = no` | ~1,000-1,500 bytes 절감 |
| `const` → `#define` 변환 | 소폭 절감 |
| RGB Matrix 효과 선택적 활성화 | 30개만 사용. 보드가 기본으로 켜는 나머지 효과는 `config.h`에서 끔 |
| 눌림 즉시 전송 (`debounce.c`) | 눌림은 바로 전송하고, 뗌에만 5ms 디바운스를 적용 |
| 반쪽별 LED 전송 (Rev7) | 각 반쪽이 68개가 아니라 자기 LED 34개의 데이터만 전송 |
| 바뀐 LED만 전송 (Rev7) | 그림이 바뀌지 않은 프레임은 보내지 않고, 바뀐 프레임은 마지막으로 바뀐 LED까지만 전송. 전체 LED는 1초에 한 번 이상 다시 전송 |
| LED 전송 시점 분리 (Rev7) | 양쪽이 LED 데이터를 반 프레임 어긋나게 보내, 키 입력이 양쪽 전송을 연달아 기다리지 않음 |
| 스캔 사이 유휴 (Rev7) | CPU가 계속 돌지 않고 다음 인터럽트까지 대기. 애니메이션 프레임 사이에도 적용 |
| RGB 설정 백그라운드 저장 (Rev7) | RGB 설정을 EEPROM에 저장하는 동안에도 키 스캔이 멈추지 않음 |
| 양쪽 키 순서 유지 (Rev7) | 양쪽에서 거의 동시에 누른 키를 감지한 순서대로 전송 |
| 쓰지 않는 키 기능 끔 | Magic, Space Cadet, Grave Escape 키코드는 사용할 수 없음 |
| 키맵 압축 (Rev7) | 키 하나를 1바이트로 저장. 0xFF보다 큰 키코드는 `keymap.c`의 `IRIS_WIDE_KEYS`에 등록해야 하며, 빠지면 빌드가 실패 |
| 레이어·탭 키는 `MO`와 `OSM`만 지원 (Rev7) | `LT`, `MT`, `TT`, `TG`, `TO`, `OSL`, Swap Hands를 쓰면 빌드가 실패. 쓰려면 `rules.mk`에서 `ACTION_MO_OSM_ONLY ?= no`로 변경 |

접점이 처음 닫힐 때 바로 전송하므로, 스위치가 낡았거나 전기 노이즈가 있으면 키가 한 번 더 눌린 것처럼 입력될 수 있습니다. 그런 증상이 있으면 `rules.mk`에서 `DEBOUNCE_TYPE = sym_defer_g`로 바꾸고, `SRC += debounce.c`를 지우고, `MATRIX_IDLE_COL2ROW ?= no`와 `KEYBOARD_IDLE_SCHEDULER ?= no`로 바꾸면 이전 동작으로 돌아갑니다.

### RGB Matrix 효과 (30개 활성화)
- **기본 (5개)**: Solid Color, Alphas Mods, Gradient Up/Down, Gradient Left/Right, Breathing
- **순환 (8개)**: All, Left/Right, Up/Down, Out/In, Out/In Dual, Pinwheel, Spiral, Rainbow Moving Chevron
- **색조 변화 (3개)**: Breathing, Pendulum, Wave
- **특수 (7개)**: Raindrops, Jellybean Raindrops, Pixel Rain, Pixel Flow, Pixel Fractal, Typing Heatmap, Digital Rain
- **반응형 (7개)**: Simple, Standard, Wide, Cross, Nexus, Splash, Solid Splash

## 빌드 방법

### 빌드 명령어
```bash
# Rev7 (ATmega32u4 - HEX 파일)
# https://github.com/zerodice0/qmk_firmware 의 iris-perf 브랜치(QMK 0.35.2)가 필요합니다
qmk compile -kb keebio/iris/rev7 -km zerodice0

# CE Rev1 (RP2040 - UF2 파일)
qmk compile -kb keebio/iris_ce/rev1 -km zerodice0
```

### 펌웨어 플래시
```bash
# Rev7
# TRRS 케이블을 뽑고 양쪽에 같은 펌웨어를 플래시한 뒤 다시 연결합니다.
# 양쪽 통신 방식이 원본 QMK와 달라서 한쪽만 바꾸면 함께 동작하지 않습니다.
qmk flash -kb keebio/iris/rev7 -km zerodice0

# CE Rev1 - UF2 파일을 RPI-RP2 드라이브에 복사
```

자세한 빌드 방법은 [QMK 문서](https://docs.qmk.fm/#/)를 참고하세요.

## 라이센스
이 프로젝트는 MIT 라이센스로 배포됩니다 - 자세한 내용은 [LICENSE](LICENSE) 파일을 참조하세요.
