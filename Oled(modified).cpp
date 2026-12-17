#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

#define OLED_RESET -1
#define SCREEN_ADDRESS 0x3C

Adafruit_SSD1306 display(
  SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET
);

void setup() {
  Serial.begin(9600);

  if (!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS)) {
    Serial.println(F("SSD1306 allocation failed"));
    for (;;);
  }

  display.clearDisplay();

  // Display your name
  display.setTextSize(2);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(32, 5);
  display.println(F("Vyom"));

  // Display your roll number
  display.setTextSize(1);

  display.setCursor(1, 25);
  display.println(F("Sub : DE"));

  display.setCursor(1, 35);
  display.println(F("RN  : 73"));

display.setCursor(1, 45);
  display.println(F("Date: 27|11|26 "));
  // Display your school
  display.setCursor(1, 55);
  display.println(F("Div : SOAI"));

  // Show all text on the OLED
  display.display();
}

void loop() {
  // Normal display: white text, black background
  display.invertDisplay(false);
  delay(500);

  // Inverted display: black text, white background
  display.invertDisplay(true);
  delay(500);
}

