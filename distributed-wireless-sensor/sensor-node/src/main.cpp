/*
 * Distributed Wireless Sensor Surveillance - sensor node
 * Reconstructed example, not recovered original firmware.
 *
 * The pin map below is a REFERENCE ONLY. Confirm physical wiring.
 * NRF24L01 protocol: RF24 / Nordic 2.4 GHz transceiver (not ESP-NOW).
 */

#include <Arduino.h>
#include <SPI.h>
#include <RF24.h>
#include <DHT.h>

// REFERENCE pin map only - replace after checking the physical node.
constexpr uint8_t NRF_CE_PIN = 4;
constexpr uint8_t NRF_CSN_PIN = 5;
constexpr uint8_t DHT_PIN = 16;
constexpr uint8_t MQ2_ANALOG_PIN = 34;
constexpr uint8_t PIR_PIN = 27;

constexpr uint8_t DHT_TYPE = DHT22;
constexpr uint8_t NODE_ID = 1; // Assign a unique ID to each physical node.
constexpr uint8_t RF_CHANNEL = 108; // Proposed setting; keep identical on receiver.
const uint64_t RADIO_ADDRESS = 0xF0F0F0E1LL; // Must match central node.

RF24 radio(NRF_CE_PIN, NRF_CSN_PIN);
DHT dht(DHT_PIN, DHT_TYPE);

struct SensorPacket {
  uint8_t nodeId;
  uint32_t sequence;
  float temperatureC;
  float humidityPercent;
  uint16_t mq2RawAdc;
  uint8_t pirDetected;
  uint8_t dhtValid;
};

uint32_t sequenceNumber = 0;
uint32_t lastTransmitMs = 0;
constexpr uint32_t SAMPLE_INTERVAL_MS = 2000;

void setup() {
  Serial.begin(115200);
  analogReadResolution(12);
  pinMode(PIR_PIN, INPUT);
  dht.begin();

  SPI.begin(); // ESP32 default VSPI pins unless changed in board configuration.
  if (!radio.begin()) {
    Serial.println(F("NRF24L01 not detected. Check CE/CSN, SPI and 3.3V supply."));
    while (true) delay(1000);
  }

  radio.setChannel(RF_CHANNEL);
  radio.setDataRate(RF24_1MBPS);
  radio.setPALevel(RF24_PA_LOW); // Conservative bring-up setting; not a range claim.
  radio.setRetries(5, 15);
  radio.openWritingPipe(RADIO_ADDRESS);
  radio.stopListening();

  Serial.println(F("Sensor node ready; RF24 transmitter."));
}

void loop() {
  const uint32_t now = millis();
  if (now - lastTransmitMs < SAMPLE_INTERVAL_MS) return;
  lastTransmitMs = now;

  const float temperature = dht.readTemperature();
  const float humidity = dht.readHumidity();
  const bool dhtValid = !isnan(temperature) && !isnan(humidity);

  SensorPacket packet{};
  packet.nodeId = NODE_ID;
  packet.sequence = sequenceNumber++;
  packet.temperatureC = dhtValid ? temperature : 0.0f;
  packet.humidityPercent = dhtValid ? humidity : 0.0f;
  packet.mq2RawAdc = static_cast<uint16_t>(analogRead(MQ2_ANALOG_PIN));
  packet.pirDetected = digitalRead(PIR_PIN) == HIGH ? 1 : 0;
  packet.dhtValid = dhtValid ? 1 : 0;

  const bool sent = radio.write(&packet, sizeof(packet));

  Serial.print(F("seq="));
  Serial.print(packet.sequence);
  Serial.print(F(" radio_write="));
  Serial.print(sent ? F("ACK") : F("NO_ACK"));
  Serial.print(F(" mq2_raw="));
  Serial.print(packet.mq2RawAdc);
  Serial.print(F(" pir="));
  Serial.println(packet.pirDetected);
}
