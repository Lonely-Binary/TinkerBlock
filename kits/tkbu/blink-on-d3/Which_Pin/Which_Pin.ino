/*
  Which pin is the XL LED on?             TinkerBlock UNO kit / tkbu

  Holds each pin of one socket HIGH for a second in turn and says
  which in the Serial Monitor. The LED lights on only one of them:
  the second pin printed beside the socket. That is the blink.

  Wiring: the TinkerBlock UNO shield on the UNO R3, and the TK01
  XL LED in the D2/D3 socket, so it is on D3. D2 reaches one of
  the LED's NC pins, which go nowhere on the board.

  Arduino IDE
    Tools > Board: Arduino Uno
    Tools > Port:  the CH340 port (it vanishes when you unplug)
    Serial Monitor at 115200 baud. No library needed.
*/

const int SOCKET_PINS[] = {2, 3};  // printed beside the socket
const int COUNT = 2;
const unsigned long STEP_MS = 1000;

void setup() {
  Serial.begin(115200);
  for (int i = 0; i < COUNT; i++) {
    pinMode(SOCKET_PINS[i], OUTPUT);
  }
}

void loop() {
  for (int i = 0; i < COUNT; i++) {
    int pin = SOCKET_PINS[i];
    Serial.print("D");
    Serial.print(pin);
    Serial.println(" is HIGH");
    digitalWrite(pin, HIGH);       // lights the LED only on D3
    delay(STEP_MS);
    digitalWrite(pin, LOW);
  }
}
