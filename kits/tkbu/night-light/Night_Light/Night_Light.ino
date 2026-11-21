/*
  A night light                       TinkerBlock UNO kit, /manuals/tkbu

  The TK01 XL LED comes on when the TK20 ambient light sensor reads
  darker than a line, and goes off only when it reads well above it.
  The TK07 knob sets the line, so it can be set in the room it is in.
  The gap between the two lines is what stops a flicker at dusk.

  Wiring, on the TinkerBlock UNO shield:
    TK07 disc potentiometer      in the D9/A0 socket, so it is on A0
    TK20 ambient light sensor    in the A0/A1 socket, so it is on A1
    TK01 XL LED                  in the D2/D3 socket, so it is on D3
  A module is on the second pin printed beside its socket. Point the
  LED away from the light sensor.

  Arduino IDE
    Tools > Board: Arduino Uno
    Tools > Port:  the CH340 port
    No library needed. Serial Monitor at 115200.
*/

const int KNOB_PIN = A0;    // TK07 SIGNAL
const int LIGHT_PIN = A1;   // TK20 SIGNAL: higher is brighter
const int LED_PIN = 3;      // TK01 SIGNAL

const unsigned long AVERAGE_MS = 50;  // 5 mains cycles at 100 Hz
const int GAP_MIN = 5;                // counts, for a line near 0

bool lampOn = false;

// Everything read in 50 ms, averaged: a lamp's 100 or 120 Hz ripple
// cancels out over whole cycles.
int lightLevel() {
  unsigned long sum = 0;
  unsigned int count = 0;
  unsigned long start = millis();
  while (millis() - start < AVERAGE_MS) {
    sum += analogRead(LIGHT_PIN);
    count++;
  }
  return sum / count;
}

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
}

void loop() {
  int light = lightLevel();

  // The knob sets the on line: 0 to 255 counts of light.
  int onLine = analogRead(KNOB_PIN) / 4;
  // Off only half as bright again, and at least 5 counts above.
  int offLine = onLine + max(onLine / 2, GAP_MIN);

  if (!lampOn && light < onLine) lampOn = true;
  if (lampOn && light > offLine) lampOn = false;
  digitalWrite(LED_PIN, lampOn ? HIGH : LOW);

  Serial.print("light ");
  Serial.print(light);
  Serial.print("  on below ");
  Serial.print(onLine);
  Serial.print("  off above ");
  Serial.print(offLine);
  Serial.println(lampOn ? "  ON" : "");
  delay(200);
}
