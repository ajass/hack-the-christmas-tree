/*
 * CC1101 RF Scanner — Direct RSSI + GDO0 Monitor
 *
 * Reads the CC1101 RSSI status register directly via SPI
 * and monitors the GDO0 pin for raw signal activity.
 * Scans 433.92, 315, 868.3, 915 MHz to find the remote's frequency.
 *
 * Does NOT transmit.
 */

#include <RadioLib.h>
#include <SPI.h>

#define CS_PIN   10
#define GDO0_PIN  4
#define SCK_PIN   12
#define MISO_PIN  13
#define MOSI_PIN  11

SPIClass spi(FSPI);
CC1101 radio = new Module(CS_PIN, GDO0_PIN, MISO_PIN, SCK_PIN, spi,
                          SPISettings(2000000, MSBFIRST, SPI_MODE0));

// Frequencies to scan (Hz)
const uint32_t frequencies[] = {
  433920000,  // 433.92 MHz
  315000000,  // 315.00 MHz
  868300000,  // 868.30 MHz
  915000000,  // 915.00 MHz
};
const char* freqNames[] = {"433.92", "315.00", "868.30", "915.00"};
const int numFreqs = 4;
int currentFreq = 0;

unsigned long lastChange = 0;
const unsigned long SCAN_TIMEOUT = 15000;  // 15 seconds per frequency

// Direct CC1101 register write (config register)
void cc1101WriteReg(uint8_t addr, uint8_t value) {
  spi.beginTransaction(SPISettings(2000000, MSBFIRST, SPI_MODE0));
  digitalWrite(CS_PIN, LOW);
  spi.transfer(addr);
  spi.transfer(value);
  digitalWrite(CS_PIN, HIGH);
  spi.endTransaction();
}

// Direct CC1101 status register read
uint8_t cc1101ReadStatusReg(uint8_t addr) {
  spi.beginTransaction(SPISettings(2000000, MSBFIRST, SPI_MODE0));
  digitalWrite(CS_PIN, LOW);
  spi.transfer(addr | 0xC0);  // burst + read for status registers
  uint8_t val = spi.transfer(0x00);
  digitalWrite(CS_PIN, HIGH);
  spi.endTransaction();
  return val;
}

// Convert raw RSSI byte to dBm
float rawToDbm(uint8_t raw) {
  int16_t rssi;
  if (raw >= 128) {
    rssi = ((int16_t)raw - 256) / 2 - 74;
  } else {
    rssi = raw / 2 - 74;
  }
  return (float)rssi;
}

void initRadio(uint32_t freqHz) {
  ConfigFSK_t config;
  config.frequency = freqHz;

  int state = radio.begin(config);
  if (state != RADIOLIB_ERR_NONE) {
    Serial.print("Init failed (code ");
    Serial.print(state);
    Serial.println(")");
    return;
  }

  radio.setOOK(true);

  // Set GDO0 to output asynchronous serial data (raw OOK demodulated)
  // IOCFG0 register = 0x02, value 0x01 = asynchronous serial output
  cc1101WriteReg(0x02, 0x01);

  // Enter RX mode
  radio.startReceive();
}

void setup() {
  Serial.begin(115200);
  delay(3000);

  Serial.println();
  Serial.println("CC1101 RF Scanner — Direct RSSI Monitor");
  Serial.println("=========================================");
  Serial.println();

  spi.begin(SCK_PIN, MISO_PIN, MOSI_PIN, CS_PIN);
  pinMode(GDO0_PIN, INPUT);
  pinMode(CS_PIN, OUTPUT);
  digitalWrite(CS_PIN, HIGH);

  initRadio(frequencies[currentFreq]);
  lastChange = millis();

  Serial.print("Listening on ");
  Serial.print(freqNames[currentFreq]);
  Serial.println(" MHz");
  Serial.println("Press buttons on the remote...");
  Serial.println();
}

void loop() {
  // Read live RSSI directly from CC1101 status register
  uint8_t rssiRaw = cc1101ReadStatusReg(0x34);  // RSSI status register
  float rssi = rawToDbm(rssiRaw);

  // Read GDO0 pin (raw OOK demodulated data)
  int gdo0 = digitalRead(GDO0_PIN);

  // Print compact line: freq | RSSI | bar | GDO0
  Serial.print(freqNames[currentFreq]);
  Serial.print(" MHz | RSSI: ");
  Serial.print(rssi, 1);
  Serial.print(" dBm | GDO0: ");
  Serial.print(gdo0);

  // RSSI bar
  Serial.print(" | ");
  int bars = map(constrain((int)(rssi + 120), 0, 120), 0, 120, 0, 30);
  for (int i = 0; i < bars; i++) Serial.print("#");

  // Flag signal
  if (rssi > -60) {
    Serial.print("  <<< SIGNAL");
  }

  Serial.println();

  // Switch frequency if no signal and timeout expired
  if (millis() - lastChange > SCAN_TIMEOUT) {
    currentFreq = (currentFreq + 1) % numFreqs;
    initRadio(frequencies[currentFreq]);
    lastChange = millis();
    Serial.println();
    Serial.print("--- Switching to ");
    Serial.print(freqNames[currentFreq]);
    Serial.println(" MHz ---");
    Serial.println();
  }

  delay(50);
}
