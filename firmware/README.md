# Prebuilt firmware

Built from `main` for the stock TWANG32 board (`config.h` defaults: APA102 strip on GPIO16/17, motion sensor on I2C 21/22, DAC audio on GPIO25, optional 915 MHz receiver). Toolchain: ESP32 Arduino core 3.3.13, FastLED 3.10.10, ESP Async WebServer 3.12.1, Async TCP 3.6.1, RadioLib 8.0.0. The [releases page](https://github.com/au12/Twang-Next/releases) has the same files for each version.

| File | Use it for | How |
|---|---|---|
| `twang-next-stock-merged.bin` | First install on the main ESP32, over USB | [esptool-js](https://espressif.github.io/esptool-js/) in Chrome or Edge, address `0x0`. Or `esptool.py --chip esp32 write_flash 0x0 twang-next-stock-merged.bin` |
| `twang-next-stock-ota.bin` | Later updates, over Wi-Fi | The web app: Setup → System → Update firmware |
| `twang-controller-xiao-esp32c3-merged.bin` | The wireless controller (Seeed XIAO ESP32-C3, network ID 42) | esptool-js, address `0x0` |

The controller image expects the wiring in `docs/CONTROLLER.md`, including MOSI on D9 and MISO on D10 (the reverse of the XIAO's printed labels).

If your hardware differs (WS2812 strip, I2S amplifier, other pins), change `TWANG32/config.h` and build from source instead.
