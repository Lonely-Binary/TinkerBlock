/*
  A knob that dims the LED            TinkerBlock UNO kit, /manuals/tkbu

  The TK07 disc potentiometer sets the brightness of the TK01 XL LED.
  The reading is squared before it becomes a duty cycle, so equal
  turns of the wheel look like equal steps of brightness.

  Wiring, on the TinkerBlock UNO shield:
    TK07 disc potentiometer  in the D9/A0 socket, so it is on A0
    TK01 XL LED              in the D2/D3 socket, so it is on D3
  A module is on the second pin printed beside its socket.

  Arduino IDE
    Tools > Board: Arduino Uno
    Tools > Port:  the CH340 port
    No library needed. Serial Monitor at 115200.
*/

const int KNOB_PIN = A0;   // TK07 SIGNAL
const int LED_PIN = 3;     // TK01 SIGNAL: a ~ pin, so it can PWM

// 1023 x 1023 / 4104 = 255: the top of the wheel is full brightness.
const long SQUARE_DIV = 4104;

int lastDuty = -1;

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
}

void loop() {
  long n = analogRead(KNOB_PIN);        // 0 to 1023
  int duty = n * n / SQUARE_DIV;        // 0 to 255, squared

  analogWrite(LED_PIN, duty);

  // Print only when something changed, so the monitor stays readable.
  if (duty != lastDuty) {
    Serial.print("knob ");
    Serial.print(n);
    Serial.print("  duty ");
    Serial.println(duty);
    lastDuty = duty;
  }
  delay(20);
}
