/*
 * CC1101 OOK Signal Capture — 433.92 MHz
 *
 * Confirmed: remote transmits on 433.92 MHz (RSSI -45 dBm).
 * Configures CC1101 for asynchronous serial mode so GDO0 outputs
 * raw OOK demodulated data. Uses interrupt to capture pulse timing.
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
#define GDO0_PIN  4
#define SCK_PIN   12
#define MISO_PIN  13
#define MOSI_PIN  11

SPIClass spi(FSPI);
CC1101 radio = new Module(CS_PIN, GDO0_PIN, MISO_PIN, SCK_PIN, spi,
                          SPISettings(4000000, MSBFIRST, SPI_MODE0));

void cc1101Strobe(uint8_t cmd) {
  spi.beginTransaction(SPISettings(4000000, MSBFIRST, SPI_MODE0));
  digitalWrite(CS_PIN, LOW);
  spi.transfer(cmd);
  digitalWrite(CS_PIN, HIGH);
  spi.endTransaction();
}

void cc1101WriteReg(uint8_t addr, uint8_t value) {
  spi.beginTransaction(SPISettings(4000000, MSBFIRST, SPI_MODE0));
  digitalWrite(CS_PIN, LOW);
  spi.transfer(addr);
  spi.transfer(value);
  digitalWrite(CS_PIN, HIGH);
  spi.endTransaction();
}

uint8_t cc1101ReadStatusReg(uint8_t addr) {
  spi.beginTransaction(SPISettings(4000000, MSBFIRST, SPI_MODE0));
  digitalWrite(CS_PIN, LOW);
  spi.transfer(addr | 0xC0);
  uint8_t val = spi.transfer(0x00);
  digitalWrite(CS_PIN, HIGH);
  spi.endTransaction();
  return val;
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

// Interrupt-based pulse capture
#define MAX_PULSES 512
volatile uint32_t pulseTimes[MAX_PULSES];
volatile int pulseCount = 0;
volatile bool captureDone = false;
volatile uint32_t lastEdgeTime = 0;

void IRAM_ATTR gdo0ISR() {
  if (captureDone) return;
  uint32_t now = micros();
  if (pulseCount < MAX_PULSES) {
    pulseTimes[pulseCount] = now - lastEdgeTime;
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
  Serial.println("CC1101 OOK Signal Capture — 433.92 MHz");
  Serial.println("=========================================");
  Serial.println();

  spi.begin(SCK_PIN, MISO_PIN, MOSI_PIN, CS_PIN);
  pinMode(GDO0_PIN, INPUT);
  pinMode(CS_PIN, OUTPUT);
  digitalWrite(CS_PIN, HIGH);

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

  // Enable OOK modulation
  radio.setOOK(true);

  // Configure for asynchronous serial mode (raw OOK output on GDO0)
  // PKTCTRL0 (0x08): PKT_FORMAT=3 (async serial), no CRC
  // 0b01100000 = 0x60
  cc1101WriteReg(0x08, 0x60);

  // IOCFG0 (0x02): GDO0 = asynchronous serial data output (0x01)
  cc1101WriteReg(0x02, 0x01);

  // Set data rate to ~2.4 kbps (typical for EV1527/PT2262 remotes)
  // MDMCFG4 (0x10) and MDMCFG3 (0x11) control data rate
  // For ~2.4 kbps: MDMCFG4=0xF7, MDMCFG3=0x83 (RadioLib default may differ)
  // Also set RX bandwidth for OOK: MDMCFG4[7:4] = 0xF (200kHz)
  cc1101WriteReg(0x10, 0xF7);  // MDMCFG4: BW=200kHz, DRATE_M=7
  cc1101WriteReg(0x11, 0x83);  // MDMCFG3: DRATE_E=3

  // Enter RX mode
  cc1101Strobe(0x34);  // SRX
  delay(10);

  // Verify RX mode
  uint8_t marcState = cc1101ReadStatusReg(0x35) & 0x1F;
  Serial.print("MARCSTATE: 0x");
  Serial.print(marcState, HEX);
  if (marcState == 0x0D) {
    Serial.println(" (RX)");
  } else {
    Serial.println(" (NOT RX!)");
  }

  // Check GDO0 pin state
  Serial.print("GDO0 pin: ");
  Serial.println(digitalRead(GDO0_PIN));

  // Attach interrupt on GDO0 pin (both rising and falling edges)
  attachInterrupt(digitalPinToInterrupt(GDO0_PIN), gdo0ISR, CHANGE);

  Serial.println();
  Serial.println("Ready. Press a button on the remote.");
  Serial.println("Pulse timing will be captured automatically.");
  Serial.println();
}

void loop() {
  if (captureDone) {
    // Detach interrupt during printing
    detachInterrupt(digitalPinToInterrupt(GDO0_PIN));

    Serial.println();
    Serial.print(">>> CAPTURED ");
    Serial.print(pulseCount);
    Serial.println(" edges:");
    Serial.println();

    // Print all pulse durations
    for (int i = 0; i < pulseCount; i++) {
      Serial.print(i);
      Serial.print(": ");
      Serial.print(pulseTimes[i]);
      Serial.println(" us");
    }

    Serial.println();
    Serial.print("Total pulses: ");
    Serial.println(pulseCount);

    // Calculate total duration
    uint64_t total = 0;
    for (int i = 0; i < pulseCount; i++) {
      total += pulseTimes[i];
    }
    Serial.print("Total duration: ");
    Serial.print((uint32_t)(total / 1000));
    Serial.println(" ms");

    Serial.println();
    Serial.println("Ready for next capture. Press a button.");
    Serial.println();

    // Reset
    pulseCount = 0;
    captureDone = false;
    lastEdgeTime = micros();

    // Re-attach interrupt
    attachInterrupt(digitalPinToInterrupt(GDO0_PIN), gdo0ISR, CHANGE);
  }

  // Idle status every 2 seconds
  static unsigned long lastPrint = 0;
  if (!captureDone && millis() - lastPrint > 2000) {
    uint8_t rssiRaw = cc1101ReadStatusReg(0x34);
    float rssi = rawToDbm(rssiRaw);
    Serial.print("Idle | RSSI: ");
    Serial.print(rssi, 0);
    Serial.print(" dBm | GDO0: ");
    Serial.println(digitalRead(GDO0_PIN));
    lastPrint = millis();
  }

  delay(100);
}
