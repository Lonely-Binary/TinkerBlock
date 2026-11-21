/*
  A short press and a long press on one button.
                                          TinkerBlock UNO kit / tkbu

  A short press turns the XL LED on or off. Holding the button
  for a second sets it blinking, at the moment the second is up,
  while the button is still down; the release that follows does
  nothing. A short press stops the blink.

  Wiring: the TinkerBlock UNO shield on the UNO R3.
    TK04 push button in the D6/D7 socket, so it is on D7.
    TK01 XL LED in the D2/D3 socket, so it is on D3.

  Arduino IDE
    Tools > Board: Arduino Uno
    Tools > Port:  the CH340 port (it vanishes when you unplug)
    Serial Monitor at 115200 baud. No library needed.
*/

const int BUTTON = 7;
const int LED = 3;
const unsigned long DEBOUNCE_MS = 20;
const unsigned long HOLD_MS = 1000;
const unsigned long BLINK_MS = 150;

const int OFF = 0, ON = 1, BLINK = 2;
int mode = OFF;

int reading = LOW, state = LOW;
unsigned long lastChange = 0;
unsigned long pressedAt = 0;
bool longDone = false;      // this press has already acted

void setup() {
  Serial.begin(115200);
  pinMode(BUTTON, INPUT);   // the TK04 has its own pull-down
  pinMode(LED, OUTPUT);
}

void loop() {
  unsigned long now = millis();
  int r = digitalRead(BUTTON);
  if (r != reading) {
    reading = r;
    lastChange = now;
  }
  if (reading != state && now - lastChange >= DEBOUNCE_MS) {
    state = reading;
    if (state == HIGH) {              // pressed: start the clock
      pressedAt = now;
      longDone = false;
    } else if (!longDone) {           // let go before HOLD_MS
      mode = (mode == OFF) ? ON : OFF;
      Serial.print("short press, ");
      Serial.print(now - pressedAt);
      Serial.println(" ms");
    }
  }

  // Decide a long press while it is still held, not at release.
  if (state == HIGH && !longDone && now - pressedAt >= HOLD_MS) {
    longDone = true;
    mode = BLINK;
    Serial.println("long press");
  }

  if (mode == BLINK) {
    digitalWrite(LED, (now / BLINK_MS) % 2 ? HIGH : LOW);
  } else {
    digitalWrite(LED, mode == ON ? HIGH : LOW);
  }
}
