/*
  Ultrasonic Distance Alert System with Arduino Uno

  LIBRARY:
  - No external library needed

  CONNECTIONS:
  Ultrasonic Sensor -> Arduino Uno
  - VCC  -> 5V              (Power supply)
  - GND  -> GND             (Common ground)
  - Trig -> Digital Pin 9   (Triggers the ultrasonic burst)
  - Echo -> Digital Pin 10  (Reads the reflected pulse duration)

  Buzzer (3-pin active-low module) -> Arduino Uno
  - VCC / (+)     -> 5V     (Power supply)
  - GND / (-)     -> GND    (Common ground)
  - I/O / Signal  -> Digital Pin 8
                     Active-low control: LOW = ON, HIGH = OFF

  NOTE:
  - Open Serial Monitor (Ctrl + Shift + M) and set baud rate to 9600
  - Buzzer turns ON when an object is closer than 15 cm
*/

// Pin definitions
const int trigPin = 9;
const int echoPin = 10;
const int buzzerPin = 8;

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

  // Ensure the active-low buzzer starts in the OFF state
  digitalWrite(buzzerPin, HIGH);
}

void loop() {
  // 1. Clear the trigPin
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  // 2. Trigger the sensor by setting trigPin HIGH for 10 microseconds
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  // 3. Read the echoPin (returns sound wave travel time in microseconds)
  duration = pulseIn(echoPin, HIGH);

  // 4. Calculate distance in cm
  // (Speed of sound = 0.0343 cm/us, divided by 2 for round trip)
  distanceCm = (duration * 0.0343) / 2.0;

  // 5. Display the distance on the Serial Monitor (Terminal)
  Serial.print("Distance: ");
  Serial.print(distanceCm);
  Serial.println(" cm");

  // 6. Control the active-low buzzer based on the 15 cm threshold
  // distanceCm > 0 prevents false alarms if the sensor times out
  // or reads 0.00 cm when an object is out of range
  if (distanceCm > 0 && distanceCm < 15.0) {
    digitalWrite(buzzerPin, LOW);   // Turn ON active-low buzzer
  } else {
    digitalWrite(buzzerPin, HIGH);  // Turn OFF active-low buzzer
  }

  // Short delay for stable readings
  delay(200);
}
