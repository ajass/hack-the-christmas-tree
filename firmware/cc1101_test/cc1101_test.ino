/*
 * Test B: USBSerial instead of Serial
 * Forces output to native USB CDC (ttyACM0).
 */

void setup() {
  USBSerial.begin(115200);
}

void loop() {
  USBSerial.println("tick");
  delay(1000);
}
