/*
  A temperature alarm                 TinkerBlock UNO kit, /manuals/tkbu

  The TK12 NTC thermistor is read in degrees Celsius. At 28 C or
  above the TK36 active buzzer beeps once a second; it stops only when
  the reading falls below 27 C. The one-degree gap is what stops it
  stuttering when the temperature sits on the line.

  Wiring, on the TinkerBlock UNO shield:
    TK12 NTC thermistor    in the A2/A3 socket, so it is on A3
    TK36 active buzzer     in the D10/D11 socket, so it is on D11
  A module is on the second pin printed beside its socket.

  Arduino IDE
    Tools > Board: Arduino Uno
    Tools > Port:  the CH340 port
    No library needed. Serial Monitor at 115200.
*/

#include <math.h>

const int SENSOR_PIN = A3;   // TK12 SIGNAL
const int BUZZER_PIN = 11;   // TK36 SIGNAL: HIGH sounds it

const float ALARM_C = 28.0;  // on at or above this
const float HYST_C = 1.0;    // off only below ALARM_C - HYST_C

const unsigned long BEEP_MS = 150;     // sound this long
const unsigned long PERIOD_MS = 1000;  // once in this long
const unsigned long READ_MS = 250;     // a new reading this often

// The TK12's own constants: its book, "Counts to degrees".
const int SAMPLES = 32;
const float R_FIXED = 10000.0;  // the 10 kOhm from VCC to SIGNAL
const float R25 = 10000.0;      // the thermistor at 25 C: "103"
const float B = 3950.0;         // its B value: "3950"
const float T0 = 298.15;        // 25 C in kelvin

bool alarmOn = false;
float lastC = NAN;
unsigned long lastRead = 0;
unsigned long alarmStart = 0;

// The thermistor's resistance from an average of 32 readings, or NAN
// if SIGNAL sits at either end (a cable out, or the wrong socket).
float thermistorOhms() {
  float sum = 0;
  for (int i = 0; i < SAMPLES; i++) sum += analogRead(SENSOR_PIN);
  float n = sum / SAMPLES;
  if (n <= 0 || n >= 1023) return NAN;
  return R_FIXED * n / (1023.0 - n);
}

float celsius(float ohms) {
  float invT = 1.0 / T0 + log(ohms / R25) / B;
  return 1.0 / invT - 273.15;
}

void setup() {
  // No pull-down on the TK36: drive it LOW before anything else.
  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);
  Serial.begin(115200);
}

void loop() {
  unsigned long now = millis();

  if (now - lastRead >= READ_MS) {
    lastRead = now;
    float r = thermistorOhms();
    if (isnan(r)) {
      Serial.println("No reading: is the TK12 in the A2/A3 socket?");
      alarmOn = false;
    } else {
      lastC = celsius(r);
      if (!alarmOn && lastC >= ALARM_C) {
        alarmOn = true;
        alarmStart = now;  // the first beep starts now
      }
      if (alarmOn && lastC < ALARM_C - HYST_C) alarmOn = false;
      Serial.print(lastC, 1);
      Serial.println(alarmOn ? " C  ALARM" : " C");
    }
  }

  // While the alarm is on: BEEP_MS of sound at the top of each second.
  bool beep = alarmOn && (now - alarmStart) % PERIOD_MS < BEEP_MS;
  digitalWrite(BUZZER_PIN, beep ? HIGH : LOW);
}
