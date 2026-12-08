#include <Arduino.h>
#include "pitches.h"

// https://www.espboards.dev/blog/buzzer-with-esp32-s3/
// Uses Passive 5v Buzzer (CYT1008) connected to BUZZER_PIN
const int BUZZER_PIN = 25; // the buzzer pin
const int TOUCH_PINS[] = { 4, 15, 13, 12, 14, 27, 33, 32 };

// PWM Settings (for ESP32 Core 3.x)
// Matching pwm frequency to resonant frequency increases loudness
const int PWM_FREQ = 2048;    // CYT1008 resonant frequency is 2kHz - 4kHz
const int PWM_RESOLUTION = 8; // 8-bit resolution (0-255)

// Define the musical notes
const int TONE[] = { NOTE_C4, NOTE_D4, NOTE_E4, NOTE_F4, 
  NOTE_G4, NOTE_A4, NOTE_B4, NOTE_C5 }; 

// Untouched pins should read ~60-80, touched pins should read ~10-25.
int threshold = 30;

void setup() {
  delay(1000);
  Serial.begin(115200);

  // Configure LEDC for buzzer (auto-assigns channel)
  ledcAttach(BUZZER_PIN, PWM_FREQ, PWM_RESOLUTION);
}

void loop() {
  // Loop through each touch pin
  for (int i = 0; i < 8; i++) {

    // Read and print the touch value
    int touchValue = touchRead(TOUCH_PINS[i]);
    Serial.print(i);
    Serial.print(": ");
    Serial.println(touchValue);

    // Check if the current touch pin is being touched
    if (touchValue < threshold) {
      ledcWriteTone(BUZZER_PIN, TONE[i]);
      while (touchRead(TOUCH_PINS[i]) < threshold) {
        // Wait until the touch is released
        delay(10);
      }
      ledcWriteTone(BUZZER_PIN, 0); // Stop the tone after release
    }
  }
}
