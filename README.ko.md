# SO-SHO 펌웨어

[日本語](README.md) | [English](README.en.md) | [简体中文](README.zh-CN.md) | 한국어 | [ไทย](README.th.md) | [Español](README.es.md) | [Deutsch](README.de.md)

ELEKIT 무선 분할 키보드 SO-SHO용 ZMK 구성입니다. 표준 구성은 오른쪽 Central+트랙볼, 왼쪽 Peripheral+트랙패드입니다.

키 배치는 [웹 키맵 편집기](https://robo1129-ops.github.io/sosho/)에서 변경합니다.

## 현재 배포 버전

[좌우 UF2가 든 ZIP(2027-01-04)](https://raw.githubusercontent.com/robo1129-ops/sosho-firmware/main/downloads/sosho-tap-dance-r-trackball-l-trackpad-20270104.zip). 웹 앱에서 바로 쓸 수도 있습니다.

| 쪽 | 버전 | 내용 |
|---|---|---|
| 오른쪽 | 2027-01-04 | 연결 안정화, Bluetooth 키맵 편집, 탭 댄스 |
| 왼쪽 | 2027-01-02 | 외곽 원형 스크롤 |

## 왼쪽 트랙패드

| 조작 | 동작 |
|---|---|
| 안쪽에서 손가락 이동 | 포인터 이동 |
| 외곽을 터치하고 테두리를 따라 돌리기 | 스크롤(시계 방향 아래, 반시계 방향 위) |
| 스크롤 중 안쪽으로 이동 | 손가락을 뗄 때까지 스크롤 |
| 가볍게 탭 | 왼쪽 클릭 |
| 탭 직후 터치해 이동 | 드래그 |

## 키와 절전

- 레이어 0~9는 일반용, 10은 스크롤용입니다.
- 기본 키맵에서 J+K는 왼쪽 클릭, K+L은 오른쪽 클릭, J+L은 가운데 클릭입니다.
- 탭/홀드 판정은 280ms입니다. 탭 직후(300ms 이내) 같은 키를 길게 누르면 탭 키가 반복 입력됩니다.
- 인코더는 좌우, 회전 방향, 레이어별로 할당할 수 있습니다. 기본값은 왼쪽 가로 스크롤, 오른쪽 세로 스크롤입니다.
- 30분간 조작이 없으면 절전하며, 볼을 움직이거나 키를 누르면 복귀합니다. 딥 슬립은 기본적으로 꺼져 있습니다(웹 앱에서 변경 가능).
- Bluetooth 송신 출력은 +8dBm입니다.

## 쓰기

1. 쓸 쪽만 USB로 연결하고 리셋을 두 번 누릅니다.
2. 해당 쪽 UF2를 `XIAO-BOOT` 드라이브에 복사합니다. 좌우를 바꾸지 마세요.
3. 드라이브가 사라지면 재시작된 것입니다. 입력과 포인터를 확인하세요.

키 배치는 유지됩니다. `settings_reset`은 설정을 지우는 용도이며 일반 업데이트에는 사용하지 않습니다.

## 빌드

Python, west, CMake, Ninja, Arm GNU Toolchain이 필요합니다. [windows-build](windows-build/README.ko.md)를 참조하세요.

```powershell
.\windows-build\build-windows.ps1 -Shield sosho_R_trackball -SleepMode off
.\windows-build\build-windows.ps1 -Shield sosho_L_trackpad -SleepMode off
```

`sosho_R_trackpad`, `sosho_L_trackball`, `sosho_R_none`, `sosho_L_none`도 있지만 현재 배포 버전에는 없으며 실기 확인을 하지 않았습니다.

## 현재의 제한

- GitHub Actions 자동 빌드는 현재 실패합니다. 배포 UF2는 로컬에서 빌드한 것입니다.
- Releases의 `latest`는 2026년 11월의 오래된 버전입니다. 위의 ZIP을 사용하세요.
- Bluetooth 대책을 넣었지만 문제를 재현하지 못했으며 장기 안정성은 확인되지 않았습니다.

## 라이선스

각 파일의 고지를 따릅니다. 배선 참고: [SO-SHO FAQ](https://elekit.co.jp/support/faq/5255).
