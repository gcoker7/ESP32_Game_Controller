
#include <BleGamepad.h>

BleGamepad bleGamepad("ESP32 Dual Stick Controller", "Garrett", 100);
BleGamepadConfiguration config;

// Physical buttons and joystick switches
const int buttonPins[] = {25, 32, 13, 14, 23, 33, 27};

const int buttonIDs[] = {
  BUTTON_1, BUTTON_2, BUTTON_3,
  BUTTON_4, BUTTON_5, BUTTON_6, BUTTON_7
};

// Joystick GPIO pins
const int leftX = 34;
const int leftY = 35;
const int rightX = 36;
const int rightY = 39;

// Joystick calibration
const int centerLX = 1837;
const int centerLY = 1814;

int centerRX;
int centerRY;

const int deadZone = 175;

// Average 8 ADC readings to reduce noise
int readAxis(int pin) {
  int total = 0;

  for (int i = 0; i < 8; i++) {
    total += analogRead(pin);
  }

  return total / 8;
}

// Map ADC readings to signed Bluetooth axis range
int processAxis(int value, int center) {
  if (abs(value - center) <= deadZone) {
    return 0;
  }

  if (value < center) {
    return map(value, 0, center - deadZone, -32767, 0);
  }

  return map(value, center + deadZone, 4095, 0, 32767);
}

void setup() {
  Serial.begin(115200);

  // Configure all seven digital inputs
  for (int i = 0; i < 7; i++) {
    pinMode(buttonPins[i], INPUT_PULLUP);
  }

  // Configure analog inputs
  pinMode(leftX, INPUT);
  pinMode(leftY, INPUT);
  pinMode(rightX, INPUT);
  pinMode(rightY, INPUT);

  // Calibrate right joystick
  delay(500);

  centerRX = readAxis(rightX);
  centerRY = readAxis(rightY);

  Serial.print("Right X center: ");
  Serial.println(centerRX);

  Serial.print("Right Y center: ");
  Serial.println(centerRY);

  // Bluetooth configuration
  config.setAxesMin(-32767);
  config.setAxesMax(32767);
  config.setAutoReport(false);

  bleGamepad.begin(&config);
}

void loop() {
  if (bleGamepad.isConnected()) {

    // Process all seven buttons
    for (int i = 0; i < 7; i++) {
      if (digitalRead(buttonPins[i]) == LOW) {
        bleGamepad.press(buttonIDs[i]);
      } else {
        bleGamepad.release(buttonIDs[i]);
      }
    }

    // Read and process both joysticks
    int lx = processAxis(readAxis(leftX), centerLX);
    int ly = processAxis(readAxis(leftY), centerLY);
    int rx = processAxis(readAxis(rightX), centerRX);
    int ry = processAxis(readAxis(rightY), centerRY);

    // Left joystick
    bleGamepad.setX(lx);
    bleGamepad.setY(ly);

    // Right joystick
    bleGamepad.setRX(rx);
    bleGamepad.setRY(ry);

    // Send all inputs together
    bleGamepad.sendReport();

    // Serial debugging
    Serial.printf("LX: %d | LY: %d | RX: %d | RY: %d\n",
                  lx, ly, rx, ry);
  }

  delay(10);
}
