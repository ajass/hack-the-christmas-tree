/*
 * Test A: No RadioLib — repeated serial print
 * Prints "tick" every second like the old LED sketch.
 * If this works, serial is fine and we can add RadioLib back.
 */

void setup() {
  Serial.begin(115200);
}

void loop() {
  Serial.println("tick");
  delay(1000);
}
