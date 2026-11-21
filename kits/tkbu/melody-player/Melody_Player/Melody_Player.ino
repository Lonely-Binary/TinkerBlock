// Melody_Player.ino: three public-domain tunes on the passive
// buzzer. Each press of the push button starts the next tune,
// even in the middle of one.
//
// Wiring, on the TinkerBlock UNO shield:
//   TK37 passive buzzer in the D8/D9 socket, so it is on D9
//   TK04 push button in the D6/D7 socket, so it is on D7
// Tools > Board: Arduino Uno
// Tools > Port: the CH340 port
// Serial Monitor: 115200 baud
// No library: tone() is part of the Arduino core.
//
// A note is a number, MIDI style: 69 is A4 and each step is a
// semitone. hz() turns it into a frequency by equal temperament,
// 440 x 2^((n - 69) / 12), so the sketch needs no note table.

const byte BUZZER = 9;
const byte BUTTON = 7;

// Note names in lower case: A5 and A6 are already pin names.
enum : byte {
  REST = 0, g5 = 79, a5 = 81, b5 = 83, c6 = 84, d6 = 86,
  e6 = 88, f6 = 89, g6 = 91, a6 = 93
};

struct Note { byte key; byte eighths; };

// Beethoven, Symphony No. 9 (1824): the Ode to Joy theme.
const Note ODE[] = {
  {e6,2},{e6,2},{f6,2},{g6,2},{g6,2},{f6,2},{e6,2},{d6,2},
  {c6,2},{c6,2},{d6,2},{e6,2},{e6,3},{d6,1},{d6,4},
  {e6,2},{e6,2},{f6,2},{g6,2},{g6,2},{f6,2},{e6,2},{d6,2},
  {c6,2},{c6,2},{d6,2},{e6,2},{d6,3},{c6,1},{c6,4}
};

// An 18th-century French melody, later sung to Twinkle Twinkle.
const Note TWINKLE[] = {
  {c6,2},{c6,2},{g6,2},{g6,2},{a6,2},{a6,2},{g6,4},
  {f6,2},{f6,2},{e6,2},{e6,2},{d6,2},{d6,2},{c6,4},
  {g6,2},{g6,2},{f6,2},{f6,2},{e6,2},{e6,2},{d6,4},
  {g6,2},{g6,2},{f6,2},{f6,2},{e6,2},{e6,2},{d6,4},
  {c6,2},{c6,2},{g6,2},{g6,2},{a6,2},{a6,2},{g6,4},
  {f6,2},{f6,2},{e6,2},{e6,2},{d6,2},{d6,2},{c6,4}
};

// Frere Jacques, a French round.
const Note FRERE[] = {
  {c6,2},{d6,2},{e6,2},{c6,2},{c6,2},{d6,2},{e6,2},{c6,2},
  {e6,2},{f6,2},{g6,4},{e6,2},{f6,2},{g6,4},
  {g6,1},{a6,1},{g6,1},{f6,1},{e6,2},{c6,2},
  {g6,1},{a6,1},{g6,1},{f6,1},{e6,2},{c6,2},
  {c6,2},{g5,2},{c6,4},{c6,2},{g5,2},{c6,4}
};

struct Tune { const char *name; const Note *notes; byte count; };
#define TUNE(name, a) { name, a, sizeof(a) / sizeof(Note) }
const Tune TUNES[] = {
  TUNE("Ode to Joy", ODE),
  TUNE("Twinkle Twinkle", TWINKLE),
  TUNE("Frere Jacques", FRERE)
};
const byte TUNE_COUNT = sizeof(TUNES) / sizeof(Tune);

const unsigned int EIGHTH_MS = 150;  // one eighth note
const byte SOUND_PCT = 90;           // the rest of it is silence

int tune = -1;              // none yet
byte next = 0;              // the next note to play
bool playing = false;
unsigned long noteAt = 0;   // when the current note began
unsigned long noteMs = 0;   // its whole length, gap included

bool raw = LOW, pressed = LOW;
unsigned long rawAt = 0;

unsigned int hz(byte key) {
  return 440.0 * pow(2.0, (key - 69) / 12.0) + 0.5;
}

void start(int t) {
  noTone(BUZZER);
  tune = t;
  next = 0;
  playing = true;
  noteAt = millis();
  noteMs = 0;               // so the first note starts now
  Serial.print("Playing ");
  Serial.println(TUNES[t].name);
}

// True once per press: HIGH for 20 ms after being LOW.
bool buttonPressed() {
  bool reading = digitalRead(BUTTON);
  if (reading != raw) {
    raw = reading;
    rawAt = millis();
  }
  if (raw != pressed && millis() - rawAt >= 20) {
    pressed = raw;
    return pressed == HIGH;
  }
  return false;
}

void setup() {
  pinMode(BUZZER, OUTPUT);
  digitalWrite(BUZZER, LOW);  // HIGH would hold the coil on
  pinMode(BUTTON, INPUT);     // the TK04 has its own pull-down
  Serial.begin(115200);
  Serial.println("Press the button for a tune.");
}

void loop() {
  if (buttonPressed()) start((tune + 1) % TUNE_COUNT);

  if (!playing || millis() - noteAt < noteMs) return;

  const Tune &t = TUNES[tune];
  if (next >= t.count) {
    playing = false;
    Serial.println("End. Press for the next tune.");
    return;
  }
  Note n = t.notes[next++];
  noteAt += noteMs;           // no drift: each note from the last
  noteMs = (unsigned long)n.eighths * EIGHTH_MS;
  if (n.key != REST) {
    // tone() with a length stops itself and leaves the pin LOW.
    tone(BUZZER, hz(n.key), noteMs * SOUND_PCT / 100);
  }
}
