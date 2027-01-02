# Firmware SO-SHO

[日本語](README.md) | [English](README.en.md) | [简体中文](README.zh-CN.md) | [한국어](README.ko.md) | [ไทย](README.th.md) | Español | [Deutsch](README.de.md)

Configuración ZMK para el teclado dividido inalámbrico ELEKIT SO-SHO. La configuración estándar es mitad derecha Central con trackball y mitad izquierda Peripheral con trackpad.

Cambie las teclas con el [editor web](https://robo1129-ops.github.io/sosho/).

## Versión actual

[ZIP con los dos UF2 (2027-01-04)](https://raw.githubusercontent.com/robo1129-ops/sosho-firmware/main/downloads/sosho-tap-dance-r-trackball-l-trackpad-20270104.zip). La aplicación web también puede escribirlo.

| Mitad | Versión | Cambio |
|---|---|---|
| Derecha | 2027-01-04 | Estabilidad de la conexión, edición del mapa por Bluetooth, tap dance |
| Izquierda | 2027-01-02 | Desplazamiento circular por el borde |

## Trackpad izquierdo

| Gesto | Resultado |
|---|---|
| Mover desde la zona interior | Puntero |
| Tocar el borde y girar a lo largo de él | Desplazamiento (horario abajo, antihorario arriba) |
| Acercarse al centro al desplazar | Sigue desplazando hasta levantar el dedo |
| Toque ligero | Clic izquierdo |
| Toque y, acto seguido, mover | Arrastrar |

## Teclas y energía

- Capas 0–9 de uso general; la 10 es la de desplazamiento.
- En el mapa inicial, J+K es clic izquierdo, K+L derecho y J+L central.
- El umbral de toque/mantener es de 280 ms. Mantener la misma tecla justo después de tocarla (en 300 ms) repite la tecla de toque.
- Los codificadores se asignan por lado, sentido y capa. Por defecto, el izquierdo desplaza en horizontal y el derecho en vertical.
- Tras 30 minutos sin uso ahorra energía; mover la bola o pulsar una tecla lo reactiva. El sueño profundo está desactivado por defecto (se cambia en la aplicación web).
- Potencia de transmisión Bluetooth: +8 dBm.

## Grabación

1. Conecte solo la mitad que va a grabar y pulse reinicio dos veces.
2. Copie el UF2 de esa mitad en la unidad `XIAO-BOOT`. No confunda los lados.
3. Si la unidad desaparece, se ha reiniciado. Compruebe la escritura y el puntero.

Las teclas asignadas se conservan. `settings_reset` borra los ajustes y no forma parte de una actualización normal.

## Compilación

Requiere Python, west, CMake, Ninja y Arm GNU Toolchain. Vea [windows-build](windows-build/README.es.md).

```powershell
.\windows-build\build-windows.ps1 -Shield sosho_R_trackball -SleepMode off
.\windows-build\build-windows.ps1 -Shield sosho_L_trackpad -SleepMode off
```

También existen `sosho_R_trackpad`, `sosho_L_trackball`, `sosho_R_none` y `sosho_L_none`, que no están en la versión actual ni se han probado en hardware.

## Limitaciones conocidas

- La compilación en GitHub Actions falla actualmente. Los UF2 publicados se compilan localmente.
- La entrada `latest` de Releases es una versión antigua de noviembre de 2026. Use el ZIP de arriba.
- Se han aplicado correcciones de Bluetooth, pero el fallo nunca se reprodujo y la estabilidad a largo plazo no está confirmada.

## Licencia

Vea los avisos de cada archivo. Referencia de cableado: [FAQ de SO-SHO](https://elekit.co.jp/support/faq/5255).
