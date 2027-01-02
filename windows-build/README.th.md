# การบิลด์บน Windows

[日本語](README.md) | [English](README.en.md) | [简体中文](README.zh-CN.md) | [한국어](README.ko.md) | ไทย | [Español](README.es.md) | [Deutsch](README.de.md)

`build-windows.ps1` สร้าง UF2 ของ SO-SHO ในเครื่อง

ต้องมี: Python 3.10 ขึ้นไป, west, CMake, Ninja, Arm GNU Toolchain (`arm-none-eabi-gcc`), Git

รันจากรากของ repository

```powershell
python -m pip install --user west cmake ninja
Set-ExecutionPolicy -Scope Process Bypass
.\windows-build\build-windows.ps1 -Shield sosho_R_trackball -Clean
```

ผลลัพธ์อยู่ที่ `build-windows\<ชื่อโครงแบบ>\zephyr\zmk.uf2` ไม่มีการเขียนอัตโนมัติ ครั้งต่อไปใช้ `-NoUpdate` เพื่อข้ามการอัปเดต dependency
