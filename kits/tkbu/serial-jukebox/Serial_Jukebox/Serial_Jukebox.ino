// Serial_Jukebox.ino: the melody player, driven from the Serial
// Monitor. Type a command and press Enter (or not: every
// character is a command, and line endings are ignored).
//
//   1 2 3  play that tune        p  pause or carry on
//   s      stop                  +  faster    -  slower
//   u      up a semitone         d  down a semitone
//   ?      this list
//
// Wiring, on the TinkerBlock UNO shield:
//   TK37 passive buzzer in the D8/D9 socket, so it is on D9
// Tools > Board: Arduino Uno
// Tools > Port: the CH340 port
// Serial Monitor: 115200 baud, any line ending
// No library.

const byte BUZZER = 9;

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

const byte SOUND_PCT = 90;
const int TEMPO_STEP = 15, MIN_EIGHTH = 60, MAX_EIGHTH = 300;
const int MAX_SHIFT = 12;

int eighthMs = 150;         // the tempo: one eighth note, ms
int shift = 0;              // transpose, semitones
int tune = 0;
byte next = 0;
bool playing = false;
unsigned long noteAt = 0;
unsigned long noteMs = 0;

unsigned int hz(int key) {
  return 440.0 * pow(2.0, (key - 69) / 12.0) + 0.5;
}

void help() {
  Serial.println("1 2 3 tune, p pause, s stop, + faster, - slower,");
  Serial.println("u up a semitone, d down a semitone, ? this list");
}

void resume() {
  playing = true;
  noteAt = millis();
  noteMs = 0;
}

void command(char c) {
  if (c >= '1' && c < '1' + TUNE_COUNT) {
    noTone(BUZZER);
    tune = c - '1';
    next = 0;
    resume();
    Serial.print("Playing ");
    Serial.println(TUNES[tune].name);
  } else if (c == 'p') {
    if (playing) {
      noTone(BUZZER);
      playing = false;
      Serial.println("Paused");
    } else if (next > 0 && next < TUNES[tune].count) {
      resume();
      Serial.println("Carrying on");
    } else {
      Serial.println("Nothing to carry on: type 1, 2 or 3");
    }
  } else if (c == 's') {
    noTone(BUZZER);
    playing = false;
    next = 0;
    Serial.println("Stopped");
  } else if (c == '+' || c == '-') {
    eighthMs += (c == '+') ? -TEMPO_STEP : TEMPO_STEP;
    eighthMs = constrain(eighthMs, MIN_EIGHTH, MAX_EIGHTH);
    Serial.print("Eighth note: ");
    Serial.print(eighthMs);
    Serial.println(" ms");
  } else if (c == 'u' || c == 'd') {
    shift += (c == 'u') ? 1 : -1;
    shift = constrain(shift, -MAX_SHIFT, MAX_SHIFT);
    Serial.print("Transpose: ");
    Serial.print(shift);
    Serial.print(" semitones, first note ");
    Serial.print(hz(TUNES[tune].notes[0].key + shift));
    Serial.println(" Hz");
  } else if (c == '?') {
    help();
  } else {
    Serial.print("Unknown command: ");
    Serial.println(c);
  }
}

void setup() {
  pinMode(BUZZER, OUTPUT);
  digitalWrite(BUZZER, LOW);  // HIGH would hold the coil on
  Serial.begin(115200);
  Serial.println("Serial jukebox.");
  help();
}

void loop() {
  // One character at a time; the line ending and spaces are not
  // commands.
  while (Serial.available() > 0) {
    char c = Serial.read();
    if (c != '\n' && c != '\r' && c != ' ') command(c);
  }

  if (!playing || millis() - noteAt < noteMs) return;

  const Tune &t = TUNES[tune];
  if (next >= t.count) {
    playing = false;
    next = 0;
    Serial.print("End of ");
    Serial.println(t.name);
    return;
  }
  Note n = t.notes[next++];
  noteAt += noteMs;
  noteMs = (unsigned long)n.eighths * eighthMs;
  if (n.key != REST) {
    tone(BUZZER, hz(n.key + shift), noteMs * SOUND_PCT / 100);
  }
}
