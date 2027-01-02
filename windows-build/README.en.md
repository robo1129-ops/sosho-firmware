# Building on Windows

[日本語](README.md) | English | [简体中文](README.zh-CN.md) | [한국어](README.ko.md) | [ไทย](README.th.md) | [Español](README.es.md) | [Deutsch](README.de.md)

`build-windows.ps1` builds SO-SHO UF2 files locally.

Requirements: Python 3.10+, west, CMake, Ninja, Arm GNU Toolchain (`arm-none-eabi-gcc`), Git.

From the repository root:

```powershell
python -m pip install --user west cmake ninja
Set-ExecutionPolicy -Scope Process Bypass
.\windows-build\build-windows.ps1 -Shield sosho_R_trackball -Clean
```

Output: `build-windows\<shield>\zephyr\zmk.uf2`. Nothing is flashed automatically. Later runs can use `-NoUpdate` to skip updating dependencies.
