/*
 * CC1101 OOK Capture — Polling GDO2 — 433.92 MHz
 *
 * Polls GDO2 pin directly with digitalRead() in a tight loop.
 * No interrupt needed. Records pin state changes with microsecond timing.
 *
 * GDO2 = carrier sense output (0x0D) — confirmed working.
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

#define MAX_PULSES 600
uint32_t pulseTimes[MAX_PULSES];
int pulseCount = 0;

void setup() {
  Serial.begin(115200);
  delay(3000);
  Serial.println();
  Serial.println("CC1101 OOK Polling Capture — 433.92 MHz");
  Serial.println("=========================================");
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

  Serial.print("GDO2 pin: ");
  Serial.println(digitalRead(GDO2_PIN));
  Serial.println();
  Serial.println("Ready. Press and hold a remote button.");
  Serial.println();
}

void loop() {
  int lastPin = digitalRead(GDO2_PIN);
  unsigned long startTime = 0;
  unsigned long lastChange = 0;
  bool active = false;

  // Wait for pin to go LOW (signal present — CS inverts)
  // In the pin finder, pin was 1 with no signal, 0 with signal
  while (true) {
    int pin = digitalRead(GDO2_PIN);

    if (!active && pin != lastPin) {
      // First transition — start capturing
      active = true;
      pulseCount = 0;
      lastChange = micros();
      lastPin = pin;
      Serial.println(">>> CAPTURE STARTED");
      break;
    }
    lastPin = pin;
    delayMicroseconds(10);
  }

  // Capture loop — poll pin as fast as possible
  while (pulseCount < MAX_PULSES) {
    int pin = digitalRead(GDO2_PIN);

    if (pin != lastPin) {
      unsigned long now = micros();
      unsigned long duration = now - lastChange;

      if (duration >= 50) {  // 50us noise filter
        pulseTimes[pulseCount] = duration;
        pulseCount++;
      }

      lastPin = pin;
      lastChange = now;
    }

    // Timeout: no change for 200ms = signal ended
    if (micros() - lastChange > 200000) {
      break;
    }
  }

  // Print captured pulses
  Serial.println();
  Serial.print(">>> CAPTURED ");
  Serial.print(pulseCount);
  Serial.println(" pulses:");
  Serial.println();

  if (pulseCount > 0) {
    // Find shortest pulse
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

    // Also print as compact sequence for analysis
    Serial.println();
    Serial.print("Compact: ");
    for (int i = 0; i < pulseCount; i++) {
      Serial.print(pulseTimes[i] / (minPulse / 2));
      if (i < pulseCount - 1) Serial.print(",");
    }
    Serial.println();
  }

  Serial.println();
  Serial.println("Ready for next capture. Press a button.");
  Serial.println();

  // Wait 2 seconds before allowing next capture
  delay(2000);
}
