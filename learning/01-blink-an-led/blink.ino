/*
 * Hack the Christmas Tree - Learning Mission 1: Blink an LED
 *
 * Makes an LED blink on and off at a 1-second rate.
 * Uses GPIO2 on the ESP32-S3.
 *
 * Board: ESP32-S3 N16R8
 * FQBN:  esp32:esp32:esp32s3
 */

int ledPin = 2;  // LED connected to GPIO2

void setup() {
  pinMode(ledPin, OUTPUT);  // Set pin as output
}

void loop() {
  digitalWrite(ledPin, HIGH);  // LED on
  delay(1000);                 // Wait 1 second
  digitalWrite(ledPin, LOW);   // LED off
  delay(1000);                 // Wait 1 second
}
