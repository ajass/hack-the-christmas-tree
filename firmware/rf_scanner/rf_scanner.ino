/*
 * CC1101 OOK Signal Capture — 433.92 MHz
 *
 * Confirmed: remote transmits on 433.92 MHz (RSSI spikes to -45 dBm).
 * This sketch captures the OOK pulse timing by reading the carrier
 * sense (CS) bit from PKTSTATUS at high speed.
 *
 * When a signal is detected (RSSI above threshold), it records the
 * on/off timing of the carrier to capture the remote's protocol.
 *
 * Usage:
 *   1. Upload sketch
 *   2. Open serial monitor at 115200
 *   3. Press a button on the remote ONCE
 *   4. The timing pattern prints automatically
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

// OOK capture state
#define MAX_PULSES 200
uint16_t pulses[MAX_PULSES];  // pulse durations in microseconds
int pulseCount = 0;
bool capturing = false;
bool lastCS = false;
unsigned long lastChange = 0;

// RSSI threshold for signal detection
#define RSSI_THRESHOLD -60  // dBm — above this = signal present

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

  radio.setOOK(true);

  // Set GDO0 to carrier sense output (0x0D)
  cc1101WriteReg(0x02, 0x0D);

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

  Serial.println();
  Serial.println("Ready. Press a button on the remote.");
  Serial.println("Signal will be captured automatically.");
  Serial.println();
}

void loop() {
  // Read RSSI
  uint8_t rssiRaw = cc1101ReadStatusReg(0x34);
  float rssi = rawToDbm(rssiRaw);

  // Read PKTSTATUS for carrier sense bit
  uint8_t pktStatus = cc1101ReadStatusReg(0x38);
  bool cs = (pktStatus & 0x40) != 0;

  // Detect signal: RSSI above threshold
  bool signalPresent = (rssi > RSSI_THRESHOLD);

  if (signalPresent && !capturing) {
    // Start capturing
    capturing = true;
    pulseCount = 0;
    lastCS = cs;
    lastChange = micros();
    Serial.println(">>> SIGNAL DETECTED — capturing pulses...");
    Serial.print("RSSI: ");
    Serial.print(rssi, 0);
    Serial.println(" dBm");
  }

  if (capturing) {
    // Record CS transitions with timing
    if (cs != lastCS) {
      unsigned long now = micros();
      unsigned long duration = now - lastChange;

      if (pulseCount < MAX_PULSES) {
        pulses[pulseCount] = (uint16_t)(duration / 10);  // store in 10us units
        pulseCount++;
      }

      lastCS = cs;
      lastChange = now;
    }

    // End capture if: buffer full, or signal gone for >200ms
    if (pulseCount >= MAX_PULSES || (!signalPresent && (micros() - lastChange > 200000))) {
      // Print captured pulses
      Serial.println();
      Serial.print("Captured ");
      Serial.print(pulseCount);
      Serial.println(" pulses:");
      Serial.println();
      Serial.println("Pulse  | Duration(us) | State");
      Serial.println("-------+-------------+------");

      unsigned long total = 0;
      for (int i = 0; i < pulseCount; i++) {
        unsigned long dur = pulses[i] * 10;
        Serial.print(i);
        Serial.print("      | ");
        Serial.print(dur);
        Serial.print("        | ");
        Serial.println((i % 2 == 0) ? "ON" : "OFF");
        total += dur;
      }

      Serial.println();
      Serial.print("Total duration: ");
      Serial.print(total / 1000);
      Serial.println(" ms");
      Serial.println();
      Serial.println("Ready for next capture. Press a button.");
      Serial.println();

      capturing = false;
      pulseCount = 0;
    }
  }

  // Print idle status every second
  static unsigned long lastPrint = 0;
  if (!capturing && millis() - lastPrint > 1000) {
    Serial.print("Idle | RSSI: ");
    Serial.print(rssi, 0);
    Serial.println(" dBm");
    lastPrint = millis();
  }

  // Fast poll when signal might be present
  if (capturing) {
    delayMicroseconds(100);
  } else {
    delay(10);
  }
}
