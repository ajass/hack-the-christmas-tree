/*
 * CC1101 OOK Capture via GDO2 — 433.92 MHz
 *
 * DISCOVERY: GPIO4 is wired to GDO2 (not GDO0 as originally mapped).
 * IOCFG2 (register 0x00) controls this pin.
 *
 * Sets GDO2 to async serial output (0x01) for raw OOK demodulated data.
 * Uses interrupt to capture pulse edge timing in microseconds.
 *
 * Usage:
 *   1. Upload sketch
 *   2. Open serial monitor at 115200
 *   3. Press a button on the remote ONCE
 *   4. Pulse timing prints automatically
 */

#include <RadioLib.h>
#include <SPI.h>

#define CS_PIN   10
#define GDO2_PIN  4   // actually GDO2, not GDO0
#define SCK_PIN   12
#define MISO_PIN  13
#define MOSI_PIN  11

SPIClass spi(FSPI);
CC1101 radio = new Module(CS_PIN, GDO2_PIN, MISO_PIN, SCK_PIN, spi,
                          SPISettings(8000000, MSBFIRST, SPI_MODE0));

void cc1101Strobe(uint8_t cmd) {
  spi.beginTransaction(SPISettings(8000000, MSBFIRST, SPI_MODE0));
  digitalWrite(CS_PIN, LOW);
  spi.transfer(cmd);
  digitalWrite(CS_PIN, HIGH);
  spi.endTransaction();
}

void cc1101WriteReg(uint8_t addr, uint8_t value) {
  spi.beginTransaction(SPISettings(8000000, MSBFIRST, SPI_MODE0));
  digitalWrite(CS_PIN, LOW);
  spi.transfer(addr);
  spi.transfer(value);
  digitalWrite(CS_PIN, HIGH);
  spi.endTransaction();
}

uint8_t readRSSIRaw() {
  spi.beginTransaction(SPISettings(8000000, MSBFIRST, SPI_MODE0));
  digitalWrite(CS_PIN, LOW);
  spi.transfer(0x34 | 0xC0);
  uint8_t val = spi.transfer(0x00);
  digitalWrite(CS_PIN, HIGH);
  spi.endTransaction();
  return val;
}

float rawToDbm(uint8_t raw) {
  int16_t rssi;
  if (raw >= 128) rssi = ((int16_t)raw - 256) / 2 - 74;
  else rssi = raw / 2 - 74;
  return (float)rssi;
}

// Interrupt-based pulse capture
#define MAX_PULSES 600
volatile uint32_t pulseTimes[MAX_PULSES];
volatile int pulseCount = 0;
volatile bool captureDone = false;
volatile uint32_t lastEdgeTime = 0;
volatile bool firstEdge = true;

// Noise filter: ignore pulses shorter than 50us (noise)
#define MIN_PULSE_US 50

void IRAM_ATTR gdo2ISR() {
  if (captureDone) return;
  uint32_t now = micros();
  uint32_t duration = now - lastEdgeTime;

  if (firstEdge) {
    firstEdge = false;
    lastEdgeTime = now;
    return;
  }

  if (duration >= MIN_PULSE_US && pulseCount < MAX_PULSES) {
    pulseTimes[pulseCount] = duration;
    pulseCount++;
  }

  lastEdgeTime = now;

  if (pulseCount >= MAX_PULSES) {
    captureDone = true;
  }
}

void setup() {
  Serial.begin(115200);
  delay(3000);

  Serial.println();
  Serial.println("CC1101 OOK Capture via GDO2 — 433.92 MHz");
  Serial.println("===========================================");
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
    Serial.print("FAILED (");
    Serial.print(state);
    Serial.println(")");
    while (true) delay(1000);
  }
  Serial.println("OK");

  radio.setOOK(true);

  // Configure for async serial mode (raw OOK output)
  // PKTCTRL0 (0x08) = 0x60: async serial mode, no CRC
  cc1101WriteReg(0x08, 0x60);

  // IOCFG2 (0x00) = 0x01: GDO2 = async serial data output
  cc1101WriteReg(0x00, 0x01);

  // IOCFG0 (0x02) = 0x2E: default (not used)
  cc1101WriteReg(0x02, 0x2E);

  // Data rate ~2.4 kbps for EV1527/PT2262 remotes
  cc1101WriteReg(0x10, 0xF7);  // MDMCFG4
  cc1101WriteReg(0x11, 0x83);  // MDMCFG3

  // Enter RX mode
  cc1101Strobe(0x34);
  delay(10);

  Serial.println("Ready. Press a remote button.");
  Serial.println("Pulse timing will be captured automatically.");
  Serial.println();

  // Attach interrupt
  attachInterrupt(digitalPinToInterrupt(GDO2_PIN), gdo2ISR, CHANGE);
  lastEdgeTime = micros();
  firstEdge = true;
}

void loop() {
  if (captureDone) {
    detachInterrupt(digitalPinToInterrupt(GDO2_PIN));

    Serial.println();
    Serial.print(">>> CAPTURED ");
    Serial.print(pulseCount);
    Serial.println(" pulses:");
    Serial.println();

    // Print as timing table
    Serial.println("Idx  | Duration(us) | Ratio");
    Serial.println("-----+--------------+------");

    // Find the shortest pulse to estimate base unit
    uint32_t minPulse = 999999;
    for (int i = 0; i < pulseCount; i++) {
      if (pulseTimes[i] < minPulse) minPulse = pulseTimes[i];
    }

    Serial.print("Shortest pulse: ");
    Serial.print(minPulse);
    Serial.println(" us (base unit)");
    Serial.println();

    for (int i = 0; i < pulseCount; i++) {
      Serial.print(i);
      if (i < 10) Serial.print("    ");
      else if (i < 100) Serial.print("   ");
      else Serial.print("  ");
      Serial.print(" | ");
      Serial.print(pulseTimes[i]);
      if (pulseTimes[i] < 10000) Serial.print("            ");
      else Serial.print("           ");
      Serial.print(" | ");
      Serial.print((float)pulseTimes[i] / minPulse, 1);
      Serial.print("x");
      Serial.println();
    }

    Serial.println();
    Serial.println("Ready for next capture. Press a button.");
    Serial.println();

    // Reset
    pulseCount = 0;
    captureDone = false;
    firstEdge = true;
    lastEdgeTime = micros();
    attachInterrupt(digitalPinToInterrupt(GDO2_PIN), gdo2ISR, CHANGE);
  }

  // Idle status every 2 seconds
  static unsigned long lastPrint = 0;
  if (!captureDone && millis() - lastPrint > 2000) {
    float rssi = rawToDbm(readRSSIRaw());
    Serial.print("Idle | RSSI: ");
    Serial.print(rssi, 0);
    Serial.println(" dBm");
    lastPrint = millis();
  }

  delay(100);
}
