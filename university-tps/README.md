# University TPs (Arduino)

Lab sessions from my embedded systems course. Each TP has a sketch folder, the lab sheet (PDF) and a written report (`.docx`, in French).

| TP | Topic | Sketches |
|---|---|---|
| TP 1 | Introduction to Arduino | `led-blink`, `led-button`, `led-fade-pwm` |
| TP 2 | External interrupts | `interrupt-led-toggle` |
| TP 3 | Ultrasonic sensor and I2C LCD | `hcsr04-distance`, `i2c-scanner`, `lcd-test` |
| TP 4 | Weather station: DHT11, LCD, photocell and buzzer | `01-dht11-serial`, `02-dht11-lcd`, `03-full-station` |

## Folders

| Folder | What's inside |
|---|---|
| [`tp-sketches/`](tp-sketches/) | Arduino sketches (`.ino`), one folder per TP |
| [`TPs/`](TPs/) | Lab sheets (PDF) |
| [`report/`](report/) | Lab reports (`.docx`) |

## How to run a sketch

1. Install the Arduino IDE.
2. Open the `.ino` file (the folder and the file must share the same name).
3. Choose your board and port, then upload.

The LCD and DHT11 sketches need the matching libraries (LiquidCrystal I2C and a DHT sensor library) from the Library Manager.

## To do

- [ ] Add a wiring diagram or photo for each TP
- [ ] Add TP 5 onward
- [ ] Add the exact library names and versions used in TP 3 and TP 4
