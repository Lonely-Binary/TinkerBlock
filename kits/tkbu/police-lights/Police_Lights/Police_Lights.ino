/*
  Police lights                       TinkerBlock UNO kit, /manuals/tkbu

  The TK33 WS2812 LED bar flashes like a patrol car's light bar: the
  top two LEDs red twice, the bottom two blue twice, over and over.
  The pattern is a table of frames, and loop() never waits, so the
  sketch can do something else between frames.

  Wiring, on the TinkerBlock UNO shield:
    TK33 WS2812 LED bar    in the D4/D5 socket, so it is on D5
  A module is on the second pin printed beside its socket.

  Arduino IDE
    Tools > Board: Arduino Uno
    Tools > Port:  the CH340 port
    Library: Adafruit NeoPixel by Adafruit, 1.15.5, from
             Sketch > Include Library > Manage Libraries.
*/

#include <Adafruit_NeoPixel.h>

const int DATA_PIN = 5;    // TK33 DATA
const int LEDS = 5;
const int BRIGHTNESS = 80; // of 255

Adafruit_NeoPixel bar(LEDS, DATA_PIN, NEO_GRB + NEO_KHZ800);

// One frame: what each LED shows, top to bottom, and for how long.
// R red, B blue, W white, . dark.
struct Frame {
  const char *leds;
  unsigned int ms;
};

const Frame FRAMES[] = {
  { "RR...", 70 }, { ".....", 50 },   // red, twice
  { "RR...", 70 }, { ".....", 120 },
  { "...BB", 70 }, { ".....", 50 },   // blue, twice
  { "...BB", 70 }, { ".....", 120 },
};
const int FRAME_COUNT = sizeof(FRAMES) / sizeof(FRAMES[0]);

int frame = 0;
unsigned long frameStart = 0;

uint32_t colourOf(char c) {
  if (c == 'R') return bar.Color(255, 0, 0);
  if (c == 'B') return bar.Color(0, 0, 255);
  if (c == 'W') return bar.Color(255, 255, 255);
  return 0;
}

void showFrame(int f) {
  for (int i = 0; i < LEDS; i++) {
    bar.setPixelColor(i, colourOf(FRAMES[f].leds[i]));
  }
  bar.show();
}

void setup() {
  bar.begin();
  bar.setBrightness(BRIGHTNESS);
  showFrame(0);
  frameStart = millis();
}

void loop() {
  // Next frame only when this one has had its time.
  if (millis() - frameStart >= FRAMES[frame].ms) {
    frameStart += FRAMES[frame].ms;  // keeps the rhythm exact
    frame = (frame + 1) % FRAME_COUNT;
    showFrame(frame);
  }
  // Anything else the sketch does goes here, and must not wait.
}
