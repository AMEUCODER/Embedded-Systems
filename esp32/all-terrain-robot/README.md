# All Terrain Robot (Tout Terrain)

A 4-wheel-drive, skid-steer rover built around an **ESP32** and two **BTS7960 (IBT-2)** motor drivers. It is controlled from a phone over Bluetooth.

> **Status:** wiring drawn in Fritzing and firmware written. **Not yet tested on hardware.**

## Features
- 4 DC motors, tank-style steering (left and right sides driven independently)
- 20 kHz PWM, so the motors run quietly
- Bluetooth Classic control (`ToutTerrain`) plus USB Serial for testing
- Failsafe: motors stop if no command arrives for 0.5 s

## Hardware
| Part | Role |
|---|---|
| ESP32 DevKit (38-pin) | Controller |
| 2x BTS7960 / IBT-2 | Motor drivers (A4 = left, A2 = right) |
| AMS1117 5 V module | Powers the ESP32 and the driver logic |
| 2S/3S LiPo battery | Main power |
| 4x DC motors | M1, M2 (right), M3, M4 (left) |

Full list in [docs/bom.md](docs/bom.md). The wiring is in [hardware/all_terrain_robot.fzz](hardware/all_terrain_robot.fzz) (open with [Fritzing](https://fritzing.org)).

## Pinout (summary)
| Signal | Left driver | Right driver |
|---|---|---|
| RPWM | GPIO25 | GPIO32 |
| LPWM | GPIO26 | GPIO33 |
| R_EN + L_EN | GPIO27 | GPIO18 |

Complete tables in [docs/pinout.md](docs/pinout.md).

## Build and upload
1. Install the **ESP32 Arduino core 3.x** (Boards Manager, "esp32 by Espressif Systems").
2. Open `firmware/all_terrain_robot/all_terrain_robot.ino`.
3. Select the board **ESP32 Dev Module** and your COM port, then upload.

## Controls
Send one character at a time from a Bluetooth serial app (pair with `ToutTerrain`) or from the Serial Monitor at 115200 baud.

| Command | Action |
|---|---|
| `F` / `B` | Forward / backward |
| `L` / `R` | Spin left / right |
| `G` / `I` | Forward-left / forward-right |
| `H` / `J` | Back-left / back-right |
| `S` | Stop |
| `0`-`9`, `q` | Speed (0 = slow, 9 = high, `q` = full) |

If a side spins the wrong way, set `INVERT_LEFT` or `INVERT_RIGHT` to `true` in the sketch.

## Testing without hardware
- Verify the sketch compiles in Arduino IDE.
- Simulate the control pins in [Wokwi](https://wokwi.com) with LEDs on the PWM pins and drive them from the Serial Monitor. Wokwi does not support Bluetooth Classic.

## Bring-up order (real hardware)
1. ESP32 alone over USB.
2. Drivers connected, no motors.
3. One motor at low speed.
4. Whole robot with the wheels off the ground.

## Known issues / to verify
- A+/A- are assumed to be the motor outputs and B+/B- the battery input. Confirm on the real IBT-2 silkscreen.
- Use a 2S or 3S battery. A single 3.7 V cell is too low for the 5 V regulator.
- Motor direction and Bluetooth pairing are untested.

## License
MIT
