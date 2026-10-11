#include <BleGamepad.h>

BleGamepad bleGamepad("ESP32 Controller", "Garrett", 100);

const int buttonPin = 25;

void setup() {
  pinMode(buttonPin, INPUT_PULLUP);
  bleGamepad.begin();
}

void loop() {
  if (bleGamepad.isConnected()) {
    if (digitalRead(buttonPin) == LOW) {
      bleGamepad.press(BUTTON_1);
    } else {
      bleGamepad.release(BUTTON_1);
    }
  }

  delay(10);
}