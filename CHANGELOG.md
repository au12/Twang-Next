# Changelog

## 0.1.0

The first release of TWANG Next: a rebuilt TWANG32 with a 33-level campaign, endless mode, adaptive music, a phone web app with a level editor, and an optional 925 MHz wireless controller.

Downloads:
- `TWANG-Next-0.1.0-firmware-merged.bin`: first install on the main ESP32. Write it at address `0x0` with [esptool-js](https://espressif.github.io/esptool-js/).
- `TWANG-Next-0.1.0-firmware.bin`: later updates from the web page (Setup → System → Update firmware).
- `TWANG-Next-0.1.0-controller-merged.bin`: the wireless controller (Seeed XIAO ESP32-C3), written at `0x0`.
- `TWANG-Next-0.1.0-web.html`: the game in your browser, no hardware needed.

The firmware binaries are built for the stock TWANG32 board (APA102 strip, DAC audio). For other hardware, change `TWANG32/config.h` and build from source. The step-by-step build guide is in `docs/build-guide.html`.

Built with ESP32 Arduino core 3.3.13, FastLED 3.10.10, ESP Async WebServer 3.12.1, Async TCP 3.6.1 and RadioLib 8.0.0.
