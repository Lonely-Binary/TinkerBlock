/*
  A colour DJ                         TinkerBlock UNO kit, /manuals/tkbu

  Each press of the TK04 button throws a new random colour onto the
  TK33 WS2812 LED bar, and the TK07 knob sets how bright it is. The
  random numbers are seeded from the moment of the first press, so the
  colours are not the same every time the board starts.

  Wiring, on the TinkerBlock UNO shield:
    TK04 push button           in the D6/D7 socket, so it is on D7
    TK33 WS2812 LED bar        in the D4/D5 socket, so it is on D5
    TK07 disc potentiometer    in the D9/A0 socket, so it is on A0
  A module is on the second pin printed beside its socket.

  Arduino IDE
    Tools > Board: Arduino Uno
    Tools > Port:  the CH340 port
    Library: Adafruit NeoPixel by Adafruit, 1.15.5, from
             Sketch > Include Library > Manage Libraries.
    Serial Monitor at 115200.
*/

#include <Adafruit_NeoPixel.h>

const int BUTTON_PIN = 7;  // TK04 SIGNAL: HIGH while pressed
const int DATA_PIN = 5;    // TK33 DATA
const int KNOB_PIN = A0;   // TK07 SIGNAL
const int LEDS = 5;

const unsigned long DEBOUNCE_MS = 20;   // the TK04's book
const uint16_t MIN_STEP = 65536 / 6;    // a sixth of the wheel

Adafruit_NeoPixel bar(LEDS, DATA_PIN, NEO_GRB + NEO_KHZ800);

bool seeded = false;
uint16_t hue = 0;          // 0 to 65535: once round the colour wheel
int level = 0;             // the brightness last shown, 0 to 255

bool stable = LOW;         // the button, once it has held still
bool lastRaw = LOW;
unsigned long lastChange = 0;

void show() {
  // Saturation 255: always a full colour, never a grey or white.
  uint32_t c = bar.ColorHSV(hue, 255, level);
  bar.fill(bar.gamma32(c));
  bar.show();
}

void newColour() {
  if (!seeded) {
    // micros() counts in 4 us steps, and nobody presses a button to
    // within 4 us of the same moment twice.
    randomSeed(micros());
    seeded = true;
  }
  // A new hue at least a sixth of the wheel from the last one, so
  // every press visibly changes the colour.
  uint16_t step = MIN_STEP + random(65536L - 2L * MIN_STEP);
  hue += step;             // wraps round the wheel by itself
  Serial.print("hue ");
  Serial.println(hue);
}

void setup() {
  Serial.begin(115200);
  pinMode(BUTTON_PIN, INPUT); // the TK04 has its own pull-down
  bar.begin();
  level = analogRead(KNOB_PIN) / 4;
  show();                  // red, at the knob's brightness
}

void loop() {
  // Believe the button only once it has held still for 20 ms.
  bool raw = digitalRead(BUTTON_PIN);
  if (raw != lastRaw) {
    lastRaw = raw;
    lastChange = millis();
  }
  if (millis() - lastChange >= DEBOUNCE_MS && raw != stable) {
    stable = raw;
    if (stable == HIGH) {   // pressed, not released
      newColour();
      show();
    }
  }

  // The knob: show again only when the brightness has changed.
  int now = analogRead(KNOB_PIN) / 4;
  if (abs(now - level) > 1) {
    level = now;
    show();
  }
}
