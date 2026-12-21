/*
 * SmartRC CC1101 OOK Receive — 433.92 MHz
 *
 * Uses SmartRC-CC1101-Driver-Lib instead of RadioLib.
 * Wire: GPIO4 on CC1101 pin 7 (GDO2).
 * SmartRC handles OOK register config internally.
 */

#include <SPI.h>
#include "SmartRC_CC1101.h"

#define SCK_PIN   12
#define MISO_PIN  13
#define MOSI_PIN  11
#define SS_PIN    10
#define GDO0_PIN   4

SmartRC_CC1101 radio;

void setup() {
  Serial.begin(115200);
  delay(3000);

  Serial.println();
  Serial.println("SmartRC CC1101 — 433.92 MHz");
  Serial.println("=============================");
  Serial.println();

  // Set custom SPI pins (must be before Init)
  radio.setSpiPin(SCK_PIN, MISO_PIN, MOSI_PIN, SS_PIN);

  radio.Init();
  radio.setMHZ(433.92);

  if (radio.getCC1101()) {
    Serial.println("CC1101 found!");
  } else {
    Serial.println("CC1101 NOT found!");
    while (true) delay(1000);
  }

  // Print config
  Serial.print("Frequency: ");
  Serial.print(radio.getMHZ());
  Serial.println(" MHz");

  radio.SetRx();
  Serial.println("Listening. Press remote buttons.");
  Serial.println();
}

void loop() {
  if (radio.CheckReceiveFlag()) {
    byte buffer[64];
    byte len = radio.ReceiveData(buffer);

    Serial.println();
    Serial.print(">>> RECEIVED ");
    Serial.print(len);
    Serial.println(" bytes:");

    Serial.print("Hex: ");
    for (byte i = 0; i < len; i++) {
      Serial.print(buffer[i], HEX);
      Serial.print(" ");
    }
    Serial.println();

    Serial.print("Dec: ");
    for (byte i = 0; i < len; i++) {
      Serial.print(buffer[i]);
      Serial.print(" ");
    }
    Serial.println();
    Serial.println();

    // Re-enter RX
    radio.SetRx();
    Serial.println("Listening again...");
  }
}
