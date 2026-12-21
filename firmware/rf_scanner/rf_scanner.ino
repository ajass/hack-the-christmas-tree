/*
 * CC1101 OOK Receive — GDO0 on pin 8 — 433.92 MHz
 *
 * Fix: use RADIOLIB_NC for reset/GPIO in Module constructor.
 * This prevents RadioLib from toggling MISO/SCK pins during init.
 *
 * Wire: GPIO4 → CC1101 pin 8 (GDO0)
 */

#include <RadioLib.h>
#include <SPI.h>

#define CS_PIN   10
#define GDO0_PIN  4   // now on pin 8
#define SCK_PIN   12
#define MISO_PIN  13
#define MOSI_PIN  11

SPIClass spi(FSPI);
// Fix: RADIOLIB_NC for rst and gpio — don't let RadioLib touch MISO/SCK
CC1101 radio = new Module(CS_PIN, GDO0_PIN, RADIOLIB_NC, RADIOLIB_NC, spi,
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
uint8_t cc1101ReadReg(uint8_t addr) {
  spi.beginTransaction(SPISettings(8000000, MSBFIRST, SPI_MODE0));
  digitalWrite(CS_PIN, LOW); spi.transfer(addr | 0x80);
  uint8_t val = spi.transfer(0x00);
  digitalWrite(CS_PIN, HIGH); spi.endTransaction();
  return val;
}

#define MAX_PULSES 600
uint32_t pulseTimes[MAX_PULSES];
int pulseCount = 0;

void setup() {
  Serial.begin(115200);
  delay(3000);
  Serial.println();
  Serial.println("CC1101 OOK Receive — GDO0");
  Serial.println("==========================");
  Serial.println();

  spi.begin(SCK_PIN, MISO_PIN, MOSI_PIN, CS_PIN);
  pinMode(GDO0_PIN, INPUT);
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

  // OOK registers per datasheet
  cc1101WriteReg(0x00, 0x01);  // IOCFG2: async serial (backup)
  cc1101WriteReg(0x02, 0x01);  // IOCFG0: async serial out on GDO0
  cc1101WriteReg(0x08, 0x60);  // PKTCTRL0: async serial mode
  cc1101WriteReg(0x10, 0xC7);  // MDMCFG4: 325kHz BW
  cc1101WriteReg(0x11, 0x83);  // MDMCFG3: ~2.4kbps
  cc1101WriteReg(0x12, 0x30);  // MDMCFG2: OOK
  cc1101WriteReg(0x17, 0x91);  // AGCCTRL0: OOK AGC
  cc1101WriteReg(0x18, 0x00);  // AGCCTRL1
  cc1101WriteReg(0x19, 0x07);  // AGCCTRL2
  cc1101WriteReg(0x1C, 0x1D);  // FOCCFG
  cc1101WriteReg(0x1D, 0x1C);  // BSCFG

  cc1101Strobe(0x34);  // SRX
  delay(10);

  Serial.print("IOCFG0: 0x"); Serial.println(cc1101ReadReg(0x02), HEX);
  Serial.print("MDMCFG2: 0x"); Serial.println(cc1101ReadReg(0x12), HEX);
  Serial.print("GDO0 pin: "); Serial.println(digitalRead(GDO0_PIN));
  Serial.println();
  Serial.println("Ready. Press and hold a remote button.");
  Serial.println();
}

void loop() {
  int lastPin = digitalRead(GDO0_PIN);
  unsigned long lastChange = 0;

  // Wait for first transition
  while (true) {
    int pin = digitalRead(GDO0_PIN);
    if (pin != lastPin) {
      pulseCount = 0;
      lastChange = micros();
      lastPin = pin;
      Serial.println(">>> CAPTURE STARTED");
      break;
    }
    delayMicroseconds(10);
  }

  // Capture
  while (pulseCount < MAX_PULSES) {
    int pin = digitalRead(GDO0_PIN);
    if (pin != lastPin) {
      unsigned long now = micros();
      unsigned long duration = now - lastChange;
      if (duration >= 50) {
        pulseTimes[pulseCount] = duration;
        pulseCount++;
      }
      lastPin = pin;
      lastChange = now;
    }
    if (micros() - lastChange > 300000) break;
  }

  // Print
  Serial.println();
  Serial.print(">>> CAPTURED ");
  Serial.print(pulseCount);
  Serial.println(" pulses:");
  Serial.println();

  if (pulseCount > 0) {
    uint32_t minPulse = 999999;
    for (int i = 0; i < pulseCount; i++)
      if (pulseTimes[i] < minPulse) minPulse = pulseTimes[i];
    Serial.print("Shortest: ");
    Serial.print(minPulse);
    Serial.println(" us");
    Serial.println();
    for (int i = 0; i < pulseCount; i++) {
      Serial.print(i);
      Serial.print(": ");
      Serial.print(pulseTimes[i]);
      Serial.print(" us (");
      Serial.print((float)pulseTimes[i] / minPulse, 1);
      Serial.println("x)");
    }
    Serial.println();
    Serial.print("Compact: ");
    for (int i = 0; i < pulseCount; i++) {
      Serial.print(pulseTimes[i] / (minPulse / 2));
      if (i < pulseCount - 1) Serial.print(",");
    }
    Serial.println();
  }

  Serial.println();
  Serial.println("Ready for next capture.");
  Serial.println();
  delay(2000);
}
