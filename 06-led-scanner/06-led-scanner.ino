/*
  Project: ESP32 Knight Rider LED Scanner
  YouTube Channel: Silent Circuits

  Description:
  8 red LEDs create the classic KITT scanner effect.
  The light moves left and right with a smooth fading trail.
*/

#include <math.h>

// GPIO pins connected to the 8 LEDs
const int LED_PINS[8] = {32, 33, 25, 26, 27, 14, 12, 13};

// Scanner settings
const int LED_COUNT = 8;
const int SPEED = 100;       // Time to move between LEDs (ms)
const int FRAME_DELAY = 15;  // Animation refresh rate (ms)

// Store the current brightness of each LED
float brightness[8] = {0};

void setup() {

  // Configure PWM for all 8 LEDs
  for (int i = 0; i < LED_COUNT; i++) {
    ledcAttach(LED_PINS[i], 5000, 8);
    ledcWrite(LED_PINS[i], 0);
  }
}

void loop() {

  // Calculate scanner position
  float position = (millis() % (14UL * SPEED)) / (float)SPEED;

  // Reverse direction at the end
  if (position > 7) {
    position = 14 - position;
  }

  // Update brightness of all LEDs
  for (int i = 0; i < LED_COUNT; i++) {

    // Calculate distance from the moving light
    float distance = position - i;

    // Calculate target brightness
    float target = 255 * expf(-2.0f * distance * distance);

    // Fast fade in, slow fade out
    if (target > brightness[i]) {
      brightness[i] += (target - brightness[i]) * 0.45f;
    } else {
      brightness[i] += (target - brightness[i]) * 0.07f;
    }

    // Update LED brightness using PWM
    ledcWrite(LED_PINS[i], (int)brightness[i]);
  }

  delay(FRAME_DELAY);
}