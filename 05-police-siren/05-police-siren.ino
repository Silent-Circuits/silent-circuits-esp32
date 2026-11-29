const int RED_LED = 23;    // Red LED connected to GPIO 23
const int BLUE_LED = 22;   // Blue LED connected to GPIO 22
const int BUZZER = 21;     // Passive buzzer connected to GPIO 21

void setup() {
  pinMode(RED_LED, OUTPUT);  // Set red LED as output
  pinMode(BLUE_LED, OUTPUT); // Set blue LED as output

  // Configure PWM for the passive buzzer
  ledcAttach(BUZZER, 1000, 8);
}

void loop() {

  // Increase siren frequency
  for (int freq = 600; freq <= 1400; freq += 10) {
    ledcWriteTone(BUZZER, freq); // Generate sound
    flashLEDs();                // Flash red and blue LEDs
    delay(10);
  }

  // Decrease siren frequency
  for (int freq = 1400; freq >= 600; freq -= 10) {
    ledcWriteTone(BUZZER, freq); // Generate sound
    flashLEDs();                // Flash red and blue LEDs
    delay(10);
  }
}

// Flash red and blue LEDs alternately
void flashLEDs() {
  if ((millis() / 150) % 2 == 0) {
    digitalWrite(RED_LED, HIGH); // Red LED ON
    digitalWrite(BLUE_LED, LOW); // Blue LED OFF
  } else {
    digitalWrite(RED_LED, LOW);  // Red LED OFF
    digitalWrite(BLUE_LED, HIGH);// Blue LED ON
  }
}
