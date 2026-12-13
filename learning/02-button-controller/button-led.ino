/*
 * Hack the Christmas Tree - Learning Mission 2: Button Controller
 *
 * Version 1: Press and hold the button to light the LED.
 * Version 2: Press the button to toggle the LED on/off (light switch).
 *
 * Board: ESP32-S3 N16R8
 * FQBN:  esp32:esp32:esp32s3
 *
 * Button: GPIO5 (with INPUT_PULLUP, pressed = LOW)
 * LED:    GPIO2
 */

int ledPin = 2;
int buttonPin = 5;  // GPIO5 on ESP32-S3

// Toggle state variables
bool ledOn = false;
bool lastButtonState = HIGH;
bool currentButtonState = HIGH;

void setup() {
  pinMode(ledPin, OUTPUT);
  pinMode(buttonPin, INPUT_PULLUP);
  Serial.begin(115200);
  Serial.println("Button Controller ready. Try Version 1 or 2 below.");
}

void loop() {
  // --- VERSION 1: Press to light (uncomment to use) ---
  /*
  int buttonState = digitalRead(buttonPin);
  if (buttonState == LOW) {
    digitalWrite(ledPin, HIGH);
  } else {
    digitalWrite(ledPin, LOW);
  }
  delay(100);
  */

  // --- VERSION 2: Toggle on each press ---
  currentButtonState = digitalRead(buttonPin);

  if (currentButtonState == LOW && lastButtonState == HIGH) {
    // Button was just pressed - toggle the LED
    if (ledOn) {
      ledOn = false;
      digitalWrite(ledPin, LOW);
      Serial.println("LED OFF");
    } else {
      ledOn = true;
      digitalWrite(ledPin, HIGH);
      Serial.println("LED ON");
    }
    delay(50);  // Debounce
  }

  lastButtonState = currentButtonState;
}
