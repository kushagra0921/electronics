/*
 * ESP32 Smart Security and Intrusion Detection
 * Reconstructed firmware based on owner-supplied hardware and GPIO details.
 * Not recovered original source code.
 *
 * Confirm before deployment:
 * - ALERT_DISTANCE_CM / THREAT_DISTANCE_CM are commissioning defaults only.
 * - OLED address and active-buzzer polarity may need changing.
 * - Emergency button is implemented as a debounced software restart trigger,
 *   based on the earlier project requirement that the button reset the system.
 */

#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

constexpr uint8_t TRIG_PIN = 27;
constexpr uint8_t ECHO_PIN = 34;
constexpr uint8_t OLED_SDA_PIN = 25;
constexpr uint8_t OLED_SCL_PIN = 26;
constexpr uint8_t BUZZER_PIN = 33;
constexpr uint8_t EMERGENCY_PIN = 32;

constexpr uint8_t OLED_ADDRESS = 0x3C;
constexpr int SCREEN_WIDTH = 128;
constexpr int SCREEN_HEIGHT = 64;

// Provisional commissioning values only; not verified original settings.
constexpr float ALERT_DISTANCE_CM = 100.0f;
constexpr float THREAT_DISTANCE_CM = 50.0f;
constexpr bool BUZZER_ACTIVE_HIGH = true;
constexpr uint32_t ECHO_TIMEOUT_US = 30000;

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);
bool displayReady = false;

enum class Zone { SAFE, ALERT, THREAT, NO_ECHO };

bool buzzerOn = false;
uint32_t lastBuzzerToggleMs = 0;

void setBuzzer(bool on) {
  buzzerOn = on;
  const bool outputLevel = BUZZER_ACTIVE_HIGH ? on : !on;
  digitalWrite(BUZZER_PIN, outputLevel ? HIGH : LOW);
}

float readDistanceCm() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(3);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  const uint32_t duration = pulseIn(ECHO_PIN, HIGH, ECHO_TIMEOUT_US);
  if (duration == 0) return -1.0f;
  return (duration * 0.0343f) / 2.0f;
}

Zone classifyDistance(float cm) {
  if (cm < 0.0f) return Zone::NO_ECHO;
  if (cm <= THREAT_DISTANCE_CM) return Zone::THREAT;
  if (cm <= ALERT_DISTANCE_CM) return Zone::ALERT;
  return Zone::SAFE;
}

const char* zoneName(Zone zone) {
  switch (zone) {
    case Zone::SAFE: return "SAFE";
    case Zone::ALERT: return "ALERT";
    case Zone::THREAT: return "THREAT";
    case Zone::NO_ECHO: return "NO ECHO";
  }
  return "UNKNOWN";
}

void checkEmergencyReset() {
  if (digitalRead(EMERGENCY_PIN) == LOW) {
    delay(30); // simple debounce
    if (digitalRead(EMERGENCY_PIN) == LOW) {
      setBuzzer(false);
      Serial.println(F("Emergency button pressed; restarting system."));
      while (digitalRead(EMERGENCY_PIN) == LOW) delay(5);
      ESP.restart();
    }
  }
}

void updateBuzzer(Zone zone) {
  if (zone == Zone::SAFE || zone == Zone::NO_ECHO) {
    setBuzzer(false);
    return;
  }
  const uint32_t now = millis();
  const uint32_t interval = (zone == Zone::THREAT) ? 120 : 450;
  if (now - lastBuzzerToggleMs >= interval) {
    lastBuzzerToggleMs = now;
    setBuzzer(!buzzerOn);
  }
}

void drawStatus(Zone zone, float cm) {
  if (!displayReady) return;
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.println(F("ESP32 SMART SECURITY"));
  display.drawLine(0, 12, 127, 12, SSD1306_WHITE);
  display.setTextSize(2);
  display.setCursor(0, 20);
  display.println(zoneName(zone));
  display.setTextSize(1);
  display.setCursor(0, 48);
  if (cm >= 0.0f) {
    display.print(F("Distance: "));
    display.print(cm, 1);
    display.println(F(" cm"));
  } else {
    display.println(F("Distance: unavailable"));
  }
  display.display();
}

void setup() {
  Serial.begin(115200);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(EMERGENCY_PIN, INPUT_PULLUP);
  setBuzzer(false);

  Wire.begin(OLED_SDA_PIN, OLED_SCL_PIN);
  displayReady = display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDRESS);
  if (!displayReady) {
    Serial.println(F("SSD1306 init failed; check address and wiring."));
  } else {
    display.clearDisplay();
    display.display();
  }

  Serial.println(F("Smart Security reconstructed firmware started."));
  Serial.println(F("Distance thresholds are provisional commissioning values."));
}

void loop() {
  checkEmergencyReset();

  const float distance = readDistanceCm();
  const Zone zone = classifyDistance(distance);
  updateBuzzer(zone);
  drawStatus(zone, distance);

  Serial.print(F("Zone: "));
  Serial.print(zoneName(zone));
  Serial.print(F(" | distance_cm: "));
  Serial.println(distance);
  delay(80);
}
