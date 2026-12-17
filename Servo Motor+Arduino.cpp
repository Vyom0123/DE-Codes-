/*
  Servo Motor Interface with Arduino Uno

  LIBRARY:
  - Servo.h (built into Arduino IDE, no installation needed)

  CONNECTIONS (Servo Motor -> Arduino Uno):
  - Brown wire  (-ve supply)      -> GND
  - Red wire    (+ve supply)      -> 5V
  - Orange wire (Signal / PWM)    -> Pin 6 (any PWM pin: 3, 5, 6, 9, 10, 11)
*/

#include <Servo.h>

Servo myServo;              // Create a servo object
const int servoPin = 6;     // PWM pin connected to the signal wire

void setup() {
  myServo.attach(servoPin); // Attach the servo to pin 6
}

void loop() {
  // Move to 0 degrees
  myServo.write(0);
  delay(1000);

  // Move to 90 degrees
  myServo.write(90);
  delay(1000);

  // Move to 180 degrees
  myServo.write(180);
  delay(1000);

  // Move back to 90 degrees
  myServo.write(90);
  delay(1000);
}
