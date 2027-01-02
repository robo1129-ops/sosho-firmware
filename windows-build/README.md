# Windows でのビルド

日本語 | [English](README.en.md) | [简体中文](README.zh-CN.md) | [한국어](README.ko.md) | [ไทย](README.th.md) | [Español](README.es.md) | [Deutsch](README.de.md)

`build-windows.ps1` で、SO-SHOのUF2をローカルで作ります。

必要なもの: Python 3.10以降、west・CMake・Ninja、Arm GNU Toolchain（`arm-none-eabi-gcc`）、Git

リポジトリ直下で実行します。

```powershell
python -m pip install --user west cmake ninja
Set-ExecutionPolicy -Scope Process Bypass
.\windows-build\build-windows.ps1 -Shield sosho_R_trackball -Clean
```

出力は `build-windows\<構成名>\zephyr\zmk.uf2` です。自動では書き込みません。2回目以降は `-NoUpdate` で依存関係の更新を省けます。
