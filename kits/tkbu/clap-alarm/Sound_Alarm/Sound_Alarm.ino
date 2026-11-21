/*
  A sound alarm                       TinkerBlock UNO kit, /manuals/tkbu

  The TK27 microphone listens. When a sound swings SIGNAL 200 mV
  more than the quiet room did at start-up, the TK36 active buzzer
  and the TK01 XL LED beep together for five seconds. While it beeps,
  and for half a second after, the sketch does not listen: the
  buzzer is louder than the threshold, and an alarm that hears
  itself never stops.

  Loudness is the swing: the highest minus the lowest reading over
  50 ms. One reading says nothing, because SIGNAL swings both ways
  around a resting level that differs from board to board.

  Wiring, on the TinkerBlock UNO shield:
    TK27 microphone      in the D9/A0 socket, so it is on A0
                         (it takes the TK07 knob's place)
    TK36 active buzzer   in the D10/D11 socket, so it is on D11
    TK01 XL LED          in the D2/D3 socket, so it is on D3
  A module is on the second pin printed beside its socket.

  Arduino IDE
    Tools > Board: Arduino Uno
    Tools > Port:  the CH340 port
    No library needed. Serial Monitor at 115200.
    Keep quiet for the first second while it measures the room.
*/

const int MIC_PIN = A0;      // TK27 SIGNAL
const int BUZZER_PIN = 11;   // TK36 SIGNAL: HIGH sounds it
const int LED_PIN = 3;       // TK01 SIGNAL: HIGH lights it

const float MV_PER_COUNT = 5000.0 / 1024;  // 5 V reference
const unsigned long WINDOW_MS = 50;  // one loudness measurement
const unsigned long LEARN_MS = 1000; // the quiet room
const float MARGIN_MV = 200;         // how much louder than quiet
const unsigned long RING_MS = 5000;  // how long the alarm sounds
const unsigned long BEEP_MS = 200;   // on 200, off 200
const unsigned long DEAF_MS = 500;   // still deaf after it stops

float thresholdMv;
unsigned long alarms = 0;

// Highest minus lowest reading over one window, in mV.
float swingMv() {
  int lo = 1023;
  int hi = 0;
  unsigned long start = millis();
  while (millis() - start < WINDOW_MS) {
    int r = analogRead(MIC_PIN);
    if (r < lo) lo = r;
    if (r > hi) hi = r;
  }
  return (hi - lo) * MV_PER_COUNT;
}

void both(bool on) {
  digitalWrite(BUZZER_PIN, on ? HIGH : LOW);
  digitalWrite(LED_PIN, on ? HIGH : LOW);
}

// Beeps for RING_MS, then waits out DEAF_MS. It does not read the
// microphone at all in that time, so it cannot hear its own beeps.
void ring() {
  unsigned long start = millis();
  while (millis() - start < RING_MS) {
    both(((millis() - start) / BEEP_MS) % 2 == 0);
  }
  both(false);
  delay(DEAF_MS);
}

void setup() {
  Serial.begin(115200);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(LED_PIN, OUTPUT);
  both(false);

  Serial.println(F("Measuring the quiet room. Keep quiet..."));
  float quiet = 0;
  unsigned long start = millis();
  while (millis() - start < LEARN_MS) {
    float s = swingMv();
    if (s > quiet) quiet = s;
  }
  thresholdMv = quiet + MARGIN_MV;
  Serial.print(F("Quiet swing "));
  Serial.print(quiet, 0);
  Serial.print(F(" mV; the alarm goes off above "));
  Serial.print(thresholdMv, 0);
  Serial.println(F(" mV"));
}

void loop() {
  float s = swingMv();
  if (s > thresholdMv) {
    alarms++;
    Serial.print(F("Alarm "));
    Serial.print(alarms);
    Serial.print(F(": "));
    Serial.print(s, 0);
    Serial.println(F(" mV"));
    ring();
  }
}
