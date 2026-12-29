/*
  GPS - position and time                               TK110 / /p/tk110

  Wiring. Count from the square pad on the TinkerBlock board, parts
  up, header at the bottom:

    GND -> GND
    VCC -> 3V3 on an ESP32 or ESP32-S3, 5V on an Uno
    RX  -> GPIO 17 on an ESP32 or ESP32-S3.
           On an Uno: leave it unwired. An Uno's pins are 5 V, and
           the module's RX must stay under 3.5 V.
    TX  -> GPIO 18 on an ESP32-S3, GPIO 16 on an ESP32, D4 on an Uno

  The antenna: plug an active GPS antenna into the small round
  socket, and put the antenna where it sees the sky.

  Arduino IDE
    Tools > Board                 your board, e.g. ESP32S3 Dev Module
    Tools > Port                  the one that appears when you plug in
    Tools > USB CDC On Boot       Enabled   (ESP32-S3 only)
    Serial Monitor                115200 baud
    Library Manager               TinyGPSPlus by Mikal Hart
*/

#include <TinyGPSPlus.h>

// The GPS talks at 9600 baud out of the box.
const long GPS_BAUD = 9600;

// How often to print a line.
const unsigned long REPORT_MS = 2000;

#if defined(ARDUINO_ARCH_ESP32)
  // The pin the block's TX is wired to, and the pin its RX is wired to.
  // ESP32-S3: 18 and 17. ESP32: 16 and 17.
  #if CONFIG_IDF_TARGET_ESP32S3
    const int GPS_RX_PIN = 18;
  #else
    const int GPS_RX_PIN = 16;
  #endif
  const int GPS_TX_PIN = 17;
  HardwareSerial gps(1);
#else
  // An Uno: D4 listens to the block's TX. D3 is the sending pin
  // SoftwareSerial asks for: leave it unwired.
  #include <SoftwareSerial.h>
  const int GPS_RX_PIN = 4;
  const int GPS_TX_PIN = 3;
  SoftwareSerial gps(GPS_RX_PIN, GPS_TX_PIN);
#endif

TinyGPSPlus parser;
unsigned long lastReportMs = 0;

void printTwo(int n) {
  if (n < 10) Serial.print('0');
  Serial.print(n);
}

void setup() {
  Serial.begin(115200);
#if defined(ARDUINO_ARCH_ESP32)
  gps.begin(GPS_BAUD, SERIAL_8N1, GPS_RX_PIN, GPS_TX_PIN);
#else
  gps.begin(GPS_BAUD);
#endif
  Serial.println("TK110 GPS: position and time");
}

void loop() {
  // Feed the parser every character. It checks each sentence's
  // checksum and keeps the newest values.
  while (gps.available()) {
    parser.encode(gps.read());
  }

  unsigned long now = millis();
  if (now - lastReportMs < REPORT_MS) return;
  lastReportMs = now;

  if (parser.charsProcessed() < 10) {
    Serial.println("nothing from the GPS: check VCC, GND and TX");
    return;
  }

  if (!parser.location.isValid()) {
    // Sentences are arriving but they hold no position yet.
    Serial.print("no fix yet, satellites in use: ");
    int sats = 0;
    if (parser.satellites.isValid()) sats = parser.satellites.value();
    Serial.println(sats);
    return;
  }

  // Decimal degrees: north and east positive, south and west negative.
  Serial.print(parser.location.lat(), 6);
  Serial.print(", ");
  Serial.print(parser.location.lng(), 6);

  Serial.print("  alt ");
  Serial.print(parser.altitude.meters(), 1);
  Serial.print(" m  sats ");
  Serial.print(parser.satellites.value());

  // The time is UTC, not your local time.
  if (parser.date.isValid() && parser.time.isValid()) {
    Serial.print("  ");
    Serial.print(parser.date.year());
    Serial.print('-');
    printTwo(parser.date.month());
    Serial.print('-');
    printTwo(parser.date.day());
    Serial.print(' ');
    printTwo(parser.time.hour());
    Serial.print(':');
    printTwo(parser.time.minute());
    Serial.print(':');
    printTwo(parser.time.second());
    Serial.print(" UTC");
  }
  Serial.println();
}
