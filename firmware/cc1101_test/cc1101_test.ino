/*
 * Test A: No RadioLib — just serial print
 * Upload this FIRST. If it prints, serial works and RadioLib is the problem.
 * If it doesn't print, the issue is serial/USB setup.
 */

void setup() {
  Serial.begin(115200);
  delay(3000);
  Serial.println("Test A: Serial works without RadioLib.");
}

void loop() {
  delay(10000);
}
