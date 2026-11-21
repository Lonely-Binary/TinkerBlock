/*
  The first colours                   TinkerBlock UNO kit, /manuals/tkbu

  The TK33 WS2812 LED bar shows red, green, blue and white for a
  second each, then a rainbow that turns for five seconds, and starts
  again. The Serial Monitor names what the bar should be showing.

  Wiring, on the TinkerBlock UNO shield:
    TK33 WS2812 LED bar    in the D4/D5 socket, so it is on D5
  A module is on the second pin printed beside its socket.

  Arduino IDE
    Tools > Board: Arduino Uno
    Tools > Port:  the CH340 port
    Library: Adafruit NeoPixel by Adafruit, 1.15.5, from
             Sketch > Include Library > Manage Libraries.
    Serial Monitor at 115200.
*/

#include <Adafruit_NeoPixel.h>

const int DATA_PIN = 5;    // TK33 DATA
const int LEDS = 5;        // five on the bar, and nothing after them

// Out of 255. At 40, all five white draw about 30 mA; at 255,
// about 182 mA (the TK33's book, "What five LEDs draw").
const int BRIGHTNESS = 40;

// NEO_GRB: these LEDs read green first. NEO_KHZ800: 800 kbit/s.
Adafruit_NeoPixel bar(LEDS, DATA_PIN, NEO_GRB + NEO_KHZ800);

const uint32_t COLOUR[] = { 0xFF0000, 0x00FF00, 0x0000FF, 0xFFFFFF };
const char *NAME[] = { "red", "green", "blue", "white" };

void setup() {
  Serial.begin(115200);
  bar.begin();
  bar.setBrightness(BRIGHTNESS);
  bar.show();               // a dark frame clears power-up junk
}

void loop() {
  for (int c = 0; c < 4; c++) {
    bar.fill(COLOUR[c]);    // every LED the same colour
    bar.show();             // nothing changes until show()
    Serial.print("all five ");
    Serial.println(NAME[c]);
    delay(1000);
  }

  Serial.println("rainbow");
  unsigned long start = millis();
  while (millis() - start < 5000) {
    // The hue of LED1 moves round the colour wheel; the rest follow.
    // 65536 is once round the wheel.
    uint16_t hue = (millis() - start) * 26;
    bar.rainbow(hue, 1, 255, 255, true);
    bar.show();
    delay(20);
  }
}
