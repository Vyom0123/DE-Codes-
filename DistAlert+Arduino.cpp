/*
  Ultrasonic Distance Alert System with Arduino Uno

  LIBRARY:
  - No external library needed

  CONNECTIONS:
  Ultrasonic Sensor (HC-SR04) -> Arduino Uno
  - VCC  -> 5V          (Power supply)
  - GND  -> GND         (Common ground)
  - Trig -> Digital Pin 9   (Triggers the ultrasonic burst)
  - Echo -> Digital Pin 10  (Reads the reflected pulse duration)

  Buzzer (3-pin active-low module) -> Arduino Uno
  - VCC / (+)     -> 5V
  - GND / (-)     -> GND
  - I/O / Signal  -> Digital Pin 8
                     Active-low control: LOW = ON, HIGH = OFF

  NOTE:
  - Open Serial Monitor (Ctrl + Shift + M) and set baud rate to 9600
  - Buzzer turns ON when an object is closer than the alert distance
*/

// Pin definitions
const int trigPin = 9;
const int echoPin = 10;
const int buzzerPin = 8;

// Change this value if you want a different alert distance
const float alertDistanceCm = 20.0;

// Variables for duration and distance calculation
long duration;
float distanceCm;

void setup() {
  // Initialize serial communication for the terminal
  Serial.begin(9600);

  // Configure pin modes
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(buzzerPin, OUTPUT);

  // Buzzer is active-low, so HIGH keeps it OFF at startup
  digitalWrite(buzzerPin, HIGH);
  digitalWrite(trigPin, LOW);
}

void loop() {
  // Send a 10 microsecond trigger pulse
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  // Read the echo pulse duration (with timeout)
  duration = pulseIn(echoPin, HIGH, 30000);

  // Calculate distance in centimetres
  distanceCm = duration * 0.0343 / 2;

  // Print distance to Serial Monitor
  Serial.print("Distance: ");
  Serial.print(distanceCm);
  Serial.println(" cm");

  // Zero-reading filter:
  // distanceCm > 0 prevents false alarms when the sensor
  // times out or reads 0.00 cm when an object is out of range
  if (distanceCm > 0 && distanceCm < alertDistanceCm) {
    digitalWrite(buzzerPin, LOW);   // Buzzer ON (active-low)
    Serial.println("ALERT: Object too close!");
  } else {
    digitalWrite(buzzerPin, HIGH);  // Buzzer OFF
  }

  delay(200);
}
