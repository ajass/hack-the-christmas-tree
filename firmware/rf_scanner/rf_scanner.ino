/*
 * CC1101 OOK Receive — Full Register Config — 433.92 MHz
 *
 * Manually configures all CC1101 registers for OOK reception
 * per datasheet recommendations. GDO2 = async serial data output.
 *
 * If GDO2 doesn't produce data, try moving GPIO4 wire to pin 8
 * (which may be GDO0 on this module).
 */

#include <RadioLib.h>
#include <SPI.h>

#define CS_PIN   10
#define GDO2_PIN  4
#define SCK_PIN   12
#define MISO_PIN  13
#define MOSI_PIN  11

SPIClass spi(FSPI);
CC1101 radio = new Module(CS_PIN, GDO2_PIN, MISO_PIN, SCK_PIN, spi,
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
  Serial.println("CC1101 OOK Receive — Full Config");
  Serial.println("==================================");
  Serial.println();

  spi.begin(SCK_PIN, MISO_PIN, MOSI_PIN, CS_PIN);
  pinMode(GDO2_PIN, INPUT);
  pinMode(CS_PIN, OUTPUT);
  digitalWrite(CS_PIN, HIGH);

  // Initialize with RadioLib
  ConfigFSK_t config;
  config.frequency = 433920000;
  Serial.print("Init... ");
  int state = radio.begin(config);
  if (state != RADIOLIB_ERR_NONE) {
    Serial.print("FAILED ("); Serial.print(state); Serial.println(")");
    while (true) delay(1000);
  }
  Serial.println("OK");

  // Now manually set all OOK registers
  // Per CC1101 datasheet recommendations for OOK/ASK:

  // IOCFG2 (0x00) = 0x01: GDO2 = async serial data output
  cc1101WriteReg(0x00, 0x01);

  // IOCFG0 (0x02) = 0x01: GDO0 = async serial data output (in case pin 8 is GDO0)
  cc1101WriteReg(0x02, 0x01);

  // PKTCTRL0 (0x08) = 0x60: async serial mode, no CRC, fixed length
  cc1101WriteReg(0x08, 0x60);

  // MDMCFG4 (0x10) = 0xC7: 325kHz BW, data rate exponent
  // Wider bandwidth for better OOK detection
  cc1101WriteReg(0x10, 0xC7);

  // MDMCFG3 (0x11) = 0x83: data rate mantissa (~2.4 kbps)
  cc1101WriteReg(0x11, 0x83);

  // MDMCFG2 (0x12) = 0x30: OOK modulation, no Manchester, no preamble/sync
  // MOD_FORMAT = 3 (OOK), DEM_DCFILT_OFF = 0
  cc1101WriteReg(0x12, 0x30);

  // AGCCTRL0 (0x17) = 0x91: OOK AGC settings
  // HYST_LEVEL=2, WAIT_TIME=1, AGC_CHN_RATE=1
  cc1101WriteReg(0x17, 0x91);

  // AGCCTRL1 (0x18) = 0x00: AGC limit
  cc1101WriteReg(0x18, 0x00);

  // AGCCTRL2 (0x19) = 0x07: MAGN_TARGET=7, RSSI_MODE=0
  cc1101WriteReg(0x19, 0x07);

  // FOCCFG (0x1C) = 0x1D: frequency offset compensation
  cc1101WriteReg(0x1C, 0x1D);

  // BSCFG (0x1D) = 0x1C: bit synchronization config
  cc1101WriteReg(0x1D, 0x1C);

  // TEST2 (0x22) = 0x88
  cc1101WriteReg(0x22, 0x88);
  // TEST1 (0x21) = 0x31
  cc1101WriteReg(0x21, 0x31);
  // TEST0 (0x20) = 0x09
  cc1101WriteReg(0x20, 0x09);

  // Enter RX mode
  cc1101Strobe(0x34);  // SRX
  delay(10);

  // Verify key registers
  Serial.print("IOCFG2: 0x"); Serial.println(cc1101ReadReg(0x00), HEX);
  Serial.print("IOCFG0: 0x"); Serial.println(cc1101ReadReg(0x02), HEX);
  Serial.print("MDMCFG2: 0x"); Serial.println(cc1101ReadReg(0x12), HEX);
  Serial.print("PKTCTRL0: 0x"); Serial.println(cc1101ReadReg(0x08), HEX);
  Serial.print("GDO2 pin: "); Serial.println(digitalRead(GDO2_PIN));

  Serial.println();
  Serial.println("Ready. Press and hold a remote button.");
  Serial.println("If no capture, move GPIO4 wire to pin 8 on CC1101.");
  Serial.println();
}

void loop() {
  int lastPin = digitalRead(GDO2_PIN);
  unsigned long lastChange = 0;

  // Wait for first transition
  while (true) {
    int pin = digitalRead(GDO2_PIN);
    if (pin != lastPin) {
      pulseCount = 0;
      lastChange = micros();
      lastPin = pin;
      Serial.println(">>> CAPTURE STARTED");
      break;
    }
    delayMicroseconds(10);
  }

  // Capture loop
  while (pulseCount < MAX_PULSES) {
    int pin = digitalRead(GDO2_PIN);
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
    if (micros() - lastChange > 300000) break;  // 300ms timeout
  }

  // Print results
  Serial.println();
  Serial.print(">>> CAPTURED ");
  Serial.print(pulseCount);
  Serial.println(" pulses:");
  Serial.println();

  if (pulseCount > 0) {
    uint32_t minPulse = 999999;
    for (int i = 0; i < pulseCount; i++)
      if (pulseTimes[i] < minPulse) minPulse = pulseTimes[i];

    Serial.print("Shortest pulse: ");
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
