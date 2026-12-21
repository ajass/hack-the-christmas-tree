/*
 * RadioLib CC1101 — OOK Signal Capture — 433.92 MHz
 *
 * Captures OOK data from the Christmas tree remote.
 * Filters noise (RSSI < -60) and only prints signal captures.
 * Accumulates consecutive signal captures into one buffer
 * to reconstruct the full OOK message.
 *
 * Wire on pin 7 (GDO2). No GDO0 needed.
 */

#include <RadioLib.h>
#include <SPI.h>

#define CS_PIN   10
#define GDO2_PIN  4
#define SCK_PIN   12
#define MISO_PIN  13
#define MOSI_PIN  11

SPIClass spi(FSPI);
CC1101 radio = new Module(CS_PIN, GDO2_PIN, RADIOLIB_NC, RADIOLIB_NC, spi,
                          SPISettings(8000000, MSBFIRST, SPI_MODE0));

void cc1101Strobe(uint8_t cmd) {
  spi.beginTransaction(SPISettings(8000000, MSBFIRST, SPI_MODE0));
  digitalWrite(CS_PIN, LOW); spi.transfer(cmd);
  digitalWrite(CS_PIN, HIGH); spi.endTransaction();
}
void cc1101WriteReg(uint8_t addr, uint8_t value) {
  spi.beginTransaction(SPISettings(8000000, MSBFIRST, SPI_MODE0));
  digitalWrite(CS_PIN, LOW); spi.transfer(addr); spi.transfer(value);
  digitalWrite(CS_PIN, HIGH); spi.endTransaction();
}
uint8_t cc1101ReadStatusReg(uint8_t addr) {
  spi.beginTransaction(SPISettings(8000000, MSBFIRST, SPI_MODE0));
  digitalWrite(CS_PIN, LOW); spi.transfer(addr | 0xC0);
  uint8_t val = spi.transfer(0x00);
  digitalWrite(CS_PIN, HIGH); spi.endTransaction();
  return val;
}
void cc1101ReadBurst(uint8_t addr, uint8_t *buf, uint8_t len) {
  spi.beginTransaction(SPISettings(8000000, MSBFIRST, SPI_MODE0));
  digitalWrite(CS_PIN, LOW);
  spi.transfer(addr | 0xC0);
  for (uint8_t i = 0; i < len; i++) buf[i] = spi.transfer(0x00);
  digitalWrite(CS_PIN, HIGH); spi.endTransaction();
}

float rawToDbm(uint8_t raw) {
  int16_t rssi;
  if (raw >= 128) rssi = ((int16_t)raw - 256) / 2 - 74;
  else rssi = raw / 2 - 74;
  return (float)rssi;
}

void resetRadio() {
  cc1101Strobe(0x36);  // SIDLE
  delay(1);
  cc1101Strobe(0x33);  // SCAL
  delay(2);
  cc1101Strobe(0x3A);  // SFRX
  delay(1);
  cc1101Strobe(0x34);  // SRX
  delay(2);
}

// Signal accumulation buffer
#define MAX_SIGNAL 500
uint8_t signalBuf[MAX_SIGNAL];
int signalLen = 0;
bool capturing = false;
unsigned long lastSignalTime = 0;

void setup() {
  Serial.begin(115200);
  delay(3000);
  Serial.println();
  Serial.println("CC1101 OOK Signal Capture — 433.92 MHz");
  Serial.println("====================================");
  Serial.println();

  spi.begin(SCK_PIN, MISO_PIN, MOSI_PIN, CS_PIN);
  pinMode(GDO2_PIN, INPUT);
  pinMode(CS_PIN, OUTPUT);
  digitalWrite(CS_PIN, HIGH);

  ConfigFSK_t config;
  config.frequency = 433920000;
  Serial.print("Init... ");
  int state = radio.begin(config);
  if (state != RADIOLIB_ERR_NONE) {
    Serial.print("FAILED ("); Serial.print(state); Serial.println(")");
    while (true) delay(1000);
  }
  Serial.println("OK");
  radio.setOOK(true);

  cc1101WriteReg(0x12, 0x34);  // OOK, SYNC_MODE=4
  cc1101WriteReg(0x08, 0x00);  // normal mode, no CRC
  cc1101WriteReg(0x10, 0xC7);  // 325kHz BW
  cc1101WriteReg(0x11, 0x83);  // ~2.4kbps
  cc1101WriteReg(0x06, 0x3C);  // max packet length
  cc1101WriteReg(0x07, 0x00);
  cc1101WriteReg(0x17, 0x91);  // OOK AGC
  cc1101WriteReg(0x19, 0x07);
  cc1101WriteReg(0x00, 0x0D);  // GDO2 = carrier sense

  cc1101Strobe(0x34);
  delay(10);
  resetRadio();
  delay(100);

  Serial.println("Ready. Press a remote button.");
  Serial.println("Only signal data will be shown (noise filtered).");
  Serial.println();
}

void loop() {
  uint8_t rssiRaw = cc1101ReadStatusReg(0x34);
  float rssi = rawToDbm(rssiRaw);
  uint8_t rxBytes = cc1101ReadStatusReg(0x3B);
  bool signalPresent = (rssi > -65);

  if (rxBytes > 0) {
    // Read FIFO data
    uint8_t buf[61];
    cc1101ReadBurst(0x3F, buf, rxBytes);

    // Classify: noise = all 0xFF, signal = varied bytes
    int nonFF = 0;
    for (uint8_t i = 0; i < rxBytes; i++)
      if (buf[i] != 0xFF) nonFF++;

    if (nonFF > 1) {
      // Signal data — accumulate
      for (uint8_t i = 0; i < rxBytes && signalLen < MAX_SIGNAL; i++)
        signalBuf[signalLen++] = buf[i];
      capturing = true;
      lastSignalTime = millis();
    }
    // else: noise (all 0xFF) — discard

    // Always flush and reset after each capture
    resetRadio();
  }

  // If signal ended (no data for >200ms), print accumulated signal
  if (capturing && (millis() - lastSignalTime > 200) && rxBytes == 0) {
    Serial.println();
    Serial.println("========================================");
    Serial.print(">>> FULL SIGNAL CAPTURE: ");
    Serial.print(signalLen);
    Serial.println(" bytes");
    Serial.println("========================================");
    Serial.println();

    // Print as hex
    Serial.print("Hex: ");
    for (int i = 0; i < signalLen; i++) {
      Serial.print(signalBuf[i], HEX);
      Serial.print(" ");
      if ((i + 1) % 16 == 0) Serial.println();
    }
    Serial.println();

    // Print as binary (each byte = 8 bits)
    Serial.print("Binary: ");
    for (int i = 0; i < signalLen; i++) {
      for (int b = 7; b >= 0; b--) {
        Serial.print((signalBuf[i] >> b) & 1);
      }
      Serial.print(" ");
      if ((i + 1) % 4 == 0) Serial.println();
    }
    Serial.println();

    // Print as byte array for analysis
    Serial.print("Array: {");
    for (int i = 0; i < signalLen; i++) {
      Serial.print("0x");
      if (signalBuf[i] < 16) Serial.print("0");
      Serial.print(signalBuf[i], HEX);
      if (i < signalLen - 1) Serial.print(", ");
    }
    Serial.println("}");
    Serial.println();

    Serial.println("Ready for next capture. Press a button.");
    Serial.println();

    signalLen = 0;
    capturing = false;
  }

  // Idle status every 3 seconds
  static unsigned long lastPrint = 0;
  if (!capturing && millis() - lastPrint > 3000) {
    Serial.print("Idle | RSSI: ");
    Serial.print(rssi, 0);
    Serial.println(" dBm");
    lastPrint = millis();
  }

  delay(10);
}
