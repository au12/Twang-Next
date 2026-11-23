# Wireless controller

A battery-powered spring that talks to the main unit on 925 MHz. The game, LEDs and sound stay on the main ESP32. The controller only senses the spring and streams it, 400 times a second. From spring to game takes about 3–4 ms plus the game's normal 60 Hz tick. That beats the original wired build, whose 5-frame filter alone lagged about 33 ms.

Why 925 MHz: it stays out of 2.4 GHz entirely (Wi-Fi, Bluetooth, Zigbee) and clear of Z-Wave (908.4 / 916 MHz) and Z-Wave Long Range (912 / 920 MHz).

For a step-by-step version with diagrams and a checklist, open the [build guide](https://raw.githack.com/au12/Twang-Next/main/docs/build-guide.html) (also in this folder as `build-guide.html`; download it and open it in any browser).

## Parts

| Part | Notes |
|---|---|
| Seeed Studio XIAO ESP32-C3 | Controller brain |
| Adafruit LSM6DSOX 6-DoF (product 4438) | At the tip of the spring. Its wake-on-motion lets the controller sleep |
| Adafruit RFM69HCW 915 MHz breakout (product 3070) | One for the controller, **one more for the main unit** |
| 3.7 V LiPo, 2000 mAh, with protection | See "Living with it" below |
| USB-C TP4056 charger with protection (e.g. HiLetgo 1 A board) | Charges at 1 A and protects the cell. Used instead of the XIAO's slow built-in charger |
| Small slide switch | Between the charger's output and the XIAO |
| 2 × 220 kΩ resistors | Battery voltage sensing (optional but recommended) |
| 100 nF ceramic capacitor | Optional: steadies the battery reading |
| Coin vibration motor module (3–5 V, with driver transistor) | Optional haptics |
| Solid-core wire, 78 mm × 2 | Quarter-wave antennas for both radios |
| The doorstop spring and a weighted base | Battery and electronics go in the base, not on the spring |

## Wiring: controller

GPIO numbers with the XIAO's printed labels. Power everything from the XIAO's **3V3** pin.

| XIAO pin | GPIO | Goes to |
|---|---|---|
| D0 | 2 | Middle of the 220k / 220k divider between battery + (after the switch) and GND |
| D1 | 3 | LSM6DSOX **I1** (motion interrupt; wakes the controller) |
| D2 | 4 | RFM69 **G0** |
| D3 | 5 | Vibration motor module **IN** (optional) |
| D4 | 6 | LSM6DSOX **SDA** |
| D5 | 7 | LSM6DSOX **SCL** |
| D6 | 21 | RFM69 **CS** |
| D7 | 20 | RFM69 **RST** |
| D8 | 8 | RFM69 **SCK** |
| D9 | 9 | RFM69 **MOSI** ⚠ the XIAO prints "MISO" here |
| D10 | 10 | RFM69 **MISO** ⚠ the XIAO prints "MOSI" here |
| 3V3 | | LSM6DSOX **VIN**, RFM69 **VIN**, motor module **VCC** |
| GND | | Everything's GND |

**Yes, D9 and D10 are swapped on purpose.** GPIO9 decides how the ESP32-C3 boots: if it's low at power-up, the chip waits for a firmware upload instead of running. The radio drives its MISO line, so it isn't allowed on GPIO9. MOSI is only ever driven by the XIAO, so it goes there. The ESP32-C3 can route SPI to any pin, and the firmware is set up for this wiring.

Why the other pins: only GPIO 0–5 can wake an ESP32-C3 from deep sleep, so the motion interrupt is on GPIO3. The battery divider on GPIO2 is Seeed's recommended setup.

**The spring:** five thin wires run up to the LSM6DSOX: 3V3, GND, SDA, SCL and I1. Solder them; the snap-in cable connectors on the Adafruit board won't survive thousands of twangs. Leave a strain-relief loop at the base. The sensor board's power LED draws about a milliamp all the time. Cut its **LED** jumper on the back if your board has one, or remove the LED.

**Battery and charger:**

```
LiPo + ──── B+  ┌──────────────┐  OUT+ ──── switch ──┬── XIAO BAT+  (pad on the underside)
LiPo − ──── B−  │ TP4056 board │  OUT− ──────────────┴── XIAO BAT−
                └─── USB-C ────┘   220k / 220k divider from the switched + to GND, middle to D0
                                   (optional 100 nF from D0 to GND)
```

- The battery goes on the charger's **B+/B−**. The XIAO takes its power from the charger's **output** pads (**OUT+/OUT−**, sometimes printed just **+/−**). The output passes through the board's protection chip, so the cell can't be over-discharged or shorted.
- Feed the XIAO through its **BAT pads, not its 5V pin.** The 5V pin connects straight to the XIAO's USB, so plugging in to flash would push 5 V back into the battery circuit. Through the BAT pads, flashing over the XIAO's USB-C with the battery connected is fine. With the switch on, the XIAO's own small charger also tops up the cell while it's plugged in; that's harmless.
- The switch sits after the charger, so the controller charges with the switch off.
- **Check the polarity before you solder.** JST battery leads aren't standardized between vendors, and reversing them destroys the charger.
- The HiLetgo board charges at 1 A. That suits a 2000 mAh cell. For a cell under 1000 mAh, swap its 1.2 kΩ PROG resistor for a larger one (2.4 kΩ ≈ 500 mA).
- Leave a small window or light pipe in the base for the charger's two LEDs (charging and full).

**Antenna:** solder a 78 mm straight wire to the RFM69's **ANT** pad. Point it up, and keep it away from the steel spring.

## Wiring: main unit

The receiver goes on the main ESP32's spare SPI pins (set in `TWANG32/config.h`). It's detected automatically at boot. On the stock TWANG32 board none of these pins go to a terminal, so solder wires to the ESP32 module's header pins.

| RFM69 breakout | ESP32 |
|---|---|
| VIN | **3V3** (not 5 V: the breakout's inputs expect the logic level on VIN) |
| GND | GND |
| SCK | GPIO18 |
| MISO | GPIO19 |
| MOSI | GPIO23 |
| CS | GPIO5 |
| RST | GPIO4 |
| G0 | GPIO32 |

Put the same 78 mm antenna on it, vertical, and keep it out from behind the LED strip's aluminium channel. A wired sensor on the original I2C pins (21/22) still works as a fallback, LSM6DSOX or MPU6050.

## Flashing

1. **Main unit:** install the **RadioLib** library (Library Manager; version 7 or 8 both work), then build and flash `TWANG32` as usual. The serial log should say `915 MHz radio ready on 925.000 MHz`.
2. **Controller:** in the Arduino IDE pick the board **XIAO_ESP32C3**, open `controller/TWANGController/TWANGController.ino`, and upload over USB-C. Or write `firmware/twang-controller-xiao-esp32c3-merged.bin` at address `0x0` with esptool-js. `NET_ID` in `controller_config.h` must match **Setup → Wireless controller → Radio network** on the main unit (both default to 42).
3. Open the serial monitor (115200). Every two seconds the controller prints its channel, `linked` or `hunting`, how the main unit hears it, and the battery voltage.

The compiler prints a RadioLib warning about "USB CDC for debug output". It only matters if you turn on RadioLib's debug logging; ignore it.

## First run

1. Switch the controller on. It hunts across the three channels and links within a second or two.
2. On your phone: **Setup → Wireless controller** shows "Connected, in control", the signal, packet rate (about 400/s) and battery.
3. **Setup → Spring:** let the spring hang still and press **Calibrate level**. Pick the **Tilt axis** that moves the meter when you tilt the spring, and flip **Reverse direction** if forward is backward. The Adafruit board is oriented differently from the old GY-521, so expect to change the axis once.
4. Flick the spring and watch the wobble meter turn blue. Set **Twang sensitivity** so a deliberate flick twangs and walking past doesn't. The original game's threshold is 230°/s.
5. Press **Buzz the controller** to test haptics.

## Living with it

- **Sleep:** after 3 minutes without movement the controller sleeps. It then draws roughly 0.1–0.3 mA, mostly the two breakout boards' voltage regulators, so a charged pack lasts months on the shelf. A nudge of the spring wakes it in well under a second, with a short buzz. Change `SLEEP_AFTER_S` in `controller_config.h`.
- **No sensor:** if the motion sensor stops answering (a broken spring wire), the controller reports it on the Setup page, stays awake 30 seconds, then sleeps and checks again every minute instead of draining the battery.
- **Battery:** in play the controller draws roughly 25–35 mA (an estimate; the Setup page shows the real voltage over time), so 2000 mAh is about 60–80 hours of play. Charge it through the TP4056 board's USB-C: about 1 A, so a flat pack fills in 2½–3 hours. Playing while it's plugged in works, but this kind of charger can't tell the controller's draw from the battery's, so it may stop around 95%. A charge with the switch off tops it up.
- **Low battery:** below 3.45 V the Setup page says "charge soon". Below 3.25 V the controller buzzes once and sleeps, checking every 10 minutes, to protect the cell.
- **Haptics are acknowledged:** a buzz request rides on the next downlink and is repeated until the controller confirms it, so a missed radio window can't swallow it.
- **Interference:** the main unit tracks packet loss. If a channel stays above 30% loss for 2 seconds, it moves both ends to the next of three frequencies (925.0, 922.6, 926.6 MHz). They're fixed in `TWANG32/src/link/twang_link.h`, compiled into both ends so they always agree. If you change them, run `tools/sync-link.sh` and reflash both.
- **Legal note:** the radio runs at −2 dBm, the lowest the RFM69HCW can go, on a fixed frequency in the 902–928 MHz band. With a quarter-wave wire that's close to FCC Part 15.249's field-strength limit (50 mV/m at 3 m, about −1 dBm EIRP). Part 15.23 covers a few home-built, not-for-sale units built with good engineering practice, which this is; it isn't a certified product. Don't raise `TX_POWER_DBM`: at room distance the link has over 40 dB to spare.

## Troubleshooting

| Symptom | Likely cause |
|---|---|
| Controller always `hunting` | `NET_ID` mismatch, a missing antenna on either end, or the main unit's radio wasn't found (check its serial log) |
| Serial says `radio NOT FOUND` and it buzzes long | SPI wiring. Check SCK, CS, and that MOSI is on **D9** and MISO on **D10** (the reverse of the XIAO's labels). Check the breakout has power |
| XIAO won't enter upload mode when you hold BOOT | Uploads normally work without BOOT. If you need it: GPIO8 (D8, the radio's SCK) must be high then. Unplug the radio, or add a 10 kΩ pull-up from D8 to 3V3 |
| Sleeps right after waking | Battery under 3.25 V, or a bad divider reading: set `HAS_BATTERY_SENSE 0` if you left the divider out |
| Battery voltage jumps around on the Setup page | Add the 100 nF capacitor from D0 to GND |
| Dead even though the battery is charged | The TP4056 board's protection tripped (after a short or a fully flat cell). Plug its USB-C in for a moment to reset it |
| Never sleeps | The spring is twitching above `MOTION_DPS` (raise it), or something on the shelf vibrates |
| Player drifts | Calibrate with the spring at rest, then raise the dead zone by 2 |
