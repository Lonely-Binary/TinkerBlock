/*
  Single, double and triple clicks on one button.
                                          TinkerBlock UNO kit / tkbu

  Presses close together are one group. A group ends when the
  button has been up for GAP_MS; then the sketch counts it.
    1 click   the XL LED on or off
    2 clicks  dim
    3 clicks  blink
  A single click is only known once the gap has passed, so it
  always acts GAP_MS after the release.

  Wiring: the TinkerBlock UNO shield on the UNO R3.
    TK04 push button in the D6/D7 socket, so it is on D7.
    TK01 XL LED in the D2/D3 socket, so it is on D3 (a ~ pin).

  Arduino IDE
    Tools > Board: Arduino Uno
    Tools > Port:  the CH340 port (it vanishes when you unplug)
    Serial Monitor at 115200 baud. No library needed.
*/

const int BUTTON = 7;
const int LED = 3;
const unsigned long DEBOUNCE_MS = 20;
const unsigned long GAP_MS = 400;
const unsigned long BLINK_MS = 150;
const int DIM_LEVEL = 24;

const int OFF = 0, ON = 1, DIM = 2, BLINK = 3;
int mode = OFF;

int reading = LOW, state = LOW;
unsigned long lastChange = 0;
unsigned long releasedAt = 0;
int clicks = 0;             // presses in the group so far

void act(int n) {
  Serial.print(n);
  Serial.println(n == 1 ? " click" : " clicks");
  if (n == 1) mode = (mode == OFF) ? ON : OFF;
  else if (n == 2) mode = DIM;
  else if (n == 3) mode = BLINK;
  else Serial.println("  nothing does that yet");
}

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
    if (state == HIGH) clicks++;      // one more in this group
    else releasedAt = now;            // the gap starts here
  }

  // Up, and quiet for GAP_MS since the last release: count it.
  if (clicks > 0 && state == LOW && now - releasedAt >= GAP_MS) {
    act(clicks);
    clicks = 0;
  }

  if (mode == BLINK) analogWrite(LED, (now / BLINK_MS) % 2 ? 255 : 0);
  else if (mode == DIM) analogWrite(LED, DIM_LEVEL);
  else analogWrite(LED, mode == ON ? 255 : 0);
}
