/*
  MAX7219 Display - Hello World
  Scrolls "Hello World" from left to right
  Arduino Uno

  LIBRARIES TO INSTALL (Arduino IDE > Library Manager):
  - MD_Parola
  - MD_MAX72XX
  - Install them WITH ALL DEPENDENCIES

  CONNECTIONS (MAX7219 Module -> Arduino Uno):
  - VCC -> 5V
  - GND -> GND
  - DIN -> Digital Pin 11
  - CS  -> Digital Pin 10   (also labelled LOAD on some modules)
  - CLK -> Digital Pin 13

  NOTE:
  - MAX_DEVICES = 4 is for a 4-in-1 module.
    Change it to 1 if using a single 8x8 block.
  - If the text renders backward or upside down, change
    FC16_HW to PAROLA_HW, GENERIC_HW, or ICSTATION_HW.
*/

#include <MD_Parola.h>
#include <MD_MAX72xx.h>
#include <SPI.h>

// Define the hardware type. FC16_HW is the most common for 4-in-1 modules.
// If your text renders backward or upside down, change this to
// PAROLA_HW, GENERIC_HW, or ICSTATION_HW.
#define HARDWARE_TYPE MD_MAX72XX::FC16_HW

// Number of 8x8 matrices chained together
// (Change to 1 if using a single 8x8 block)
#define MAX_DEVICES 4

// Define the Chip Select pin
#define CS_PIN 10

// Setup hardware SPI connection
MD_Parola myDisplay = MD_Parola(HARDWARE_TYPE, CS_PIN, MAX_DEVICES);

void setup() {
  // Initialize the display
  myDisplay.begin();

  // Set brightness from 0 (min) to 15 (max)
  myDisplay.setIntensity(5);

  // Clear the display
  myDisplay.displayClear();

  /*
   * displayText syntax: (text, alignment, speed, pause, effectIn, effectOut)
   * PA_SCROLL_RIGHT moves the text from the left side of the screen to the right.
   * Speed is in milliseconds (lower number = faster scroll).
   */
  myDisplay.displayText("Hello World", PA_CENTER, 75, 0,
                        PA_SCROLL_RIGHT, PA_SCROLL_RIGHT);
}

void loop() {
  // displayAnimate() returns true when the current animation has finished
  if (myDisplay.displayAnimate()) {
    // Reset the animation to loop it continuously
    myDisplay.displayReset();
  }
}
