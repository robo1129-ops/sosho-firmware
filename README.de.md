# SO-SHO Firmware

[日本語](README.md) | [English](README.en.md) | [简体中文](README.zh-CN.md) | [한국어](README.ko.md) | [ไทย](README.th.md) | [Español](README.es.md) | Deutsch

ZMK-Konfiguration für die kabellose Split-Tastatur ELEKIT SO-SHO. Standard: rechte Central-Hälfte mit Trackball, linke Peripheral-Hälfte mit Trackpad.

Die Tastenbelegung ändert man im [Web-Editor](https://robo1129-ops.github.io/sosho/).

## Aktuelle Version

[ZIP mit beiden UF2-Dateien (2027-01-04)](https://raw.githubusercontent.com/robo1129-ops/sosho-firmware/main/downloads/sosho-tap-dance-r-trackball-l-trackpad-20270104.zip). Die Web-App kann sie auch direkt schreiben.

| Hälfte | Version | Änderung |
|---|---|---|
| Rechts | 2027-01-04 | Stabilere Verbindung, Keymap-Bearbeitung per Bluetooth, Tap Dance |
| Links | 2027-01-02 | Kreisförmiges Scrollen am Rand |

## Linkes Trackpad

| Geste | Wirkung |
|---|---|
| Aus dem inneren Bereich bewegen | Zeiger |
| Rand berühren und entlang kreisen | Scrollen (im Uhrzeigersinn abwärts, dagegen aufwärts) |
| Beim Scrollen nach innen geraten | Scrollt bis zum Abheben weiter |
| Leicht tippen | Linksklick |
| Tippen, sofort berühren und bewegen | Ziehen |

## Tasten und Energie

- Ebenen 0–9 für den Alltag, Ebene 10 zum Scrollen.
- In der Grundbelegung: J+K Linksklick, K+L Rechtsklick, J+L Mittelklick.
- Schwelle Tippen/Halten: 280 ms. Wird dieselbe Taste direkt nach dem Tippen (innerhalb 300 ms) gehalten, wiederholt sich die Tipp-Taste.
- Drehgeber sind je Seite, Richtung und Ebene belegbar. Standard: links horizontal, rechts vertikal scrollen.
- Nach 30 Minuten Ruhe wird Strom gespart; Kugel bewegen oder Taste drücken weckt. Tiefschlaf ist standardmäßig aus (in der Web-App änderbar).
- Bluetooth-Sendeleistung +8 dBm.

## Flashen

1. Nur die betreffende Hälfte anschließen und zweimal Reset drücken.
2. Deren UF2 auf das Laufwerk `XIAO-BOOT` kopieren. Seiten nicht verwechseln.
3. Verschwindet das Laufwerk, wurde neu gestartet. Tippen und Zeiger prüfen.

Die Belegung bleibt erhalten. `settings_reset` löscht Einstellungen und gehört nicht zu einem normalen Update.

## Bauen

Benötigt Python, west, CMake, Ninja und Arm GNU Toolchain. Siehe [windows-build](windows-build/README.de.md).

```powershell
.\windows-build\build-windows.ps1 -Shield sosho_R_trackball -SleepMode off
.\windows-build\build-windows.ps1 -Shield sosho_L_trackpad -SleepMode off
```

Es gibt auch `sosho_R_trackpad`, `sosho_L_trackball`, `sosho_R_none` und `sosho_L_none`; sie sind nicht in der aktuellen Version und nicht auf Hardware getestet.

## Bekannte Einschränkungen

- Der Build in GitHub Actions schlägt derzeit fehl. Die veröffentlichten UF2-Dateien sind lokal gebaut.
- `latest` unter Releases ist ein alter Stand vom November 2026. Bitte das ZIP oben verwenden.
- Bluetooth-Korrekturen sind enthalten, der Fehler wurde aber nie reproduziert; die Langzeitstabilität ist unbestätigt.

## Lizenz

Siehe die Hinweise in den Dateien. Verdrahtung: [SO-SHO FAQ](https://elekit.co.jp/support/faq/5255).
