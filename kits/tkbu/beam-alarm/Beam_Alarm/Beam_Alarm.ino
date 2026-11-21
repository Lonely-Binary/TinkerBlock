/*
  An invisible beam alarm             TinkerBlock UNO kit, /manuals/tkbu

  The TK63 infrared transmitter shines steadily at the TK64 infrared
  receiver. Break the beam and the TK36 active buzzer sounds, and it
  keeps sounding for two seconds after the beam comes back, so a
  hand that passes quickly is still heard.

  At start-up the sketch learns the clear beam: the mean of 20
  readings. The beam is broken under half of that, and clear again
  only over three quarters of it: two lines, so a reading that
  hovers near one cannot chatter.

  Wiring, on the TinkerBlock UNO shield:
    TK63 IR transmitter  in an I2C socket, so it is on SCL, which
                         is A5 (the shield's 4.7 kOhm I2C pull-up
                         is on that line too; it does no harm here)
    TK64 IR receiver     in the A2/A3 socket, so it is on A3
                         (it takes the TK12 thermistor's place)
    TK36 active buzzer   in the D10/D11 socket, so it is on D11
  A module is on the second pin printed beside its socket.
  Stand the two blocks on edge, domes facing, a few cm apart.
  Plug no I2C module in beside the TK63: while A5 is not driven,
  its transistor's base holds SCL near 1.5 V, under a HIGH.

  Arduino IDE
    Tools > Board: Arduino Uno
    Tools > Port:  the CH340 port
    No library needed. Serial Monitor at 115200.
    Keep the beam clear for the first moment while it learns.
*/

const int TX_PIN = A5;       // TK63 SIGNAL: HIGH lights the beam
const int RX_PIN = A3;       // TK64 SIGNAL: more infrared, higher
const int BUZZER_PIN = 11;   // TK36 SIGNAL: HIGH sounds it

const float BREAK_FRAC = 0.5;   // under half the clear beam: broken
const float CLEAR_FRAC = 0.75;  // over three quarters: clear again
const unsigned long HOLD_MS = 2000;  // sound on after it clears
const unsigned long EVERY_MS = 5;
const int WEAK = 50;            // a clear beam under this is too weak

int clearBeam;
bool broken = false;
unsigned long lastBroken = 0;
unsigned long lastRead = 0;
unsigned long breaks = 0;

void setup() {
  Serial.begin(115200);
  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);
  pinMode(TX_PIN, OUTPUT);
  digitalWrite(TX_PIN, HIGH);   // the beam, on for good
  delay(10);

  long sum = 0;
  for (int i = 0; i < 20; i++) {
    sum += analogRead(RX_PIN);
    delay(EVERY_MS);
  }
  clearBeam = sum / 20;
  Serial.print(F("Clear beam "));
  Serial.print(clearBeam);
  Serial.print(F(": broken under "));
  Serial.println((int)(clearBeam * BREAK_FRAC));
  if (clearBeam < WEAK) {
    Serial.println(F("Too weak: face the domes at each other, "
                     "closer, and press reset."));
  }
}

void loop() {
  unsigned long now = millis();
  if (now - lastRead < EVERY_MS) return;
  lastRead = now;

  int r = analogRead(RX_PIN);
  if (!broken && r < clearBeam * BREAK_FRAC) {
    broken = true;
    breaks++;
    Serial.print(F("Beam broken ("));
    Serial.print(breaks);
    Serial.print(F("), reading "));
    Serial.println(r);
  } else if (broken && r > clearBeam * CLEAR_FRAC) {
    broken = false;
    Serial.println(F("Beam clear"));
  }
  if (broken) lastBroken = now;

  bool sound = broken || (breaks > 0 && now - lastBroken < HOLD_MS);
  digitalWrite(BUZZER_PIN, sound ? HIGH : LOW);
}
