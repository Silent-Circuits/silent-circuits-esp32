
/*
  Silent Circuits
  Retro Wi-Fi Clock V1.1

  Board: ESP32-C3 SuperMini
  Display: TM1637 (white)

  CLK -> GPIO4
  DIO -> GPIO5
  GND -> GND
  VCC -> 3V3
*/

#include <Arduino.h>
#include <WiFi.h>
#include <TM1637Display.h>
#include <time.h>

// =====================================
// WIFI SETTINGS
// =====================================

const char* WIFI_SSID = "YOUR_WIFI_HERE";
const char* WIFI_PASSWORD = "WIFI_PASSWORD_HERE";

// =====================================
// TIME ZONE
// =====================================

// UK: automatic GMT / BST
const char* TIME_ZONE =
  "GMT0BST,M3.5.0/1,M10.5.0/2";

// Examples:
// UTC: "UTC0"
// Latvia: "EET-2EEST,M3.5.0/3,M10.5.0/4"

// =====================================
// DISPLAY SETTINGS
// =====================================

#define CLK_PIN 4
#define DIO_PIN 5

TM1637Display display(CLK_PIN, DIO_PIN);

// Brightness: 0 to 7
const uint8_t BRIGHTNESS = 4;

// =====================================
// NTP SERVERS
// =====================================

const char* NTP1 = "pool.ntp.org";
const char* NTP2 = "time.google.com";
const char* NTP3 = "time.cloudflare.com";

// =====================================
// TIMERS
// =====================================

unsigned long lastWiFiAttempt = 0;
unsigned long lastDisplayUpdate = 0;

// =====================================
// DISPLAY WAITING
// =====================================

void showWaiting() {
  const uint8_t dashes[] = {
    SEG_G, SEG_G, SEG_G, SEG_G
  };

  display.setSegments(dashes);
}

// =====================================
// CONNECT WIFI
// =====================================

void connectWiFi() {
  Serial.println("Connecting to Wi-Fi...");

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  lastWiFiAttempt = millis();
}

// =====================================
// CLOCK DISPLAY
// =====================================

void updateClock() {

  time_t now = time(nullptr);

  // No valid time yet
  if (now < 1700000000) {
    showWaiting();
    return;
  }

  struct tm timeinfo;

  if (localtime_r(&now, &timeinfo) == nullptr) {
    showWaiting();
    return;
  }

  int hours = timeinfo.tm_hour;
  int minutes = timeinfo.tm_min;
  int seconds = timeinfo.tm_sec;

  int clockValue = hours * 100 + minutes;

  // Blink separator every second
  uint8_t dots = (seconds % 2 == 0)
                   ? 0x40
                   : 0x00;

  display.showNumberDecEx(
    clockValue,
    dots,
    true,
    4,
    0
  );
}

// =====================================
// SETUP
// =====================================

void setup() {

  Serial.begin(115200);

  display.setBrightness(BRIGHTNESS, true);
  showWaiting();

  // Configure time zone and NTP
  configTzTime(
    TIME_ZONE,
    NTP1,
    NTP2,
    NTP3
  );

  // Connect to internet
  connectWiFi();

  Serial.println("Retro Wi-Fi Clock started");
}

// =====================================
// MAIN LOOP
// =====================================

void loop() {

  // Retry Wi-Fi connection every 15 sec
  if (WiFi.status() != WL_CONNECTED) {

    if (millis() - lastWiFiAttempt >= 15000) {
      Serial.println("Retrying Wi-Fi...");
      WiFi.disconnect();
      WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

      lastWiFiAttempt = millis();
    }
  }

  // Update display
  if (millis() - lastDisplayUpdate >= 200) {
    lastDisplayUpdate = millis();
    updateClock();
  }

  delay(10);
}
