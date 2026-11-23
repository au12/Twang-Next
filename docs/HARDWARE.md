# Hardware

The firmware runs on the stock TWANG32 board unchanged. This page covers wiring and the upgrades that are worth it, ranked. For a step-by-step version with diagrams and a checklist, open the [build guide](https://raw.githack.com/au12/Twang-Next/main/docs/build-guide.html) (also in this folder as `build-guide.html`; download it and open it in any browser).

## Stock wiring (`TWANG32/config.h` defaults)

| Part | ESP32 pin | Notes |
|---|---|---|
| APA102 data | GPIO16 | terminal TB1 on the stock board |
| APA102 clock | GPIO17 | terminal TB1 |
| Motion sensor SDA / SCL | GPIO21 / GPIO22 | terminal TB2. LSM6DSOX (recommended) or MPU6050, at the tip of the spring |
| Audio (DAC) | GPIO25 | into the PAM8403 amp on the board |
| 915 MHz radio (optional) | SPI 18 / 19 / 23, CS 5, RST 4, G0 32, VIN on **3V3** | for the wireless controller; see [CONTROLLER.md](CONTROLLER.md) |
| I2S amp BCLK / LRC / DIN (optional) | GPIO26 / 27 / 33 | only with `AUDIO_OUT_I2S` |

The stock board only brings the original parts out to terminals. The radio and the I2S amp use pins it leaves free; solder their wires to the ESP32 module's header pins.

**Powering a wired LSM6DSOX on the stock board:** TB2's Vcc terminal is **5 V**. That's fine for the old GY-521 (it has its own regulator and 3.3 V pull-ups), but the Adafruit LSM6DSOX pulls SDA and SCL up to whatever its VIN gets, and the ESP32's pins aren't 5 V tolerant. Run the sensor's VIN from the ESP32's **3V3** pin instead, and use TB2 only for GND, SDA and SCL. (The wireless controller doesn't have this problem: there the sensor runs from 3.3 V.)

The original code declared "life LEDs" on GPIO 5, 6 and 7. They were never used, and GPIO 6/7 are wired to the flash chip on ESP32 modules, so they're gone.

## Upgrades, in order of payoff

0. **The wireless controller.** A battery-powered spring on 925 MHz that is faster than the wire. Its own guide: [CONTROLLER.md](CONTROLLER.md).
1. **An I2S amplifier: MAX98357A (about $6).** The new music is the biggest change in this build, and the ESP32's DAC is 8-bit. The firmware shapes the quantisation noise as well as it can, but a MAX98357A gives you 16-bit sound and about 3 W into 4 Ω. Wire BCLK→26, LRC→27, DIN→**33**, VIN→5 V, GND→GND, speaker to its outputs, then in `config.h` comment out `AUDIO_OUT_DAC` and enable `AUDIO_OUT_I2S`. Leave its GAIN pin unconnected (9 dB) to start. DIN isn't on GPIO25 because on the stock board GPIO25 also feeds the PAM8403, which would amplify the digital signal as noise.
2. **A real speaker.** A 3 W, 4 Ω full-range driver (40–57 mm) in a small closed box. The drone and heartbeat live below 150 Hz; a bare 28 mm speaker will lose them.
3. **Power sized for the strip.** Budget 20 mA per LED for typical play and 60 mA per LED at full white. The firmware's power limit (Setup → LED strip, default 2500 mA) dims any frame that would exceed it, so set it to your supply's rating minus about 20%. A 5 V 4 A supply is a good fit for 144 LEDs. Put a 1000 µF capacitor across the strip's power input (the stock board has one).
4. **Power the strip directly.** The stock board's barrel jack and traces weren't sized for many amps. Above about 3 A, run the strip's 5 V and ground straight from the supply and keep only data, clock and a shared ground on the board's terminal.
5. **Power injection on long strips.** Feed 5 V and ground into both ends (and every 2 m) of anything longer than about 2 m, or the far end goes brown and pink.
6. **A level shifter for long cable runs.** The ESP32 drives the strip at 3.3 V. APA102 usually accepts that over short wires; past about 30 cm of cable use a 74AHCT125 (or 74HCT245) on data and clock.
7. **An LSM6DSOX instead of the MPU6050 (Adafruit 4438, about $12).** Lower noise and drift, and a gyro range that doesn't max out on a flick, so the twang threshold is a real number you can tune. The firmware detects either sensor automatically. After swapping, re-pick the tilt axis and recalibrate in Setup: the boards are oriented differently. Power it from 3.3 V (see above).
8. **Strain relief on the spring.** The sensor wires flex every twang. Run them along the spring with heat-shrink and leave a loop at the base. Most "joystick stopped working" problems are a broken wire here.

## Building without the TWANG32 board

Any dev board with the classic ESP32 chip works, such as a 38-pin NodeMCU-32S or ESP32 DevKitC. The newer S2, S3 and C3 chips are not supported: the firmware uses the classic chip's DAC and pin layout. Wire it to match the table above and add your own amp:

- **PAM8403 module:** feed it from GPIO25 through a 10 kΩ / 1.5 kΩ divider (to bring the DAC's 3.3 V swing down to line level) and a 0.47 µF capacitor, as the stock board does. Or skip all that and use a MAX98357A in I2S mode.
- **Strip:** 5 V supply to the strip, GND shared with the ESP32, data to GPIO16 and clock to GPIO17, and a 1000 µF capacitor across the strip's power.
- **Power the ESP32** from the same 5 V into its 5V/VIN pin, through a diode (1N5817) if you'll plug in USB while the supply is on.

## Strip choices

APA102 (DotStar) is strongly preferred: it has a clock line, refreshes fast at any length, and its low-brightness range is what makes cool lava and conveyors visible. WS2812B works (set `USE_NEOPIXEL`) up to 300 LEDs; raise *Conveyor brightness* to about 40 and *Cool lava brightness* to about 15 in Setup, because NeoPixels barely light at the low values.

If the player is not green, the exit not blue and enemies not red, change `LED_COLOR_ORDER` in `config.h`.

## Bring-up checklist

Work through these with the serial monitor open (115200 baud; type `?` for status).

1. **Boots:** the serial log prints the Wi-Fi name and address. The strip plays the green startup wipe and sparkle.
2. **Spring:** Setup → Spring shows tilt and wobble moving as you move the spring. Setup → System says which sensor was found. If none was, check SDA/SCL and power. If tilt reads backwards, turn on *Reverse direction*; if it moves on the wrong axis, change *Tilt axis*.
3. **Calibrate:** let the spring hang still, press *Calibrate level*. Then lower the dead zone until the player creeps, and raise it by 2.
4. **Twang threshold:** flick the spring and watch the wobble bar turn blue. Move *Twang sensitivity* until a deliberate flick twangs and walking past the table doesn't. It's in degrees per second now; the original's threshold was 230.
5. **LEDs:** set *Number of LEDs* to your strip. The exit (blue) should be the last pixel.
6. **Sound:** Sound → Sound effects → *Twang*. If you hear nothing, check the amp's power and the `AUDIO_OUT_*` choice. Then try a music track and drag intensity.
7. **Frame rate:** Setup → System should show about 60 fps. If it's much lower with a long strip, that strip is the bottleneck (see "Strip choices").
