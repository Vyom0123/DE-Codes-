/*
  DHT11 Sensor - Read and Display on Serial Console
  Arduino Uno

  LIBRARY TO INSTALL (Arduino IDE > Library Manager):
  - DHT sensor library by Adafruit
  - Install it WITH ALL DEPENDENCIES

  CONNECTIONS (DHT11 -> Arduino Uno):
  - VCC  -> 5V
  - GND  -> GND
  - DATA -> Digital Pin 2

  IMPORTANT:
  - If you are using a bare 4-pin DHT11 sensor, connect a
    10k ohm pull-up resistor between DATA and VCC (5V).
    The 3rd pin (NC) is left unconnected.
  - If you are using a 3-pin DHT11 module, the pull-up
    resistor is usually already present on the module.

  NOTE:
  - Set Serial Monitor baud rate to 9600
*/

#include <DHT.h>

// Define the digital pin connected to the DHT sensor
#define DHTPIN 2

// Define the type of DHT sensor
#define DHTTYPE DHT11

// Initialize the DHT sensor
DHT dht(DHTPIN, DHTTYPE);

void setup() {
  // Start the serial monitor at 9600 baud rate
  Serial.begin(9600);
  Serial.println("DHT11 Sensor Test");

  // Start the DHT sensor
  dht.begin();
}

void loop() {
  // Wait a few seconds between measurements.
  // The DHT11 is a slow sensor and requires about 2 seconds between readings.
  delay(2000);

  // Read humidity as a percentage
  float humidity = dht.readHumidity();

  // Read temperature in Celsius
  float tempC = dht.readTemperature();

  // Read temperature in Fahrenheit (pass true to the function)
  float tempF = dht.readTemperature(true);

  // Check if any reads failed and exit early (to try again)
  if (isnan(humidity) || isnan(tempC) || isnan(tempF)) {
    Serial.println("Failed to read from DHT sensor!");
    return;
  }

  // Print the results to the Serial Monitor
  Serial.print("Humidity: ");
  Serial.print(humidity);
  Serial.print("%  |  ");

  Serial.print("Temperature: ");
  Serial.print(tempC);
  Serial.print(" °C (");
  Serial.print(tempF);
  Serial.println(" °F)");
}
