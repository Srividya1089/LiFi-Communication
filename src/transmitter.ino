// Li-Fi Transmitter Firmware (Arduino Uno R3)
// Modulates PC Serial ASCII characters using On-Off Keying (OOK)

const int transmitterPin = 3;  // Connected to IRF540N MOSFET Gate via 330 Ohm resistor
const int bitDelay = 10;       // Bit duration in milliseconds (100 bps)

void setup() {
  pinMode(transmitterPin, OUTPUT);
  digitalWrite(transmitterPin, LOW);
  Serial.begin(9600);  // Match baud rate in Arduino IDE Serial Monitor
}

void transmitByte(char c) {
  for (int i = 0; i < 8; i++) {
    bool bitVal = (c >> i) & 1;       // Extract LSB-first bit
    digitalWrite(transmitterPin, bitVal);
    delay(bitDelay);                  // Hold LED ON/OFF for one bit period
  }
  digitalWrite(transmitterPin, LOW);  // Return LED to idle LOW after byte
}

void loop() {
  if (Serial.available() > 0) {
    char data = Serial.read();
    if (data != '\n' && data != '\r') {
      transmitByte(data);
    }
  }
}
