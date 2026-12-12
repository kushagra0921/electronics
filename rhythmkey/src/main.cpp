/*
 * RHYTHMKEY - reconstructed acoustic rhythm event detector
 * Hardware confirmed by owner: ESP32 + MAX4466 microphone amplifier + OLED + buzzer.
 *
 * This is NOT recovered original firmware.
 * Documented pipeline: 4 kHz, 12-bit ADC, DC removal, full-wave rectification,
 * 16-sample moving average, adaptive threshold, peak detection, 220 ms refractory.
 *
 * Reference pin map only: confirm against the physical prototype.
 * Rhythm template and authentication acceptance policy are intentionally not invented.
 */

#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// REFERENCE ONLY - replace with the actual physical GPIO wiring.
constexpr uint8_t MIC_ADC_PIN = 34;
constexpr uint8_t OLED_SDA_PIN = 21;
constexpr uint8_t OLED_SCL_PIN = 22;
constexpr uint8_t BUZZER_PIN = 25;

constexpr uint8_t OLED_ADDRESS = 0x3C; // Confirm actual display address.
constexpr int SCREEN_WIDTH = 128;
constexpr int SCREEN_HEIGHT = 64;

constexpr uint32_t SAMPLE_RATE_HZ = 4000;
constexpr uint32_t SAMPLE_PERIOD_US = 1000000UL / SAMPLE_RATE_HZ;
constexpr uint8_t ADC_BITS = 12;
constexpr uint16_t ADC_MAX_VALUE = (1U << ADC_BITS) - 1U;
constexpr uint8_t WINDOW_SIZE = 16;
constexpr uint32_t REFRACTORY_MS = 220;

// Initial reconstruction tuning values; adjust using real microphone captures.
// They are not recovered original threshold settings.
constexpr float DC_TRACK_ALPHA = 0.002f;
constexpr float NOISE_TRACK_ALPHA = 0.01f;
constexpr float MIN_TRIGGER_LEVEL = 45.0f;
constexpr float NOISE_MULTIPLIER = 2.5f;
constexpr float PEAK_RELEASE_FRACTION = 0.75f;

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

float dcEstimate = ADC_MAX_VALUE / 2.0f;
float noiseFloor = 8.0f;
float window[WINDOW_SIZE] = {};
uint8_t windowIndex = 0;
float windowSum = 0.0f;

bool trackingPeak = false;
float candidatePeak = 0.0f;
uint32_t lastPeakMs = 0;
uint32_t lastSampleUs = 0;
uint32_t detectedPeaks = 0;

float processSample(uint16_t raw) {
  // Slowly follow microphone DC bias, then remove it.
  dcEstimate += DC_TRACK_ALPHA * (static_cast<float>(raw) - dcEstimate);
  const float centered = static_cast<float>(raw) - dcEstimate;

  // Full-wave rectification.
  const float rectified = fabsf(centered);

  // 16-sample moving average.
  windowSum -= window[windowIndex];
  window[windowIndex] = rectified;
  windowSum += rectified;
  windowIndex = (windowIndex + 1) % WINDOW_SIZE;
  const float envelope = windowSum / WINDOW_SIZE;

  // Track background/noise slowly when the signal is below the active threshold.
  const float currentThreshold = max(MIN_TRIGGER_LEVEL, noiseFloor * NOISE_MULTIPLIER);
  if (!trackingPeak && envelope < currentThreshold) {
    noiseFloor += NOISE_TRACK_ALPHA * (envelope - noiseFloor);
  }

  return envelope;
}

bool detectPeak(float envelope, uint32_t nowMs) {
  const float threshold = max(MIN_TRIGGER_LEVEL, noiseFloor * NOISE_MULTIPLIER);

  if (!trackingPeak && envelope >= threshold) {
    trackingPeak = true;
    candidatePeak = envelope;
    return false;
  }

  if (trackingPeak) {
    if (envelope > candidatePeak) candidatePeak = envelope;

    // Confirm a local peak after the envelope falls below the release level.
    if (envelope < candidatePeak * PEAK_RELEASE_FRACTION) {
      trackingPeak = false;
      if (candidatePeak >= threshold && nowMs - lastPeakMs >= REFRACTORY_MS) {
        lastPeakMs = nowMs;
        detectedPeaks++;
        return true;
      }
    }
  }
  return false;
}

void showStatus(float envelope, float threshold, bool peakEvent) {
  if (!display.width()) return;

  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.println(F("RHYTHMKEY / REBUILT"));
  display.drawLine(0, 11, 127, 11, SSD1306_WHITE);

  display.setCursor(0, 17);
  display.print(F("Envelope: "));
  display.println(envelope, 1);

  display.setCursor(0, 29);
  display.print(F("Threshold: "));
  display.println(threshold, 1);

  display.setCursor(0, 41);
  display.print(F("Peaks: "));
  display.println(detectedPeaks);

  display.setCursor(0, 54);
  display.println(peakEvent ? F("PEAK EVENT") : F("Listening..."));
  display.display();
}

void setup() {
  Serial.begin(115200);
  analogReadResolution(ADC_BITS);
  pinMode(MIC_ADC_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);

  Wire.begin(OLED_SDA_PIN, OLED_SCL_PIN);
  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDRESS)) {
    Serial.println(F("OLED init failed; check controller, address and wiring."));
  } else {
    display.clearDisplay();
    display.display();
  }

  Serial.println(F("RHYTHMKEY reconstructed peak detector."));
  Serial.println(F("No rhythm authentication is implemented or claimed."));
}

void loop() {
  const uint32_t nowUs = micros();
  if (nowUs - lastSampleUs < SAMPLE_PERIOD_US) return;
  lastSampleUs += SAMPLE_PERIOD_US;

  const uint16_t raw = static_cast<uint16_t>(analogRead(MIC_ADC_PIN));
  const float envelope = processSample(raw);
  const uint32_t nowMs = millis();
  const bool peakEvent = detectPeak(envelope, nowMs);
  const float threshold = max(MIN_TRIGGER_LEVEL, noiseFloor * NOISE_MULTIPLIER);

  if (peakEvent) {
    Serial.print(F("peak_event,raw="));
    Serial.print(raw);
    Serial.print(F(",envelope="));
    Serial.print(envelope, 2);
    Serial.print(F(",threshold="));
    Serial.println(threshold, 2);
    digitalWrite(BUZZER_PIN, HIGH);
    delay(20);
    digitalWrite(BUZZER_PIN, LOW);
  }

  static uint32_t lastDisplayMs = 0;
  if (nowMs - lastDisplayMs >= 100) {
    lastDisplayMs = nowMs;
    showStatus(envelope, threshold, peakEvent);
  }
}
