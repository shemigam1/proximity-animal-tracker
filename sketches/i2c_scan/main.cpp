// TEST A5 (step 1) — I2C bus scanner
// Finds the address of your I2C 16x2 LCD backpack (or any I2C device).
// Run this FIRST, note the address it prints, then use it in the lcd_i2c sketch.
//
// Wiring (I2C LCD backpack -> ESP32):
//   VCC -> 5V (VIN)      GND -> GND
//   SDA -> GPIO 21       SCL -> GPIO 22
//
// PASS: prints something like "Found device at 0x27" (0x27 and 0x3F are typical).

#include <Arduino.h>
#include <Wire.h>

void setup() {
  Serial.begin(115200);
  Wire.begin(21, 22);   // SDA, SCL
  Serial.println("I2C scanner: looking for devices...");
}

void loop() {
  int count = 0;
  for (uint8_t addr = 1; addr < 127; addr++) {
    Wire.beginTransmission(addr);
    if (Wire.endTransmission() == 0) {
      Serial.printf("Found device at 0x%02X\n", addr);
      count++;
    }
  }
  if (count == 0) Serial.println("No I2C devices found — check wiring/power");
  Serial.println("---");
  delay(2000);
}
