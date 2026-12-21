// HomeAloneBots: water leak sensor
// Your house texts you before a leak becomes a flood.
//
// Board:   ESP32 Dev Module (ESP32 DevKit, CP2102)
// Sensor:  Grove water sensor, SIG -> GPIO32 (D32), VCC -> 3V3, GND -> GND
// LEDs:    green GPIO25, yellow GPIO26, red GPIO27, each through 1k to GND
// Alerts:  ntfy.sh push notifications, healthchecks.io offline ping
//
// Copy secrets.example.h to secrets.h and fill in your own values.
// secrets.h is in .gitignore and must never be committed.

#include <WiFi.h>
#include <HTTPClient.h>
#include "driver/gpio.h"
#include "secrets.h"   // WIFI_SSID, WIFI_PASS, NTFY_URL, HC_URL

// ---------- Pins ----------
const int SENSOR_PIN = 32;
const int LED_GREEN  = 25;
const int LED_YELLOW = 26;
const int LED_RED    = 27;

// ---------- Tuning (see docs/calibration.md) ----------
const int WET_BELOW          = 2000;    // dry reads ~4095, wet ~200-430
const int SAMPLES            = 20;      // readings averaged per check
const int LOOSE_SPREAD       = 800;     // wet spread <150, loose ~1400
const int LOOSE_TAP          = 3800;    // wet tap ~1100, loose tap ~4095
const unsigned long WET_CONFIRM_MS   = 3000;            // wet for 3 s before alerting
const unsigned long REALERT_MS       = 5UL * 60 * 1000;  // repeat wet alert every 5 min
const unsigned long LOOSE_CONFIRM_MS = 10000;           // loose for 10 s before alerting
const unsigned long HC_PERIOD_MS     = 60000;           // healthchecks ping every 60 s
const unsigned long BLINK_MS         = 250;
const unsigned long LOOP_MS          = 200;

// ---------- State ----------
bool wet = false;            // confirmed wet and alert sent
bool faultSent = false;      // wiring alert sent
unsigned long lowSince = 0;
unsigned long looseSince = 0;
unsigned long lastWetAlert = 0;
unsigned long lastPing = 0;
unsigned long lastBlink = 0;
bool blink = false;

// ---------- Network ----------
void connectWiFi() {
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  Serial.print("WiFi");
  unsigned long start = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - start < 20000) {
    delay(500);
    Serial.print(".");
  }
  Serial.println(WiFi.status() == WL_CONNECTED ? " connected" : " not connected yet");
}

void notify(const char* title, const String& msg, const char* priority, const char* tags) {
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("notify skipped, no WiFi: " + msg);
    return;
  }
  HTTPClient http;
  http.begin(NTFY_URL);
  http.addHeader("Title", title);
  http.addHeader("Priority", priority);
  http.addHeader("Tags", tags);
  int code = http.POST(msg);
  Serial.printf("ntfy %d: %s\n", code, msg.c_str());
  http.end();
}

void pingHealthcheck() {
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("WiFi down, reconnecting");
    WiFi.reconnect();
    return;
  }
  HTTPClient http;
  http.begin(HC_URL);
  int code = http.GET();
  Serial.printf("healthcheck %d\n", code);
  http.end();
}

// ---------- Sensor ----------
// Average of SAMPLES readings, plus the spread (max - min).
int readAvg(int& spread) {
  long sum = 0;
  int lo = 4095, hi = 0;
  for (int i = 0; i < SAMPLES; i++) {
    int v = analogRead(SENSOR_PIN);
    sum += v;
    if (v < lo) lo = v;
    if (v > hi) hi = v;
    delay(2);
  }
  spread = hi - lo;
  return sum / SAMPLES;
}

// Briefly enable the internal pull-up. Real water holds the pin low (~1100).
// A floating, disconnected wire gets pulled up near 4095.
int tapTest() {
  gpio_pullup_en(GPIO_NUM_32);
  delay(5);
  long sum = 0;
  for (int i = 0; i < 5; i++) {
    sum += analogRead(SENSOR_PIN);
    delay(1);
  }
  gpio_pullup_dis(GPIO_NUM_32);
  delay(5);
  return sum / 5;
}

// ---------- LEDs ----------
void updateLeds(bool loose) {
  unsigned long now = millis();
  if (now - lastBlink >= BLINK_MS) {
    blink = !blink;
    lastBlink = now;
  }
  digitalWrite(LED_RED,    (wet && blink) ? HIGH : LOW);
  digitalWrite(LED_YELLOW, (!wet && (loose || faultSent)) ? HIGH : LOW);
  digitalWrite(LED_GREEN,  (!wet && !loose && !faultSent) ? HIGH : LOW);
}

// ---------- Main ----------
void setup() {
  Serial.begin(115200);
  pinMode(LED_GREEN, OUTPUT);
  pinMode(LED_YELLOW, OUTPUT);
  pinMode(LED_RED, OUTPUT);
  analogReadResolution(12);
  analogSetPinAttenuation(SENSOR_PIN, ADC_11db);

  connectWiFi();
  notify("HomeAloneBots", "Sensor online", "default", "white_check_mark");
  pingHealthcheck();
  lastPing = millis();
}

void loop() {
  unsigned long now = millis();

  int spread = 0;
  int avg = readAvg(spread);
  bool low = avg < WET_BELOW;
  int tap = low ? tapTest() : 0;
  bool loose = low && (spread > LOOSE_SPREAD || tap > LOOSE_TAP);
  bool wetNow = low && !loose;

  Serial.printf("avg=%d spread=%d tap=%d %s\n", avg, spread, tap,
                loose ? "LOOSE" : (wetNow ? "WET" : "dry"));

  // Water: confirm for 3 s, alert, re-alert every 5 min, then all clear.
  if (wetNow) {
    if (lowSince == 0) lowSince = now;
    if (!wet && now - lowSince >= WET_CONFIRM_MS) {
      wet = true;
      lastWetAlert = now;
      notify("Leak alert", "WATER DETECTED at sump pump!", "urgent", "rotating_light,droplet");
    } else if (wet && now - lastWetAlert >= REALERT_MS) {
      lastWetAlert = now;
      notify("Leak alert", "WATER DETECTED at sump pump! (still wet)", "urgent", "rotating_light,droplet");
    }
  } else {
    lowSince = 0;
    if (wet && !loose) {
      wet = false;
      notify("HomeAloneBots", "All clear: sensor is dry", "default", "white_check_mark");
    }
  }

  // Wiring: loose for 10 s, alert once, then "Wiring OK again".
  if (loose) {
    if (looseSince == 0) looseSince = now;
    if (!faultSent && now - looseSince >= LOOSE_CONFIRM_MS) {
      faultSent = true;
      notify("Check sensor wiring", "Check sensor wiring: signal wire may be loose", "high", "warning");
    }
  } else {
    looseSince = 0;
    if (faultSent) {
      faultSent = false;
      notify("HomeAloneBots", "Wiring OK again", "default", "white_check_mark");
    }
  }

  // Offline detection: healthchecks.io alerts you if these pings stop.
  if (now - lastPing >= HC_PERIOD_MS) {
    lastPing = now;
    pingHealthcheck();
  }

  updateLeds(loose);
  delay(LOOP_MS);
}
