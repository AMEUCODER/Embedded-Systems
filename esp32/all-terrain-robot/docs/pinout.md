# Pinout

## ESP32 to motor drivers
| Signal | Left driver (A4) | Right driver (A2) |
|---|---|---|
| RPWM (forward PWM) | GPIO25 | GPIO32 |
| LPWM (reverse PWM) | GPIO26 | GPIO33 |
| R_EN + L_EN (tied together) | GPIO27 | GPIO18 |
| VCC | 5 V (AMS1117) | 5 V (AMS1117) |
| GND | ESP32 GND | ESP32 GND |
| R_IS / L_IS | not connected | not connected |

## Power
| From | To |
|---|---|
| Battery + | Driver A2 B+, Driver A4 B+, AMS1117 VIN+ |
| Battery - | Driver A2 B-, Driver A4 B-, AMS1117 GND (input) |
| AMS1117 VOUT+ (5 V) | ESP32 VIN, Driver A2 VCC, Driver A4 VCC |
| AMS1117 GND (output) | ESP32 GND |

## Motors
| Driver output | Connected to |
|---|---|
| A4 A+ / A- | M3 and M4 (left side, in parallel) |
| A2 A+ / A- | M1 and M2 (right side, in parallel) |

> Assumption: A+/A- are the motor outputs and B+/B- the battery input. Check the silkscreen on your IBT-2 (M+/M- = motor, B+/B- = supply) before powering on.
