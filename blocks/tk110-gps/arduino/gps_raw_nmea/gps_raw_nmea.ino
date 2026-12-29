/*
  GPS - the raw sentences                               TK110 / /p/tk110

  Wiring. Count from the square pad on the TinkerBlock board, parts
  up, header at the bottom:

    GND -> GND
    VCC -> 3V3 on an ESP32 or ESP32-S3, 5V on an Uno
    RX  -> GPIO 17 on an ESP32 or ESP32-S3.
           On an Uno: leave it unwired. An Uno's pins are 5 V, and
           the module's RX must stay under 3.5 V.
    TX  -> GPIO 18 on an ESP32-S3, GPIO 16 on an ESP32, D4 on an Uno

  TX is the block talking and RX is the block listening, so TX goes
  to the pin your board receives on.

  The antenna: plug an active GPS antenna into the small round
  socket, and put the antenna where it sees the sky.

  Arduino IDE
    Tools > Board                 your board, e.g. ESP32S3 Dev Module
    Tools > Port                  the one that appears when you plug in
    Tools > USB CDC On Boot       Enabled   (ESP32-S3 only)
    Serial Monitor                115200 baud
    No library needed.
*/

// The GPS talks at 9600 baud out of the box.
const long GPS_BAUD = 9600;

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
  // An Uno has one hardware serial port and USB is using it, so the
  // GPS gets a software one. D4 listens to the block's TX. D3 is the
  // sending pin SoftwareSerial asks for: leave it unwired.
  #include <SoftwareSerial.h>
  const int GPS_RX_PIN = 4;
  const int GPS_TX_PIN = 3;
  SoftwareSerial gps(GPS_RX_PIN, GPS_TX_PIN);
#endif

unsigned long lastByteMs = 0;
unsigned long lastHintMs = 0;

void setup() {
  Serial.begin(115200);
#if defined(ARDUINO_ARCH_ESP32)
  gps.begin(GPS_BAUD, SERIAL_8N1, GPS_RX_PIN, GPS_TX_PIN);
#else
  gps.begin(GPS_BAUD);
#endif
  Serial.println("TK110 GPS: every sentence the module sends, as it sends it");
}

void loop() {
  // Pass every character from the GPS straight to the Serial Monitor.
  while (gps.available()) {
    Serial.write(gps.read());
    lastByteMs = millis();
  }

  // The module sends a burst of sentences every second, fix or no fix.
  // Five seconds of silence means the wiring, not the sky.
  unsigned long now = millis();
  if (now - lastByteMs > 5000 && now - lastHintMs > 5000) {
    Serial.println("nothing from the GPS: check VCC, GND, and that TX goes to the receive pin");
    lastHintMs = now;
  }
}
