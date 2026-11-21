/*
  A wave switch                       TinkerBlock UNO kit, /manuals/tkbu

  Wave a hand over the TK57 reflective sensor and the TK01 XL LED
  toggles. More infrared back from the hand reads LOWER, so a hand is
  a drop below the background the sketch learns at start-up. It
  counts a hand once the reading drops 100 below the background and
  lets go only once it is back within 50: two lines, so the wobble
  at the edge of a hand cannot toggle twice. After each toggle it
  stops looking for 600 ms, so the gaps between spread fingers do
  not toggle it again.

  Wiring, on the TinkerBlock UNO shield:
    TK57 reflective sensor  in the A0/A1 socket, so it is on A1
                            (it takes the TK20 light sensor's place)
    TK01 XL LED             in the D2/D3 socket, so it is on D3
  A module is on the second pin printed beside its socket.

  Arduino IDE
    Tools > Board: Arduino Uno
    Tools > Port:  the CH340 port
    No library needed. Serial Monitor at 115200.
    Keep your hands away for the first second while it learns.
*/

const int SENSOR_PIN = A1;  // TK57 SIGNAL: lower = more light back
const int LED_PIN = 3;      // TK01 SIGNAL: HIGH lights it

const int ENTER_DROP = 100;  // counts under the background: a hand
const int LEAVE_DROP = 50;   // back within this: the hand has gone
const unsigned long LOCKOUT_MS = 600;  // blind after each toggle
const unsigned long EVERY_MS = 10;     // one reading this often
const unsigned long LEARN_MS = 1000;   // learn the background

int background;
bool handThere = false;
bool lampOn = false;
unsigned long lastRead = 0;
unsigned long lastToggle = 0;

// The mean of four readings, which takes the edge off the noise.
int reading() {
  long sum = 0;
  for (int i = 0; i < 4; i++) sum += analogRead(SENSOR_PIN);
  return sum / 4;
}

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  Serial.println(F("Learning the background. Hands away..."));
  long sum = 0;
  int n = 0;
  unsigned long start = millis();
  while (millis() - start < LEARN_MS) {
    sum += reading();
    n++;
    delay(EVERY_MS);
  }
  background = sum / n;
  Serial.print(F("Background "));
  Serial.print(background);
  Serial.print(F(", a hand under "));
  Serial.println(background - ENTER_DROP);
  if (background - ENTER_DROP < 0) {
    Serial.println(F("Too much reflected already: is something "
                     "over the sensor?"));
  }
}

void loop() {
  unsigned long now = millis();
  if (now - lastRead < EVERY_MS) return;
  lastRead = now;

  int r = reading();
  int drop = background - r;   // how far below the background

  if (!handThere && drop >= ENTER_DROP) {
    handThere = true;
    // A hand, unless it is the same wave still passing.
    if (now - lastToggle >= LOCKOUT_MS) {
      lampOn = !lampOn;
      digitalWrite(LED_PIN, lampOn ? HIGH : LOW);
      lastToggle = now;
      Serial.print(F("Hand at "));
      Serial.print(r);
      Serial.println(lampOn ? F(": on") : F(": off"));
    }
  } else if (handThere && drop <= LEAVE_DROP) {
    handThere = false;           // gone: ready for the next one
  }
}
