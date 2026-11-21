/*
  Count the presses, and step the LED up with each one.
                                          TinkerBlock UNO kit / tkbu

  Every debounced press adds one to a count, prints it, and sets
  the XL LED to the next of five brightness levels. The fifth
  press wraps back to dark.

  Wiring: the TinkerBlock UNO shield on the UNO R3.
    TK04 push button in the D6/D7 socket, so it is on D7.
    TK01 XL LED in the D2/D3 socket, so it is on D3 (a ~ pin).

  Arduino IDE
    Tools > Board: Arduino Uno
    Tools > Port:  the CH340 port (it vanishes when you unplug)
    Serial Monitor at 115200 baud. No library needed.
*/

const int BUTTON = 7;
const int LED = 3;
const unsigned long DEBOUNCE_MS = 20;
const byte LEVELS[] = {0, 8, 32, 96, 255};
const int STEPS = sizeof(LEVELS);

int reading = LOW;          // what the pin says now, bounce and all
int state = LOW;            // what the sketch has decided
unsigned long lastChange = 0;
unsigned long presses = 0;

void setup() {
  Serial.begin(115200);
  pinMode(BUTTON, INPUT);   // the TK04 has its own pull-down
  pinMode(LED, OUTPUT);
  Serial.println("presses: 0");
}

void loop() {
  unsigned long now = millis();
  int r = digitalRead(BUTTON);
  if (r != reading) {       // the pin moved: restart the clock
    reading = r;
    lastChange = now;
  }
  if (reading != state && now - lastChange >= DEBOUNCE_MS) {
    state = reading;        // held still long enough: believe it
    if (state == HIGH) {    // HIGH is pressed on the TK04
      presses++;
      analogWrite(LED, LEVELS[presses % STEPS]);
      Serial.print("presses: ");
      Serial.println(presses);
    }
  }
}
