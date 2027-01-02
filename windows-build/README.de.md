# Bauen unter Windows

[日本語](README.md) | [English](README.en.md) | [简体中文](README.zh-CN.md) | [한국어](README.ko.md) | [ไทย](README.th.md) | [Español](README.es.md) | Deutsch

`build-windows.ps1` erzeugt die UF2-Dateien der SO-SHO lokal.

Voraussetzungen: Python 3.10+, west, CMake, Ninja, Arm GNU Toolchain (`arm-none-eabi-gcc`), Git.

Im Wurzelverzeichnis des Repositorys:

```powershell
python -m pip install --user west cmake ninja
Set-ExecutionPolicy -Scope Process Bypass
.\windows-build\build-windows.ps1 -Shield sosho_R_trackball -Clean
```

Ausgabe: `build-windows\<Konfiguration>\zephyr\zmk.uf2`. Es wird nichts automatisch geflasht. Später überspringt `-NoUpdate` das Aktualisieren der Abhängigkeiten.
