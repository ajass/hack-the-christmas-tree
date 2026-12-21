/*
 * CC1101 Diagnostic Scanner
 *
 * Reads multiple CC1101 status registers to diagnose RX behavior.
 * Prints RSSI, MARCSTATE, PKTSTATUS (carrier sense + GDO0 state).
 * Sends SRX strobe directly to force RX mode.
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

// CC1101 strobe command
void cc1101Strobe(uint8_t cmd) {
  spi.beginTransaction(SPISettings(2000000, MSBFIRST, SPI_MODE0));
  digitalWrite(CS_PIN, LOW);
  spi.transfer(cmd);
  digitalWrite(CS_PIN, HIGH);
  spi.endTransaction();
}

void cc1101WriteReg(uint8_t addr, uint8_t value) {
  spi.beginTransaction(SPISettings(2000000, MSBFIRST, SPI_MODE0));
  digitalWrite(CS_PIN, LOW);
  spi.transfer(addr);
  spi.transfer(value);
  digitalWrite(CS_PIN, HIGH);
  spi.endTransaction();
}

uint8_t cc1101ReadStatusReg(uint8_t addr) {
  spi.beginTransaction(SPISettings(2000000, MSBFIRST, SPI_MODE0));
  digitalWrite(CS_PIN, LOW);
  spi.transfer(addr | 0xC0);
  uint8_t val = spi.transfer(0x00);
  digitalWrite(CS_PIN, HIGH);
  spi.endTransaction();
  return val;
}

// Read the chip status byte (returned on any SPI transfer)
uint8_t cc1101ReadChipStatus() {
  spi.beginTransaction(SPISettings(2000000, MSBFIRST, SPI_MODE0));
  digitalWrite(CS_PIN, LOW);
  uint8_t status = spi.transfer(0x00);  // NOP
  digitalWrite(CS_PIN, HIGH);
  spi.endTransaction();
  return status;
}

float rawToDbm(uint8_t raw) {
  int16_t rssi;
  if (raw >= 128) {
    rssi = ((int16_t)raw - 256) / 2 - 74;
  } else {
    rssi = raw / 2 - 74;
  }
  return (float)rssi;
}

void setup() {
  Serial.begin(115200);
  delay(3000);

  Serial.println();
  Serial.println("CC1101 Diagnostic Scanner");
  Serial.println("==========================");
  Serial.println();

  spi.begin(SCK_PIN, MISO_PIN, MOSI_PIN, CS_PIN);
  pinMode(GDO0_PIN, INPUT);
  pinMode(CS_PIN, OUTPUT);
  digitalWrite(CS_PIN, HIGH);

  // Initialize CC1101 at 433.92 MHz
  ConfigFSK_t config;
  config.frequency = 433920000;

  Serial.print("Init CC1101... ");
  int state = radio.begin(config);
  if (state != RADIOLIB_ERR_NONE) {
    Serial.print("FAILED (code ");
    Serial.print(state);
    Serial.println(")");
    while (true) { delay(1000); }
  }
  Serial.println("OK");

  // Enable OOK
  radio.setOOK(true);

  // Set GDO0 to asynchronous serial data output (raw OOK)
  cc1101WriteReg(0x02, 0x01);

  // Read chip status to see current state
  uint8_t chipStatus = cc1101ReadChipStatus();
  Serial.print("Chip status: 0x");
  Serial.println(chipStatus, HEX);

  // Force RX mode with SRX strobe (0x34)
  Serial.println("Sending SRX strobe...");
  cc1101Strobe(0x34);
  delay(10);

  // Read MARCSTATE to confirm we're in RX
  uint8_t marcState = cc1101ReadStatusReg(0x35);
  Serial.print("MARCSTATE: 0x");
  Serial.print(marcState, HEX);
  Serial.print(" (");
  Serial.print(marcState & 0x1F);
  Serial.println(")");
  // MARCSTATE 0x0D = RX, 0x01 = IDLE, 0x13 = RX_OVERFLOW
  if ((marcState & 0x1F) == 0x0D) {
    Serial.println("Radio is in RX mode.");
  } else {
    Serial.println("WARNING: Radio NOT in RX mode!");
  }

  Serial.println();
  Serial.println("Listening on 433.92 MHz. Press remote buttons.");
  Serial.println("Output: RSSI dBm | CS(carrier sense) | GDO0 | PKTSTATUS");
  Serial.println();
}

void loop() {
  // Read RSSI
  uint8_t rssiRaw = cc1101ReadStatusReg(0x34);
  float rssi = rawToDbm(rssiRaw);

  // Read PKTSTATUS (0x38): bit7=GDO0, bit6=CS(carrier sense)
  uint8_t pktStatus = cc1101ReadStatusReg(0x38);
  bool carrierSense = (pktStatus & 0x40) != 0;
  bool gdo0State = (pktStatus & 0x80) != 0;

  // Read GDO0 pin directly
  int gdo0Pin = digitalRead(GDO0_PIN);

  // Read MARCSTATE
  uint8_t marcState = cc1101ReadStatusReg(0x35) & 0x1F;

  // Print diagnostic line
  Serial.print("RSSI:");
  Serial.print(rssi, 0);
  Serial.print("dBm | CS:");
  Serial.print(carrierSense ? "1" : "0");
  Serial.print(" | GDO0pin:");
  Serial.print(gdo0Pin);
  Serial.print(" | GDO0reg:");
  Serial.print(gdo0State ? "1" : "0");
  Serial.print(" | PKT:0x");
  Serial.print(pktStatus, HEX);
  Serial.print(" | MARC:0x");
  Serial.print(marcState, HEX);

  if (carrierSense) {
    Serial.print(" <<< CARRIER SENSE");
  }

  Serial.println();

  delay(100);
}
