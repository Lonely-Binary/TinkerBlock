// Morse_Key.ino: the push button is a Morse key. The XL LED and
// the active buzzer follow it, and the sketch times every press
// and every silence and prints the letters to the Serial Monitor.
//
// Wiring, on the TinkerBlock UNO shield:
//   TK04 push button in the D6/D7 socket, so it is on D7
//   TK01 XL LED in the D2/D3 socket, so it is on D3
//   TK36 active buzzer in the D10/D11 socket, so it is on D11
// Tools > Board: Arduino Uno
// Tools > Port: the CH340 port
// Serial Monitor: 115200 baud
// No library.
//
// Timing in dots, ITU-R M.1677-1: a dash is 3 dots; the gap
// inside a letter 1, between letters 3, between words 7. The
// sketch decides at the midpoints: under 2 dots is a dot, a
// silence of 2 dots ends the letter, of 5 dots the word.

const byte KEY = 7;
const byte LED = 3;
const byte BUZZER = 11;

const unsigned long DOT_MS = 120;            // 10 words a minute
const unsigned long DASH_FROM = 2 * DOT_MS;
const unsigned long LETTER_FROM = 2 * DOT_MS;
const unsigned long WORD_FROM = 5 * DOT_MS;
const unsigned long DEBOUNCE_MS = 20;

const char LETTERS[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ1234567890";
const char *const CODES[] = {
  ".-", "-...", "-.-.", "-..", ".", "..-.", "--.", "....", "..",
  ".---", "-.-", ".-..", "--", "-.", "---", ".--.", "--.-", ".-.",
  "...", "-", "..-", "...-", ".--", "-..-", "-.--", "--..",
  ".----", "..---", "...--", "....-", ".....",
  "-....", "--...", "---..", "----.", "-----"
};
const byte CODE_COUNT = sizeof(CODES) / sizeof(CODES[0]);

char signs[8];               // the dots and dashes of this letter
byte count = 0;
bool wordOpen = false;       // a letter was sent since the last space

bool raw = LOW;              // what the pin read last
unsigned long rawAt = 0;     // when that reading began
bool down = false;           // the key, debounced
unsigned long edgeAt = 0;    // when the key last went down or up

char decode() {
  signs[count] = '\0';
  for (byte i = 0; i < CODE_COUNT; i++) {
    if (strcmp(signs, CODES[i]) == 0) return LETTERS[i];
  }
  return '?';
}

void setup() {
  pinMode(LED, OUTPUT);
  pinMode(BUZZER, OUTPUT);
  digitalWrite(BUZZER, LOW);   // the TK36 has no pull-down
  pinMode(KEY, INPUT);         // the TK04 has its own pull-down
  Serial.begin(115200);
  Serial.println("Key away. Dot 120 ms, dash 360 ms.");
}

void loop() {
  unsigned long now = millis();

  // Debounce: accept a new level once it has lasted 20 ms, and
  // date the edge from when it began.
  bool reading = digitalRead(KEY);
  if (reading != raw) {
    raw = reading;
    rawAt = now;
  }
  if (raw != down && now - rawAt >= DEBOUNCE_MS) {
    unsigned long lasted = rawAt - edgeAt;
    edgeAt = rawAt;
    down = raw;
    digitalWrite(LED, down);
    digitalWrite(BUZZER, down);

    if (!down && count < sizeof(signs) - 1) {
      signs[count++] = lasted < DASH_FROM ? '.' : '-';
    }
  }

  // While the key is up, the silence decides.
  if (!down) {
    unsigned long quiet = now - edgeAt;
    if (count > 0 && quiet >= LETTER_FROM) {
      Serial.print(decode());
      count = 0;
      wordOpen = true;
    }
    if (wordOpen && quiet >= WORD_FROM) {
      Serial.print(' ');
      wordOpen = false;
    }
  }
}
