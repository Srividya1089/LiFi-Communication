// Li-Fi Receiver Firmware (Arduino Uno R3)
// Demodulates optical OOK pulses from Solar Panel + LM358 stage onto a 16x2 I2C LCD

#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);  // Common I2C addresses: 0x27 or 0x3F

const int sensorPin = 2;  // Digital logic signal from LM358 Pin 1
const int bitDelay = 10;  // Must match transmitter bitDelay (ms)

int cursorCol = 0;
int cursorRow = 0;

void setup() {
  pinMode(sensorPin, INPUT);
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("Li-Fi Receiver");
  delay(2000);
  lcd.clear();
}

void printWrapped(char c) {
  lcd.setCursor(cursorCol, cursorRow);
  lcd.print(c);
  cursorCol++;

  if (cursorCol >= 16) {
    cursorCol = 0;
    cursorRow++;
    if (cursorRow >= 2) {
      delay(1000);
      lcd.clear();
      cursorRow = 0;
    }
  }
}

void loop() {
  if (digitalRead(sensorPin) == HIGH) {  // Detect leading optical pulse
    char receivedChar = 0;
    delay(bitDelay / 2);                 // Offset to sample mid-bit

    for (int i = 0; i < 8; i++) {
      if (digitalRead(sensorPin) == HIGH) {
        receivedChar |= (1 << i);
      }
      delay(bitDelay);
    }

    if (receivedChar >= 32 && receivedChar <= 126) {  // Printable ASCII filter
      printWrapped(receivedChar);
    }
  }
}
