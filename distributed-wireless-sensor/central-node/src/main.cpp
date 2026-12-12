/*
 * Distributed Wireless Sensor Surveillance - central monitor
 * Reconstructed example, not recovered original firmware.
 *
 * REFERENCE pin map only. Confirm actual central-node wiring.
 * Uses NRF24L01 + RF24 library, not ESP-NOW.
 */

#include <Arduino.h>
#include <SPI.h>
#include <RF24.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

constexpr uint8_t NRF_CE_PIN = 4;   // REFERENCE ONLY
constexpr uint8_t NRF_CSN_PIN = 5;  // REFERENCE ONLY
constexpr uint8_t LCD_SDA_PIN = 21; // REFERENCE ONLY
constexpr uint8_t LCD_SCL_PIN = 22; // REFERENCE ONLY
constexpr uint8_t BUZZER_PIN = 25;  // REFERENCE ONLY
constexpr uint8_t RF_CHANNEL = 108;
const uint64_t RADIO_ADDRESS = 0xF0F0F0E1LL;
constexpr uint8_t LCD_ADDRESS = 0x27; // Confirm with I2C scanner.

RF24 radio(NRF_CE_PIN, NRF_CSN_PIN);
LiquidCrystal_I2C lcd(LCD_ADDRESS, 16, 2);

struct SensorPacket {
  uint8_t nodeId;
  uint32_t sequence;
  float temperatureC;
  float humidityPercent;
  uint16_t mq2RawAdc;
  uint8_t pirDetected;
  uint8_t dhtValid;
};

uint32_t lastPacketMs = 0;

void setup() {
  Serial.begin(115200);
  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);

  Wire.begin(LCD_SDA_PIN, LCD_SCL_PIN);
  lcd.init();
  lcd.backlight();
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Wireless monitor");

  SPI.begin();
  if (!radio.begin()) {
    Serial.println(F("NRF24L01 not detected. Check CE/CSN, SPI and 3.3V supply."));
    lcd.setCursor(0, 1);
    lcd.print("Radio not found");
    while (true) delay(1000);
  }

  radio.setChannel(RF_CHANNEL);
  radio.setDataRate(RF24_1MBPS);
  radio.setPALevel(RF24_PA_LOW);
  radio.openReadingPipe(1, RADIO_ADDRESS);
  radio.startListening();

  Serial.println(F("Central monitor ready; RF24 receiver."));
}

void loop() {
  if (radio.available()) {
    SensorPacket packet{};
    radio.read(&packet, sizeof(packet));
    lastPacketMs = millis();

    Serial.print(F("node="));
    Serial.print(packet.nodeId);
    Serial.print(F(" seq="));
    Serial.print(packet.sequence);
    Serial.print(F(" tempC="));
    if (packet.dhtValid) Serial.print(packet.temperatureC, 1);
    else Serial.print(F("NA"));
    Serial.print(F(" humidity="));
    if (packet.dhtValid) Serial.print(packet.humidityPercent, 1);
    else Serial.print(F("NA"));
    Serial.print(F(" mq2_raw="));
    Serial.print(packet.mq2RawAdc);
    Serial.print(F(" pir="));
    Serial.println(packet.pirDetected);

    // Reconstructed demonstration behavior: short audible indication for PIR.
    // No MQ-2 alarm threshold is configured because no calibrated threshold
    // or original alarm policy was supplied.
    if (packet.pirDetected) {
      digitalWrite(BUZZER_PIN, HIGH);
      delay(100);
      digitalWrite(BUZZER_PIN, LOW);
    }

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("N");
    lcd.print(packet.nodeId);
    lcd.print(" T:");
    if (packet.dhtValid) lcd.print(packet.temperatureC, 1);
    else lcd.print("--");
    lcd.print("C");

    lcd.setCursor(0, 1);
    lcd.print("MQ:");
    lcd.print(packet.mq2RawAdc);
    lcd.print(" PIR:");
    lcd.print(packet.pirDetected ? "YES" : "NO ");
  }

  // This indicates only that no packet has arrived recently; it is not
  // a calibrated link-quality or packet-loss measurement.
  if (lastPacketMs != 0 && millis() - lastPacketMs > 10000) {
    lcd.setCursor(0, 0);
    lcd.print("Waiting packets ");
  }
}
