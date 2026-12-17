/*
  Arduino Uno + MPU6050 Accelerometer + RGB LED + Buzzer
  Tilt the sensor -> RGB color changes + buzzer beeps
  Default (flat) = OFF + silent

  Wiring:
  MPU6050 VCC -> Arduino 5V
  MPU6050 GND -> Arduino GND
  MPU6050 SCL -> Arduino A5
  MPU6050 SDA -> Arduino A4

  RGB LED (Common Cathode - longest leg to GND):
  Red leg   -> 220 ohm resistor -> Arduino D9
  Green leg -> 220 ohm resistor -> Arduino D10
  Blue leg  -> 220 ohm resistor -> Arduino D11
  Common (longest) -> Arduino GND

  BUZZER (3-pin module - confirmed):
  Module VCC -> Arduino 5V
  Module GND -> Arduino GND
  Module SIG / I/O / S -> Arduino D6  (PWM pin for volume)
  This module is ACTIVE-LOW: SIG LOW = beep ON, SIG HIGH = OFF.
  Code is set BUZZER_ACTIVE_LOW = true below to match.
  Volume: BUZZER_VOLUME 0-255, lower = quieter. If still loud, add 100-220 ohm resistor in series with VCC, or tape over buzzer hole.
  (Bare 2-pin buzzer instead: + -> D6, - -> GND, set BUZZER_ACTIVE_LOW = false)

  If your RGB is Common Anode (longest leg to 5V):
  Change COMMON_ANODE to true below.

  Buzzer type:
  - ACTIVE buzzer (beeps with just 5V): keep PASSIVE_BUZZER = false
  - PASSIVE buzzer (needs tone, silent on plain 5V): set PASSIVE_BUZZER = true
  Test: touch buzzer + to 5V, - to GND. Loud beep = active. Click/silent = passive.

  Colors + beeps (no continuous beep - all short bursts):
  - Flat / no tilt        = OFF, silent (default)
  - Tilt X                = RED + SLOW beeps (2 x 350ms, slow gap)
  - Tilt Y                = GREEN + FAST beeps (4 x 80ms, fast gap)
  - Tilt X + Y (diagonal) = YELLOW + 2 medium beeps (150ms)
  - Flip face-down        = BLUE + ULTRA-FAST beeps (6 x 50ms, faster than Green)
  - Diagonal + flip       = PURPLE / CYAN / WHITE + 2 medium beeps
  Beeps STOP after 1 second with no movement (LED stays, buzzer silent until you move again).
  All at full 255 brightness, held for COLOR_HOLD_MS.
*/

#include <Wire.h>

const int MPU_ADDR = 0x68;
const int redPin = 9;
const int greenPin = 10;
const int bluePin = 11;
const int buzzerPin = 6; // PWM pin - allows volume control (was D8)

const bool COMMON_ANODE = false;  // set true if longest leg goes to 5V
const bool PASSIVE_BUZZER = false; // true = passive (tone), false = active (on/off)
const bool BUZZER_ACTIVE_LOW = true; // 3-pin module confirmed: SIG LOW = ON, HIGH = OFF. Set false only for bare 2-pin buzzer (+ to D6).

// ---- Tune these ----
const int COLOR_HOLD_MS = 800;   // how long each color stays
const int TILT_THRESHOLD = 3500; // tilt must exceed this to light up
const int MIX_MARGIN = 2500;     // if X and Y within this, show YELLOW
const int BEEP_MS = 150;         // medium beep (Yellow / mixed colors)
const int SLOW_BEEP_MS = 350;    // RED slow beep length
const int SLOW_GAP_MS = 300;     // RED slow gap between beeps
const int FAST_BEEP_MS = 80;     // GREEN fast beep length
const int FAST_GAP_MS = 80;      // GREEN fast gap between beeps
const int ULTRA_BEEP_MS = 50;    // BLUE ultra-fast beep (faster than Green)
const int ULTRA_GAP_MS = 50;     // BLUE ultra-fast gap
const int MOVE_THRESHOLD = 800;  // sum of X+Y+Z change above this = movement
const int STILL_TIMEOUT_MS = 1000; // stop beeps after 1s with no movement
const int BEEP_FREQ = 2000;      // Hz, passive buzzer only
const int BUZZER_VOLUME = 60;    // 0-255, lower = quieter. 255 = full loud, 40-80 = quiet. Active buzzer only; passive needs series resistor.
// --------------------

int16_t AcX, AcY, AcZ;
int lastR = -1, lastG = -1, lastB = -1;
int16_t prevX = 0, prevY = 0, prevZ = 0;
unsigned long lastMoveMs = 0;
bool firstRead = true;

void setColor(int r, int g, int b) {
  if (COMMON_ANODE) {
    r = 255 - r;
    g = 255 - g;
    b = 255 - b;
  }
  analogWrite(redPin, r);
  analogWrite(greenPin, g);
  analogWrite(bluePin, b);
}

void buzzerOff() {
  if (PASSIVE_BUZZER) {
    noTone(buzzerPin);
    digitalWrite(buzzerPin, BUZZER_ACTIVE_LOW ? HIGH : LOW);
  } else {
    analogWrite(buzzerPin, BUZZER_ACTIVE_LOW ? 255 : 0);
  }
}

void beepOnce(int ms) {
  if (PASSIVE_BUZZER) {
    // tone() volume is fixed - use a 100-220 ohm series resistor to quiet a passive buzzer
    tone(buzzerPin, BEEP_FREQ, ms);
    delay(ms + 20);
    buzzerOff();
  } else {
    analogWrite(buzzerPin, BUZZER_ACTIVE_LOW ? (255 - BUZZER_VOLUME) : BUZZER_VOLUME);
    delay(ms);
    buzzerOff();
  }
}

void beepPattern(int r, int g, int b) {
  if (r == 0 && g == 0 && b == 0) return; // OFF = silent
  if (r == 255 && g == 0 && b == 0) {     // RED = SLOW beeps (2 slow)
    beepOnce(SLOW_BEEP_MS); delay(SLOW_GAP_MS); beepOnce(SLOW_BEEP_MS);
  } else if (r == 0 && g == 255 && b == 0) { // GREEN = FAST beeps (4 fast)
    for (int i = 0; i < 4; i++) {
      beepOnce(FAST_BEEP_MS);
      if (i < 3) delay(FAST_GAP_MS);
    }
  } else if (r == 0 && g == 0 && b == 255) { // BLUE/flip = ULTRA-FAST beeps (6x50ms, faster than Green, NOT continuous)
    for (int i = 0; i < 6; i++) {
      beepOnce(ULTRA_BEEP_MS);
      if (i < 5) delay(ULTRA_GAP_MS);
    }
  } else if (r == 255 && g == 255 && b == 0) { // YELLOW = 2 medium beeps
    beepOnce(BEEP_MS); delay(100); beepOnce(BEEP_MS);
  } else if (r + g + b >= 510) { // PURPLE/CYAN/WHITE = 2 medium beeps
    beepOnce(BEEP_MS); delay(100); beepOnce(BEEP_MS);
  } else {
    beepOnce(BEEP_MS);
  }
}

void setup() {
  Serial.begin(9600);
  Wire.begin();
  
  // Wake up MPU6050
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x6B);
  Wire.write(0);
  Wire.endTransmission(true);

  pinMode(redPin, OUTPUT);
  pinMode(greenPin, OUTPUT);
  pinMode(bluePin, OUTPUT);
  pinMode(buzzerPin, OUTPUT);
  buzzerOff();

  // No startup test - start directly OFF + silent (default)
  setColor(0, 0, 0);
  lastR = 0; lastG = 0; lastB = 0;
}

void loop() {
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x3B); // starting register for accel data
  Wire.endTransmission(false);
  Wire.requestFrom(MPU_ADDR, 6, true);

  AcX = Wire.read() << 8 | Wire.read();
  AcY = Wire.read() << 8 | Wire.read();
  AcZ = Wire.read() << 8 | Wire.read();

  // Movement detection: stop beeps after 1s still
  if (firstRead) {
    prevX = AcX; prevY = AcY; prevZ = AcZ;
    lastMoveMs = millis();
    firstRead = false;
  }
  int moveDelta = abs(AcX - prevX) + abs(AcY - prevY) + abs(AcZ - prevZ);
  prevX = AcX; prevY = AcY; prevZ = AcZ;
  if (moveDelta > MOVE_THRESHOLD) lastMoveMs = millis();
  bool stillTooLong = (millis() - lastMoveMs > STILL_TIMEOUT_MS);
  if (stillTooLong) buzzerOff(); // no movement for 1s -> buzzer stopped

  int ax = abs(AcX);
  int ay = abs(AcY);
  bool flipped = (AcZ < -8000); // face-down

  int r = 0, g = 0, b = 0;
  const char* colorName = "OFF (flat/default)";

  bool tiltX = ax >= TILT_THRESHOLD;
  bool tiltY = ay >= TILT_THRESHOLD;

  if (!tiltX && !tiltY && !flipped) {
    r = 0; g = 0; b = 0;
    colorName = "OFF (flat/default)";
  } else if (tiltX && tiltY && abs(ax - ay) <= MIX_MARGIN && !flipped) {
    r = 255; g = 255; b = 0;
    colorName = "YELLOW (X+Y diagonal)";
  } else if (tiltX && tiltY && abs(ax - ay) <= MIX_MARGIN && flipped) {
    r = 255; g = 255; b = 255;
    colorName = "WHITE (X+Y+flip)";
  } else if (tiltX && !tiltY && !flipped) {
    r = 255; g = 0; b = 0;
    colorName = "RED (X tilt)";
  } else if (!tiltX && tiltY && !flipped) {
    r = 0; g = 255; b = 0;
    colorName = "GREEN (Y tilt)";
  } else if (!tiltX && !tiltY && flipped) {
    r = 0; g = 0; b = 255;
    colorName = "BLUE (flipped)";
  } else if (tiltX && flipped) {
    r = 255; g = 0; b = 255;
    colorName = "PURPLE (X+flip)";
  } else if (tiltY && flipped) {
    r = 0; g = 255; b = 255;
    colorName = "CYAN (Y+flip)";
  } else if (tiltX && tiltY) {
    if (ax > ay) { r = 255; g = 0; b = 0; colorName = "RED (X stronger)"; }
    else         { r = 0; g = 255; b = 0; colorName = "GREEN (Y stronger)"; }
  }

  // Only update + beep + hold when color actually changes
  if (r != lastR || g != lastG || b != lastB) {
    setColor(r, g, b);
    if (!stillTooLong) beepPattern(r, g, b); // silent if still for 1s+
    else buzzerOff();
    lastR = r; lastG = g; lastB = b;
    Serial.print(colorName);
    Serial.print("  X:"); Serial.print(AcX);
    Serial.print(" Y:"); Serial.print(AcY);
    Serial.print(" Z:"); Serial.println(AcZ);
    delay(COLOR_HOLD_MS); // hold this color
  } else {
    if (r == 0 && g == 0 && b == 0) buzzerOff(); // force OFF every loop when flat
    delay(100); // same color, just re-check soon
  }
}
