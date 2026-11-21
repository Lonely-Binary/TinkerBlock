// Light_And_Music.ino: Korobeiniki, a 19th-century Russian folk
// song, on the passive buzzer, with the LED bar drawing every
// note: the higher the note, the taller and warmer the bar.
//
// Wiring, on the TinkerBlock UNO shield:
//   TK37 passive buzzer in the D8/D9 socket, so it is on D9
//   TK33 WS2812 LED bar in the D4/D5 socket, so it is on D5
// Tools > Board: Arduino Uno
// Tools > Port: the CH340 port
// Library Manager: "Adafruit NeoPixel" by Adafruit (1.15.5)
//
// tone() runs on Timer2's interrupt; bar.show() turns every
// interrupt off for about 150 us while it sends 120 bits. So the
// sketch calls show() only in the silences, never while a note
// sounds.

#include <Adafruit_NeoPixel.h>

const byte BUZZER = 9;
const byte DATA = 5;
const byte LEDS = 5;        // pixel 0 is the top LED

Adafruit_NeoPixel bar(LEDS, DATA, NEO_GRB + NEO_KHZ800);

// Note names in lower case: A5 and A6 are already pin names.
enum : byte {
  REST = 0, a5 = 81, b5 = 83, c6 = 84, d6 = 86,
  e6 = 88, f6 = 89, g6 = 91, a6 = 93
};

struct Note { byte key; byte eighths; };

// Korobeiniki, the first eight bars, moved up to A5..A6.
const Note SONG[] = {
  {e6,2},{b5,1},{c6,1},{d6,2},{c6,1},{b5,1},
  {a5,2},{a5,1},{c6,1},{e6,2},{d6,1},{c6,1},
  {b5,3},{c6,1},{d6,2},{e6,2},
  {c6,2},{a5,2},{a5,4},
  {d6,3},{f6,1},{a6,2},{g6,1},{f6,1},
  {e6,3},{c6,1},{e6,2},{d6,1},{c6,1},
  {b5,2},{b5,1},{c6,1},{d6,2},{e6,2},
  {c6,2},{a5,2},{a5,2},{REST,2}
};
const byte COUNT = sizeof(SONG) / sizeof(Note);

const unsigned int EIGHTH_MS = 150;
const byte SOUND_PCT = 90;

// One colour per height, bottom to top: blue to red.
const uint32_t LEVEL_RGB[5] = {
  0x2050FF, 0x00C8D0, 0x30E040, 0xFFC020, 0xFF3020
};

unsigned int hz(byte key) {
  return 440.0 * pow(2.0, (key - 69) / 12.0) + 0.5;
}

// Light the bottom `level` LEDs in that level's colour.
void draw(byte key) {
  bar.clear();
  if (key != REST) {
    byte level = map(key, a5, a6, 1, 5);
    for (byte i = 0; i < level; i++) {
      bar.setPixelColor(LEDS - 1 - i, LEVEL_RGB[level - 1]);
    }
  }
}

void setup() {
  pinMode(BUZZER, OUTPUT);
  digitalWrite(BUZZER, LOW);  // HIGH would hold the coil on
  bar.begin();
  bar.setBrightness(40);      // the TK33 book's: 30 mA at most
  bar.show();
}

void loop() {
  for (byte i = 0; i < COUNT; i++) {
    Note n = SONG[i];
    unsigned long ms = (unsigned long)n.eighths * EIGHTH_MS;
    unsigned long on = ms * SOUND_PCT / 100;

    draw(n.key);
    bar.show();               // silence: nothing for it to disturb
    if (n.key != REST) tone(BUZZER, hz(n.key));
    delay(on);                // the note sounds; no show() here
    noTone(BUZZER);           // stops Timer2, pin LOW

    bar.clear();
    bar.show();               // the gap: nothing is sounding
    delay(ms - on);
  }
  delay(1000);
}
