/*
 * RadioLib CC1101 — OOK FIFO Poll — 433.92 MHz
 *
 * Back to RadioLib (doesn't crash on ESP32-S3).
 * Wire on pin 7 (GDO2). Polls RX FIFO directly via SPI.
 * No GDO0 interrupt needed.
 *
 * Configures OOK, no sync word, then polls RXBYTES
 * register. If data is in the FIFO, reads it.
 */

#include <RadioLib.h>
#include <SPI.h>

#define CS_PIN   10
#define GDO2_PIN  4   // wire on pin 7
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
uint8_t cc1101ReadReg(uint8_t addr) {
  spi.beginTransaction(SPISettings(8000000, MSBFIRST, SPI_MODE0));
  digitalWrite(CS_PIN, LOW); spi.transfer(addr | 0x80);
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

void setup() {
  Serial.begin(115200);
  delay(3000);
  Serial.println();
  Serial.println("RadioLib OOK FIFO Poll — 433.92 MHz");
  Serial.println("=====================================");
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

  // OOK config: carrier-sense triggered capture, no CRC
  // MDMCFG2: OOK (MOD_FORMAT=3), SYNC_MODE=4 (CS above threshold)
  // 0x34 = 0b00110100: MOD_FORMAT=3, SYNC_MODE=4
  cc1101WriteReg(0x12, 0x34);
  cc1101WriteReg(0x08, 0x00);  // PKTCTRL0: normal packet mode, no CRC
  cc1101WriteReg(0x10, 0xC7);  // MDMCFG4: 325kHz BW
  cc1101WriteReg(0x11, 0x83);  // MDMCFG3: ~2.4kbps
  cc1101WriteReg(0x06, 0x3C);  // PKTLEN: max packet length (60 bytes)
  cc1101WriteReg(0x07, 0x00);  // PKTCTRL1: no address check
  cc1101WriteReg(0x17, 0x91);  // AGCCTRL0: OOK AGC
  cc1101WriteReg(0x19, 0x07);  // AGCCTRL2

  // GDO2 = carrier sense (for signal detection)
  cc1101WriteReg(0x00, 0x0D);

  cc1101Strobe(0x34);  // SRX
  delay(10);

  // Discard initial noise capture
  cc1101Strobe(0x36);  // SIDLE
  delay(1);
  cc1101Strobe(0x33);  // SCAL
  delay(2);
  cc1101Strobe(0x3A);  // SFRX
  delay(1);
  cc1101Strobe(0x34);  // SRX
  delay(100);  // Let AGC settle

  Serial.print("MARCSTATE: 0x");
  Serial.println(cc1101ReadStatusReg(0x35) & 0x1F, HEX);
  Serial.println();
  Serial.println("Listening. Press remote buttons.");
  Serial.println();
}

void loop() {
  // Read RSSI for signal detection
  uint8_t rssiRaw = cc1101ReadStatusReg(0x34);
  float rssi = rawToDbm(rssiRaw);

  // Read RXBYTES — how many bytes in the FIFO
  uint8_t rxBytes = cc1101ReadStatusReg(0x3B);

  // Read PKTSTATUS for carrier sense
  uint8_t pktStatus = cc1101ReadStatusReg(0x38);
  bool cs = (pktStatus & 0x40) != 0;

  static unsigned long lastPrint = 0;

  if (rxBytes > 0) {
    // Data in FIFO — read it!
    Serial.println();
    Serial.print(">>> FIFO has ");
    Serial.print(rxBytes);
    Serial.println(" bytes!");

    uint8_t buf[61];
    cc1101ReadBurst(0x3F, buf, rxBytes);  // RXFIFO burst read

    Serial.print("Hex: ");
    for (uint8_t i = 0; i < rxBytes; i++) {
      Serial.print(buf[i], HEX);
      Serial.print(" ");
    }
    Serial.println();

    Serial.print("RSSI: ");
    Serial.print(rssi, 0);
    Serial.println(" dBm");

    // Reset AGC + flush + re-enter RX
    cc1101Strobe(0x36);  // SIDLE (go idle)
    delay(1);
    cc1101Strobe(0x33);  // SCAL (re-calibrate, resets AGC)
    delay(2);
    cc1101Strobe(0x3A);  // SFRX (flush RX FIFO)
    delay(1);
    cc1101Strobe(0x34);  // SRX (re-enter RX)
    delay(2);

    Serial.println("Listening again...");
    Serial.println();
  } else if (rssi > -60) {
    // Signal present but no FIFO data
    if (millis() - lastPrint > 500) {
      Serial.print("Signal! RSSI: ");
      Serial.print(rssi, 0);
      Serial.print(" dBm | CS: ");
      Serial.print(cs ? "1" : "0");
      Serial.print(" | FIFO: ");
      Serial.print(rxBytes);
      Serial.println(" bytes");
      lastPrint = millis();
    }
  } else {
    if (millis() - lastPrint > 2000) {
      Serial.print("Idle | RSSI: ");
      Serial.print(rssi, 0);
      Serial.println(" dBm");
      lastPrint = millis();
    }
  }

  delay(10);
}
