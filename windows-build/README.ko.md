# Windows에서 빌드

[日本語](README.md) | [English](README.en.md) | [简体中文](README.zh-CN.md) | 한국어 | [ไทย](README.th.md) | [Español](README.es.md) | [Deutsch](README.de.md)

`build-windows.ps1`로 SO-SHO의 UF2를 로컬에서 만듭니다.

필요: Python 3.10 이상, west, CMake, Ninja, Arm GNU Toolchain(`arm-none-eabi-gcc`), Git.

저장소 루트에서 실행합니다.

```powershell
python -m pip install --user west cmake ninja
Set-ExecutionPolicy -Scope Process Bypass
.\windows-build\build-windows.ps1 -Shield sosho_R_trackball -Clean
```

출력은 `build-windows\<구성명>\zephyr\zmk.uf2`이며 자동으로 쓰지 않습니다. 이후에는 `-NoUpdate`로 의존성 업데이트를 생략할 수 있습니다.
