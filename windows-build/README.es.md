# Compilar en Windows

[日本語](README.md) | [English](README.en.md) | [简体中文](README.zh-CN.md) | [한국어](README.ko.md) | [ไทย](README.th.md) | Español | [Deutsch](README.de.md)

`build-windows.ps1` genera localmente los UF2 de SO-SHO.

Requisitos: Python 3.10+, west, CMake, Ninja, Arm GNU Toolchain (`arm-none-eabi-gcc`), Git.

Desde la raíz del repositorio:

```powershell
python -m pip install --user west cmake ninja
Set-ExecutionPolicy -Scope Process Bypass
.\windows-build\build-windows.ps1 -Shield sosho_R_trackball -Clean
```

Salida: `build-windows\<configuración>\zephyr\zmk.uf2`. No se graba nada automáticamente. Después puede usar `-NoUpdate` para no actualizar dependencias.
