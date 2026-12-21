/*
 * CC1101 OOK Capture via GDO2 Carrier Sense — 433.92 MHz
 *
 * GDO2 set to carrier sense output (0x0D) — confirmed working.
 * RSSI gates the capture: only record when signal is present.
 * Noise filter: ignore pulses < 100us.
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
#define GDO2_PIN  4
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

#define MAX_PULSES 600
volatile uint32_t pulseTimes[MAX_PULSES];
volatile int pulseCount = 0;
volatile bool captureDone = false;
volatile uint32_t lastEdgeTime = 0;
volatile bool capturing = false;

#define MIN_PULSE_US 100

void IRAM_ATTR gdo2ISR() {
  if (captureDone) return;
  uint32_t now = micros();
  uint32_t duration = now - lastEdgeTime;

  if (capturing && duration >= MIN_PULSE_US && pulseCount < MAX_PULSES) {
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
  Serial.println("CC1101 OOK Capture — 433.92 MHz");
  Serial.println("================================");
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

  // GDO2 = carrier sense output
  cc1101WriteReg(0x00, 0x0D);

  cc1101Strobe(0x34);
  delay(10);

  Serial.println("Ready. Press a remote button.");
  Serial.println();

  attachInterrupt(digitalPinToInterrupt(GDO2_PIN), gdo2ISR, CHANGE);
  lastEdgeTime = micros();
}

void loop() {
  float rssi = rawToDbm(readRSSIRaw());
  bool signalPresent = (rssi > -65);

  if (signalPresent && !capturing && !captureDone) {
    capturing = true;
    pulseCount = 0;
    lastEdgeTime = micros();
    Serial.println(">>> SIGNAL DETECTED — capturing...");
  }

  if (capturing && !signalPresent && !captureDone) {
    // Signal gone — wait 100ms then finish
    if (micros() - lastEdgeTime > 100000) {
      captureDone = true;
    }
  }

  if (captureDone) {
    detachInterrupt(digitalPinToInterrupt(GDO2_PIN));
    capturing = false;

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
      Serial.println("Idx  | Duration(us) | Ratio");
      Serial.println("-----+--------------+------");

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
        Serial.println("x");
      }
    }

    Serial.println();
    Serial.println("Ready for next capture. Press a button.");
    Serial.println();

    pulseCount = 0;
    captureDone = false;
    lastEdgeTime = micros();
    attachInterrupt(digitalPinToInterrupt(GDO2_PIN), gdo2ISR, CHANGE);
  }

  static unsigned long lastPrint = 0;
  if (!capturing && !captureDone && millis() - lastPrint > 2000) {
    Serial.print("Idle | RSSI: ");
    Serial.print(rssi, 0);
    Serial.println(" dBm");
    lastPrint = millis();
  }

  delay(capturing ? 1 : 100);
}
