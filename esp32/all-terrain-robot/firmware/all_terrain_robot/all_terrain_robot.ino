/*
  All Terrain Robot (Tout Terrain) - 4WD rover (ESP32 + 2x BTS7960/IBT-2 + 4 DC motors)
  Skid steering: A4 drives the LEFT motors (M3, M4), A2 drives the RIGHT motors (M1, M2).

  Wiring (as in hardware/all_terrain_robot.fzz):
    Left  driver (A4): RPWM=GPIO25  LPWM=GPIO26  R_EN+L_EN=GPIO27
    Right driver (A2): RPWM=GPIO32  LPWM=GPIO33  R_EN+L_EN=GPIO18

  Control: Bluetooth Classic serial, device name "ToutTerrain".
  Use any "Bluetooth Serial Controller" phone app. Commands (one char):
    F forward   B backward   L spin left   R spin right   S stop
    G forward-left   I forward-right   H back-left   J back-right
    0..9 speed (0 = slow ... 9 = max)       q = full speed
  Same commands also work from the USB Serial Monitor (115200).

  Requires ESP32 Arduino core 3.x (uses ledcAttach / ledcWrite(pin, duty)).
*/
#include "BluetoothSerial.h"

// ---------------- Pins ----------------
const int L_RPWM = 25, L_LPWM = 26, L_EN = 27;   // left side  (driver A4)
const int R_RPWM = 32, R_LPWM = 33, R_EN = 18;   // right side (driver A2)

// ---------------- Settings ----------------
const int PWM_FREQ = 20000;      // 20 kHz: silent, BTS7960 handles up to 25 kHz
const int PWM_BITS = 8;          // duty 0..255
const bool INVERT_LEFT  = false; // set true if the left side runs backwards
const bool INVERT_RIGHT = false; // set true if the right side runs backwards
const unsigned long TIMEOUT_MS = 500;  // stop if no command received (safety)

int speedLevel = 200;            // 0..255
unsigned long lastCmd = 0;

BluetoothSerial BT;

// Drive one side. v in -255..255 (positive = forward)
void driveSide(int rpwm, int lpwm, int en, int v, bool invert) {
  if (invert) v = -v;
  v = constrain(v, -255, 255);
  if (v == 0) {
    ledcWrite(rpwm, 0);
    ledcWrite(lpwm, 0);
    digitalWrite(en, LOW);
    return;
  }
  digitalWrite(en, HIGH);
  if (v > 0) { ledcWrite(lpwm, 0); ledcWrite(rpwm, v); }
  else       { ledcWrite(rpwm, 0); ledcWrite(lpwm, -v); }
}

void drive(int left, int right) {
  driveSide(L_RPWM, L_LPWM, L_EN, left,  INVERT_LEFT);
  driveSide(R_RPWM, R_LPWM, R_EN, right, INVERT_RIGHT);
}

void handleCommand(char c) {
  lastCmd = millis();
  int s = speedLevel;
  switch (c) {
    case 'F': drive( s,  s); break;
    case 'B': drive(-s, -s); break;
    case 'L': drive(-s,  s); break;            // spin on the spot
    case 'R': drive( s, -s); break;
    case 'G': drive(s / 3,  s); break;         // forward-left
    case 'I': drive( s, s / 3); break;         // forward-right
    case 'H': drive(-s / 3, -s); break;        // back-left
    case 'J': drive(-s, -s / 3); break;        // back-right
    case 'S': drive(0, 0); break;
    case 'q': speedLevel = 255; break;
    default:
      if (c >= '0' && c <= '9') speedLevel = map(c - '0', 0, 9, 90, 255);
      break;
  }
}

void setup() {
  Serial.begin(115200);

  pinMode(L_EN, OUTPUT); pinMode(R_EN, OUTPUT);
  digitalWrite(L_EN, LOW); digitalWrite(R_EN, LOW);

  ledcAttach(L_RPWM, PWM_FREQ, PWM_BITS);
  ledcAttach(L_LPWM, PWM_FREQ, PWM_BITS);
  ledcAttach(R_RPWM, PWM_FREQ, PWM_BITS);
  ledcAttach(R_LPWM, PWM_FREQ, PWM_BITS);
  drive(0, 0);

  BT.begin("ToutTerrain");
  Serial.println("Tout Terrain ready - pair with 'ToutTerrain'");
}

void loop() {
  while (BT.available())     handleCommand((char)BT.read());
  while (Serial.available()) handleCommand((char)Serial.read());

  // Failsafe: stop the motors if the controller goes silent
  if (millis() - lastCmd > TIMEOUT_MS) drive(0, 0);
}
