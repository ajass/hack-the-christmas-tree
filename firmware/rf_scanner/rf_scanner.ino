/*
 * CC1101 GDO Pin Finder — 433.92 MHz
 *
 * Sets BOTH GDO0 and GDO2 to "carrier sense" output (0x0D).
 * When a signal is received, the correct GDO pin goes HIGH.
 * This helps identify which physical pin is GDO0 vs GDO2.
 *
 * Also reads back IOCFG0 and IOCFG2 to verify register writes.
 * Then uses interrupt on GPIO4 to detect pin changes.
 *
 * Usage:
 *   1. Upload sketch
 *   2. Open serial monitor at 115200
 *   3. Note the "GDO0 pin: X" value at startup
 *   4. Press a remote button — if GDO0pin changes, you found the right pin
 *   5. If not, move the GPIO4 wire to the adjacent CC1101 pin and reset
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

uint8_t cc1101ReadReg(uint8_t addr) {
  spi.beginTransaction(SPISettings(8000000, MSBFIRST, SPI_MODE0));
  digitalWrite(CS_PIN, LOW);
  spi.transfer(addr | 0x80);  // config register read
  uint8_t val = spi.transfer(0x00);
  digitalWrite(CS_PIN, HIGH);
  spi.endTransaction();
  return val;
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

// Track GDO pin transitions
volatile int gdoTransitionCount = 0;
volatile uint32_t gdoLastTime = 0;
volatile uint32_t gdoPulseDuration = 0;

void IRAM_ATTR gdoISR() {
  uint32_t now = micros();
  gdoPulseDuration = now - gdoLastTime;
  gdoLastTime = now;
  gdoTransitionCount++;
}

void setup() {
  Serial.begin(115200);
  delay(3000);

  Serial.println();
  Serial.println("CC1101 GDO Pin Finder — 433.92 MHz");
  Serial.println("====================================");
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
    Serial.print("FAILED (");
    Serial.print(state);
    Serial.println(")");
    while (true) delay(1000);
  }
  Serial.println("OK");

  radio.setOOK(true);

  // Set BOTH GDO0 and GDO2 to carrier sense output (0x0D)
  // IOCFG0 (0x02) = 0x0D
  // IOCFG2 (0x00) = 0x0D
  cc1101WriteReg(0x02, 0x0D);  // GDO0 = carrier sense
  cc1101WriteReg(0x00, 0x0D);  // GDO2 = carrier sense

  // Verify register writes
  uint8_t iocfg0 = cc1101ReadReg(0x02);
  uint8_t iocfg2 = cc1101ReadReg(0x00);
  Serial.print("IOCFG0 (GDO0 cfg): 0x");
  Serial.println(iocfg0, HEX);
  Serial.print("IOCFG2 (GDO2 cfg): 0x");
  Serial.println(iocfg2, HEX);

  if (iocfg0 != 0x0D || iocfg2 != 0x0D) {
    Serial.println("WARNING: Register write verification failed!");
  }

  // Enter RX mode
  cc1101Strobe(0x34);
  delay(10);

  // Check initial pin state
  Serial.print("GDO0 pin (GPIO4): ");
  Serial.println(digitalRead(GDO0_PIN));

  // Attach interrupt
  attachInterrupt(digitalPinToInterrupt(GDO0_PIN), gdoISR, CHANGE);
  gdoLastTime = micros();

  Serial.println();
  Serial.println("Both GDO pins set to carrier sense output.");
  Serial.println("Press a remote button.");
  Serial.println("If GDO transitions > 0, this pin is a GDO output.");
  Serial.println("If 0, move GPIO4 wire to next CC1101 pin and reset.");
  Serial.println();
}

void loop() {
  static unsigned long lastPrint = 0;

  if (millis() - lastPrint > 500) {
    uint8_t rssiRaw = readRSSIRaw();
    float rssi = rawToDbm(rssiRaw);

    Serial.print("RSSI: ");
    Serial.print(rssi, 0);
    Serial.print(" dBm | GDO4: ");
    Serial.print(digitalRead(GDO0_PIN));
    Serial.print(" | transitions: ");
    Serial.print(gdoTransitionCount);

    if (gdoTransitionCount > 0) {
      Serial.print(" | last pulse: ");
      Serial.print(gdoPulseDuration);
      Serial.print(" us");
    }

    if (rssi > -60) Serial.print(" <<< SIGNAL");

    Serial.println();
    lastPrint = millis();
  }

  delay(10);
}
