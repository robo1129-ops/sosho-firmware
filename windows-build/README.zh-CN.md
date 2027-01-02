# 在 Windows 上构建

[日本語](README.md) | [English](README.en.md) | 简体中文 | [한국어](README.ko.md) | [ไทย](README.th.md) | [Español](README.es.md) | [Deutsch](README.de.md)

用 `build-windows.ps1` 在本地生成 SO-SHO 的 UF2。

需要：Python 3.10 以上、west、CMake、Ninja、Arm GNU Toolchain（`arm-none-eabi-gcc`）、Git。

在仓库根目录运行：

```powershell
python -m pip install --user west cmake ninja
Set-ExecutionPolicy -Scope Process Bypass
.\windows-build\build-windows.ps1 -Shield sosho_R_trackball -Clean
```

输出为 `build-windows\<配置名>\zephyr\zmk.uf2`，不会自动写入。之后可加 `-NoUpdate` 跳过依赖更新。
