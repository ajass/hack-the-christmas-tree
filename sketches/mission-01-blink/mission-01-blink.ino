/*
 * Hack the Christmas Tree - Mission 1: Blink an LED
 *
 * Makes an LED blink on and off at a 1-second rate.
 * Uses GPIO2, which may have an onboard LED on some HiLetgo ESP32 boards.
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
