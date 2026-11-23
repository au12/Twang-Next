# TWANG Next

**A video game on a strip of LED lights, played with a doorstop spring.**

You're the green dot. Bend the spring to run along the strip, and flick it to "twang" the red enemies out of your way. Dodge the lava, ride the conveyors, reach the blue exit, and beat the boss at the end. It's a one-dimensional dungeon crawler, and it's far more fun than that sounds.

TWANG Next is a ground-up rebuild of [TWANG32](https://github.com/bdring/TWANG32), Bart Dring's ESP32 version of [Critters' TWANG](https://github.com/Critters/TWANG), which was inspired by Robin Baumgarten's *Line Wobbler*. The original 20 levels and the way they feel are kept exactly. Everything around them is new.

<p>
  <img src="docs/images/web-editor.png" alt="The level editor in the TWANG web app" width="64%">
  <img src="docs/images/phone-sound.png" alt="The TWANG web app on a phone, showing the sound settings" width="30%">
</p>

## What's new

- **33 levels** instead of 20: the originals, then 13 new ones that introduce new enemies (armored, chasers, splitters, phantoms), ice, darkness, gems, extra lives, checkpoints and a five-hit final boss.
- **Endless mode** that builds fair levels forever, plus practice mode and difficulty settings.
- **Real sound:** a 20-voice synthesizer and dark, tense background music that builds as danger gets close.
- **A web app on your phone.** The game makes its own Wi-Fi network. Join it and you get a live view of the strip, all the settings, high scores and stats.
- **A level editor:** reorder levels by dragging, edit anything, build new ones, and test them on the strip.
- **An optional wireless spring** on 925 MHz with a rechargeable battery and vibration. It responds faster than the original wire did.

## Try it first, for free

The game runs in your web browser with no hardware at all. Download **TWANG-Next-…-web.html** from the [latest release](https://github.com/au12/Twang-Next/releases/latest) and open it. Arrow keys move you, Space twangs. On a phone, use the on-screen spring or tilt the phone and flick it.

## Build one

**[Open the step-by-step build guide](https://raw.githack.com/au12/Twang-Next/main/docs/build-guide.html)** for the parts list, wiring diagrams, flashing and setup, with a checklist that remembers your progress. (It's also in this repo as [docs/build-guide.html](docs/build-guide.html).)

There are three ways in, from easiest to most involved:

| You have... | What to do | Time |
|---|---|---|
| A TWANG32 board or kit | Flash the ready-made firmware (below) and play | 20 minutes |
| A TWANG32 board, and you want the wireless spring | Add a small radio to the board and build the battery controller | A weekend |
| Nothing yet | Build the main unit from an ESP32 board, a LED strip and an amplifier, then add the controller | A weekend or two |

### What you need

**The main unit** (the box that runs the game):
- An ESP32 board with the classic ESP32 chip (the TWANG32 board uses a NodeMCU-32S)
- An APA102 ("DotStar") LED strip, 144 LEDs or more (WS2812B works too)
- A 5 V power supply big enough for the strip (5 V 4 A for 144 LEDs)
- A speaker and amplifier (the TWANG32 board has one; a MAX98357A sounds much better)

**The spring**, one of:
- *Wired:* an Adafruit LSM6DSOX motion sensor (or the old MPU6050) on a doorstop spring
- *Wireless:* a Seeed XIAO ESP32-C3, an Adafruit LSM6DSOX, two Adafruit RFM69HCW 915 MHz radios, a 2000 mAh battery and a USB-C charger board

The full list with notes is in the build guide, [docs/HARDWARE.md](docs/HARDWARE.md) and [docs/CONTROLLER.md](docs/CONTROLLER.md).

### Put the game on the board (no programming tools needed)

1. Download the firmware from the [latest release](https://github.com/au12/Twang-Next/releases/latest), or use [`firmware/twang-next-stock-merged.bin`](firmware/) from this repo. It's built for the stock TWANG32 board.
2. Open [esptool-js](https://espressif.github.io/esptool-js/) in Chrome or Edge on a computer and plug the ESP32 in over USB.
3. Click **Connect**, pick the board's port, set the address to **0x0**, choose the file and click **Program**.
4. When it's done, press the board's reset button. The strip plays a green startup animation.

### Set it up from your phone

1. Join the Wi-Fi network **TWANG** (password `12345678`). The TWANG page opens by itself, or go to http://192.168.4.1.
2. **Setup → LED strip:** enter how many LEDs your strip has.
3. **Setup → Spring:** let the spring hang still and tap **Calibrate level**, then flick it and adjust **Twang sensitivity** until a real flick counts and a bump doesn't.
4. **Setup → Wi-Fi** (optional): add your home network, and TWANG is also at http://twang.local.
5. Play.

Later updates install from the same page: **Setup → System → Update firmware** with the `-firmware.bin` file from a release (not the `-merged` one).

## When something's off

| What you see | What to try |
|---|---|
| The player creeps along on its own | Calibrate again with the spring still, then raise *Dead zone* by 2 |
| Twang fires by itself, or never | Watch the wobble meter in Setup → Spring and move *Twang sensitivity* |
| Colors are wrong (the player isn't green) | Change `LED_COLOR_ORDER` in `TWANG32/config.h` and build from source |
| No sound | Check the amplifier's power, then Sound → Sound effects → *Twang* |
| Can't find the web page | Join the TWANG Wi-Fi, then go to http://192.168.4.1 |
| Wireless spring won't connect | See the troubleshooting table in [docs/CONTROLLER.md](docs/CONTROLLER.md) |

Plug the board into a computer and open a serial monitor at 115200 baud: it prints what it found at startup, and typing `?` shows its status.

## Make it yours

- **Levels:** the **Levels** tab is a full editor. Your campaign is saved on the device and can be exported and shared. The file format is in [docs/LEVELS.md](docs/LEVELS.md).
- **Settings:** brightness, power limit, lives, difficulty, music and volume, the screensaver and more are all in the web app. Nothing needs recompiling.
- **What to do next, in order:** [docs/ROADMAP.md](docs/ROADMAP.md) breaks the whole project into evenings, from first light to a finished wall-mounted game.

---

## For developers

### Building the firmware

Arduino IDE 2 or `arduino-cli`:
- Boards Manager: **esp32 by Espressif**, version 3.x or 4.x (tested with 3.3.13 and 4.0.0)
- Libraries: **FastLED**, **ESP Async WebServer** and **Async TCP** (both by ESP32Async), and **RadioLib** 7 or 8 (needed to compile even if you don't fit the radio)
- Board **ESP32 Dev Module**, Partition Scheme **Minimal SPIFFS (1.9MB APP with OTA/190KB SPIFFS)**
- Open `TWANG32/TWANG32.ino`. Hardware choices (strip type, audio output, pins) live in `TWANG32/config.h`.
- The wireless controller is a separate sketch, `controller/TWANGController`, for the board **XIAO_ESP32C3**.

```
arduino-cli compile -b esp32:esp32:esp32:PartitionScheme=min_spiffs TWANG32
arduino-cli compile -b esp32:esp32:XIAO_ESP32C3 controller/TWANGController
```

PlatformIO works for the main unit too: `pio run -t upload` (see `platformio.ini`).

The web app is compiled into the firmware. If you change anything under `web/` or the stock campaign, rebuild it first:

```
bash wasm/build.sh      # game engine -> build/twang.wasm (needs clang with the wasm32 target)
python3 web/build.py    # -> build/web/index.html and TWANG32/src/app/web_ui.h
```

### Working without hardware

```
npm install
node tools/virtual-device.mjs     # http://localhost:8080
```

The virtual device runs the real game engine behind the same API as the firmware, so the phone UI works against it exactly as it does against the board.

### Tests

```
bash tests/run.sh           # engine, every level played by a bot, audio, wireless protocol; under ASan/UBSan
python3 tests/ui_smoke.py   # simulator UI in headless Chrome
python3 tests/ui_device.py  # device-mode UI against the virtual device
```

GitHub Actions runs the tests and builds both firmwares on every push. Bumping `VERSION` on `main` publishes a release with the binaries attached.

### Where things are

```
TWANG32/                 the main unit's Arduino sketch (open TWANG32.ino)
  config.h               your hardware: strip type, pins, audio output
  src/core/              the game, synth and music: portable C++, no Arduino
  src/app/               settings, stats, web server, main loop
  src/hal/               controls (wired sensor + 915 MHz receiver), audio output
  src/link/              wireless protocol, radio setup and motion-sensor driver, shared with the controller
controller/              the wireless controller sketch (XIAO ESP32-C3)
campaign/                next.json (stock, 33 levels), classic.json (the original 20)
web/                     the web app and its bundler
wasm/                    WebAssembly bindings for the browser version
firmware/                prebuilt binaries
tools/                   virtual device, header sync
tests/                   native and browser tests
docs/                    build guide, hardware, controller, levels, roadmap
parts/                   PCB and enclosure files from the original project
```

## Credits and license

TWANG by Critters; TWANG32 and its hardware by Bart Dring ([buildlog.net](http://www.buildlog.net/blog?s=twang)); inspired by Robin Baumgarten's Line Wobbler. Fire2012 screensaver by Mark Kriegsman. Fonts: Nasalization by Typodermic Fonts (display) and Archivo (SIL Open Font License, see `web/fonts`). Licensed Creative Commons 4.0 Attribution-ShareAlike, like the original.
