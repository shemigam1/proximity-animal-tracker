// TEST A3 — Piezo buzzer
// Sweeps through common piezo frequencies so you can hear which is loudest
// (piezos have a resonant peak, usually 2-4 kHz). Uses the ESP32 LEDC (PWM)
// API because Arduino-ESP32 core 2.x has no tone() for the ESP32.
//
// Wiring:  buzzer (+) --> GPIO 27
//          buzzer (-) --> GND
//   For an ACTIVE buzzer (has a built-in oscillator) it will just beep on any
//   HIGH; for a PASSIVE piezo this sketch drives the tone. Either works here.
//
// PASS: audible beeps. Note the frequency that sounds loudest — we'll use it
// for the out-of-zone alert.

#include <Arduino.h>

const int BUZZER_PIN = 27;
const int LEDC_CH     = 0;     // LEDC channel
const int LEDC_RES    = 8;     // 8-bit resolution

const int freqs[] = {1000, 2000, 3000, 4000, 5000};
const int nFreqs  = sizeof(freqs) / sizeof(freqs[0]);

void setup() {
  Serial.begin(115200);
  ledcSetup(LEDC_CH, 2000, LEDC_RES);
  ledcAttachPin(BUZZER_PIN, LEDC_CH);
  Serial.println("Buzzer test: sweeping 1-5 kHz, note the loudest tone");
}

void loop() {
  for (int i = 0; i < nFreqs; i++) {
    Serial.printf("beep %d Hz\n", freqs[i]);
    ledcWriteTone(LEDC_CH, freqs[i]);   // start tone
    delay(400);
    ledcWriteTone(LEDC_CH, 0);          // silence
    delay(200);
  }
  delay(1000);
}
