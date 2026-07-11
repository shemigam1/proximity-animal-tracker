// TEST A4 — LEDs + current-limiting resistors
// Alternately blinks a RED and a GREEN status LED, plus the onboard LED.
//
// Wiring (each LED): ESP32 GPIO --> 220-330 ohm resistor --> LED anode (long leg)
//                    LED cathode (short leg / flat side) --> GND
//   RED   LED -> GPIO 25
//   GREEN LED -> GPIO 26
//   (GPIO 2 is the onboard LED on most ESP32 DevKits)
//
// PASS: both LEDs blink at safe brightness and don't get warm. These same two
// pins become the in-zone (green) / alert (red) indicators in the real firmware.

#include <Arduino.h>

const int RED_LED   = 25;
const int GREEN_LED = 26;
const int ONBOARD   = 2;

void setup() {
  Serial.begin(115200);
  pinMode(RED_LED, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);
  pinMode(ONBOARD, OUTPUT);
  Serial.println("LED test: red/green should alternate every 500 ms");
}

void loop() {
  // Green on, red off
  digitalWrite(GREEN_LED, HIGH);
  digitalWrite(RED_LED, LOW);
  digitalWrite(ONBOARD, HIGH);
  Serial.println("GREEN");
  delay(500);

  // Red on, green off
  digitalWrite(GREEN_LED, LOW);
  digitalWrite(RED_LED, HIGH);
  digitalWrite(ONBOARD, LOW);
  Serial.println("RED");
  delay(500);
}
