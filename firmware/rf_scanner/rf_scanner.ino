/*
 * SmartRC CC1101 OOK Receive — No GDO0 needed — 433.92 MHz
 *
 * Uses CheckRxFifo() to poll the RX FIFO directly.
 * GDO0/GDO2 pins not required for this method.
 *
 * Wire: GPIO4 on CC1101 pin 7 (GDO2, unused by this method)
 */

#include <SPI.h>
#include "SmartRC_CC1101.h"

#define SCK_PIN   12
#define MISO_PIN  13
#define MOSI_PIN  11
#define SS_PIN    10

SmartRC_CC1101 radio;

void setup() {
  Serial.begin(115200);
  delay(3000);

  Serial.println();
  Serial.println("SmartRC OOK Receiver — 433.92 MHz");
  Serial.println("==================================");
  Serial.println();

  // Custom SPI pins (must be before Init)
  radio.setSpiPin(SCK_PIN, MISO_PIN, MOSI_PIN, SS_PIN);

  radio.Init();
  radio.setMHZ(433.92);

  if (radio.getCC1101()) {
    Serial.println("CC1101 found!");
  } else {
    Serial.println("CC1101 NOT found!");
    while (true) delay(1000);
  }

  // Configure for OOK reception
  radio.setCCMode(1);       // internal transmission mode
  radio.setModulation(2);   // 2 = ASK/OOK
  radio.setMHZ(433.92);
  radio.setSyncMode(0);      // 0 = No preamble/sync (raw receive)
  radio.setCrc(0);           // disable CRC (raw remote data)
  radio.setDRate(2.4);      // ~2.4 kbps typical for EV1527/PT2262

  Serial.print("Frequency: ");
  Serial.print(radio.getMHZ());
  Serial.print(" MHz | Data rate: ");
  Serial.print(radio.getDRate());
  Serial.println(" kbps");

  radio.SetRx();
  Serial.println();
  Serial.println("Listening. Press remote buttons.");
  Serial.println();
}

byte buffer[61] = {0};

void loop() {
  // CheckRxFifo polls the FIFO directly — no GDO0 needed
  if (radio.CheckRxFifo(100)) {
    if (radio.CheckCRC()) {
      int len = radio.ReceiveData(buffer);

      Serial.println();
      Serial.print(">>> RECEIVED ");
      Serial.print(len);
      Serial.println(" bytes:");

      Serial.print("Hex: ");
      for (int i = 0; i < len; i++) {
        Serial.print(buffer[i], HEX);
        Serial.print(" ");
      }
      Serial.println();

      Serial.print("Dec: ");
      for (int i = 0; i < len; i++) {
        Serial.print(buffer[i]);
        Serial.print(" ");
      }
      Serial.println();

      Serial.print("RSSI: ");
      Serial.print(radio.getRssi());
      Serial.println(" dBm");

      Serial.println();

      radio.SetRx();
      Serial.println("Listening again...");
    }
  }
}
