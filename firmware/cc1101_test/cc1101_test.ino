/*
 * Minimal test — does RadioLib inclusion alone crash the ESP32?
 * No SPI, no radio objects, just the include and a print.
 */

#include <RadioLib.h>

void setup() {
  Serial.begin(115200);
  delay(3000);
  Serial.println("RadioLib included. Sketch running.");
}

void loop() {
  delay(10000);
}
