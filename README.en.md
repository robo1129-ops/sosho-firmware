# SO-SHO Firmware

[日本語](README.md) | English | [简体中文](README.zh-CN.md) | [한국어](README.ko.md) | [ไทย](README.th.md) | [Español](README.es.md) | [Deutsch](README.de.md)

A ZMK configuration for the ELEKIT SO-SHO wireless split keyboard. The standard build is a right Central half with trackball and a left Peripheral half with trackpad.

Change key assignments with the [web keymap editor](https://robo1129-ops.github.io/sosho/).

## Current release

[ZIP with both UF2 files (2027-01-04)](https://raw.githubusercontent.com/robo1129-ops/sosho-firmware/main/downloads/sosho-tap-dance-r-trackball-l-trackpad-20270104.zip). The web app can also write it directly.

| Half | Version | Change |
|---|---|---|
| Right | 2027-01-04 | Link stability, keymap editing over Bluetooth, tap dance |
| Left | 2027-01-02 | Circular edge scrolling |

## Left trackpad

| Gesture | Result |
|---|---|
| Move from the inner area | Pointer |
| Touch the rim and circle along it | Scroll (clockwise down, counter-clockwise up) |
| Drift inward while scrolling | Keeps scrolling until you lift |
| Light tap | Left click |
| Tap, then touch and move | Drag |

## Keys and power

- Layers 0–9 are for general use, layer 10 is the scroll layer.
- In the default keymap J+K is left click, K+L right click, J+L middle click.
- The tap/hold threshold is 280 ms. Holding the same key right after tapping it (within 300 ms) repeats the tap key.
- Encoders can be assigned per side, direction and layer. By default the left one scrolls horizontally and the right one vertically.
- After 30 idle minutes the keyboard saves power; moving the ball or pressing a key wakes it. Deep sleep is off by default (changeable in the web app).
- Bluetooth transmit power is +8 dBm.

## Flashing

1. Plug in only the half you are flashing and press reset twice.
2. Copy that half's UF2 to the `XIAO-BOOT` drive. Do not mix up the halves.
3. The drive disappearing means it rebooted. Check typing and the pointer.

Key assignments are kept. `settings_reset` erases settings and is not part of a normal update.

## Building

Needs Python, west, CMake, Ninja and the Arm GNU Toolchain. See [windows-build](windows-build/README.en.md).

```powershell
.\windows-build\build-windows.ps1 -Shield sosho_R_trackball -SleepMode off
.\windows-build\build-windows.ps1 -Shield sosho_L_trackpad -SleepMode off
```

`sosho_R_trackpad`, `sosho_L_trackball`, `sosho_R_none` and `sosho_L_none` also exist, but are not in the current release and have not been tested on hardware.

## Known limits

- The GitHub Actions build currently fails. Released UF2 files are built locally.
- The `latest` entry under Releases is an old build from November 2026. Use the ZIP above.
- Bluetooth fixes are in place, but the fault was never reproduced and long-term stability is unconfirmed.

## License

See the notices in each file. Wiring reference: [SO-SHO FAQ](https://elekit.co.jp/support/faq/5255).
