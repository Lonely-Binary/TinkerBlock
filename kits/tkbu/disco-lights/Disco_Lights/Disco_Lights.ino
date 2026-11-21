/*
  Disco lights                        TinkerBlock UNO kit, /manuals/tkbu

  The TK27 microphone drives the TK33 WS2812 bar, two ways. The TK04
  button switches between them.

  VU meter: one LED for each doubling of the loudness above the quiet
  room (40, 80, 160, 320, 640 mV of swing), green to red, rising from
  LED5 to LED1. The bar falls back one LED every 80 ms, so it reads
  as a level rather than a flicker.

  Beat flash: the whole bar flashes a new colour when a 30 ms window
  swings twice the running average, then waits 150 ms before it can
  flash again.

  Loudness is the swing: the highest minus the lowest reading over
  one window, less the swing the quiet room had at start-up.

  Wiring, on the TinkerBlock UNO shield:
    TK27 microphone    in the D9/A0 socket, so it is on A0
                       (it takes the TK07 knob's place)
    TK33 WS2812 bar    in the D4/D5 socket, so it is on D5
    TK04 push button   in the D6/D7 socket, so it is on D7
    TK36 buzzer        may stay in the D10/D11 socket: D11 is
                       held LOW, so it stays silent
  A module is on the second pin printed beside its socket.

  Arduino IDE
    Tools > Board: Arduino Uno
    Tools > Port:  the CH340 port
    Library: Adafruit NeoPixel (1.15.5), from the Library Manager.
    Serial Monitor at 115200. Keep quiet for the first second.
*/

#include <Adafruit_NeoPixel.h>

const int MIC_PIN = A0;     // TK27 SIGNAL
const int BAR_PIN = 5;      // TK33 DATA
const int BUTTON_PIN = 7;   // TK04 SIGNAL: HIGH while pressed
const int BUZZER_PIN = 11;  // TK36, if plugged in: kept quiet
const int LEDS = 5;

const float MV_PER_COUNT = 5000.0 / 1024;
const unsigned long WINDOW_MS = 30;
const unsigned long LEARN_MS = 1000;
const float STEP_MV[LEDS] = { 40, 80, 160, 320, 640 };
const unsigned long FALL_MS = 80;     // the meter falls this slowly
const float BEAT_RATIO = 2.0;         // a beat: twice the average
const float BEAT_FLOOR_MV = 100;      // and at least this loud
const unsigned long BEAT_GAP_MS = 150;
const unsigned long FLASH_MS = 60;

Adafruit_NeoPixel bar(LEDS, BAR_PIN, NEO_GRB + NEO_KHZ800);

// LED5 (bottom) to LED1 (top): green, green, yellow, orange, red.
const uint32_t METER[LEDS] = {
  0x00FF00, 0x00FF00, 0xFFC000, 0xFF6000, 0xFF0000
};
const uint32_t FLASH[] = {
  0xFF0040, 0x00FFFF, 0xFFFF00, 0x8000FF, 0x00FF40, 0xFFFFFF
};
const int FLASHES = sizeof(FLASH) / sizeof(FLASH[0]);

bool vuMode = true;
float quietMv;
int shown = 0;               // LEDs the meter shows now
unsigned long lastFall = 0;
float average = 0;           // running average loudness, beat mode
unsigned long lastBeat = 0;
int flashColour = 0;
bool lastButton = LOW;
unsigned long buttonChanged = 0;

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

void fill(uint32_t c) {
  for (int i = 0; i < LEDS; i++) bar.setPixelColor(i, c);
  bar.show();
}

// Pressed: a clean rising edge, 30 ms after the last change.
bool pressed() {
  bool b = digitalRead(BUTTON_PIN);
  if (b != lastButton && millis() - buttonChanged > 30) {
    lastButton = b;
    buttonChanged = millis();
    return b == HIGH;
  }
  return false;
}

void meter(float loud) {
  int lit = 0;
  while (lit < LEDS && loud >= STEP_MV[lit]) lit++;
  unsigned long now = millis();
  if (lit > shown) {
    shown = lit;                  // up at once
    lastFall = now;
  } else if (shown > 0 && now - lastFall >= FALL_MS) {
    shown--;                      // down one step at a time
    lastFall = now;
  }
  for (int i = 0; i < LEDS; i++) {
    // Pixel 0 is LED1, the top: the meter starts at pixel 4.
    bar.setPixelColor(LEDS - 1 - i, i < shown ? METER[i] : 0);
  }
  bar.show();
}

void beat(float loud) {
  unsigned long now = millis();
  if (loud > BEAT_RATIO * average && loud > BEAT_FLOOR_MV &&
      now - lastBeat >= BEAT_GAP_MS) {
    lastBeat = now;
    flashColour = (flashColour + 1) % FLASHES;
    fill(FLASH[flashColour]);
  } else if (now - lastBeat >= FLASH_MS) {
    fill(0);
  }
  average += (loud - average) / 8;  // about the last quarter second
}

void setup() {
  Serial.begin(115200);
  pinMode(BUTTON_PIN, INPUT);   // the TK04 has its own pull-down
  pinMode(BUZZER_PIN, OUTPUT);  // an input would float its base
  digitalWrite(BUZZER_PIN, LOW);
  bar.begin();
  bar.setBrightness(40);        // of 255: about 30 mA all white
  bar.show();

  Serial.println(F("Measuring the quiet room. Keep quiet..."));
  quietMv = 0;
  unsigned long start = millis();
  while (millis() - start < LEARN_MS) {
    float s = swingMv();
    if (s > quietMv) quietMv = s;
  }
  Serial.print(F("Quiet swing "));
  Serial.print(quietMv, 0);
  Serial.println(F(" mV. VU meter; press the button for beats."));
}

void loop() {
  if (pressed()) {
    vuMode = !vuMode;
    shown = 0;
    fill(0);
    Serial.println(vuMode ? F("VU meter") : F("Beat flash"));
  }
  float loud = swingMv() - quietMv;
  if (loud < 0) loud = 0;
  if (vuMode) meter(loud);
  else beat(loud);
}
