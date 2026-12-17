/*
  MPU6050 Accelerometer + Gyroscope with Arduino Uno

  LIBRARIES TO INSTALL (Arduino IDE > Library Manager):
  - Adafruit MPU6050
  - Install it WITH ALL DEPENDENCIES (Adafruit Unified Sensor, Adafruit BusIO)

  CONNECTIONS (MPU6050 -> Arduino Uno):
  - VCC -> 5V   (most breakout modules have an on-board regulator;
                 use 3.3V if your module does not have one)
  - GND -> GND
  - SCL -> A5   (or the SCL pin on Uno)
  - SDA -> A4   (or the SDA pin on Uno)
  - XDA, XCL, ADO, INT -> Leave unconnected

  NOTE: Set Serial Monitor baud rate to 115200
*/

#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>
#include <Wire.h>

Adafruit_MPU6050 mpu;

void setup() {
  Serial.begin(115200);
  while (!Serial) {
    delay(10);
  }

  Serial.println("MPU6050 test!");

  if (!mpu.begin()) {
    Serial.println("Failed to find MPU6050 chip");
    while (1) {
      delay(10);
    }
  }
  Serial.println("MPU6050 Found!");

  mpu.setAccelerometerRange(MPU6050_RANGE_8_G);
  mpu.setGyroRange(MPU6050_RANGE_500_DEG);
  mpu.setFilterBandwidth(MPU6050_BAND_21_HZ);

  Serial.println("");
  delay(100);
}

void loop() {
  sensors_event_t a, g, temp;
  mpu.getEvent(&a, &g, &temp);

  Serial.print("Acceleration X: ");
  Serial.print(a.acceleration.x);
  Serial.print(", Y: ");
  Serial.print(a.acceleration.y);
  Serial.print(", Z: ");
  Serial.print(a.acceleration.z);
  Serial.println(" m/s^2");

  Serial.print("Rotation X: ");
  Serial.print(g.gyro.x);
  Serial.print(", Y: ");
  Serial.print(g.gyro.y);
  Serial.print(", Z: ");
  Serial.print(g.gyro.z);
  Serial.println(" rad/s");

  Serial.print("Temperature: ");
  Serial.print(temp.temperature);
  Serial.println(" degC");

  Serial.println("");
  delay(500);
}
