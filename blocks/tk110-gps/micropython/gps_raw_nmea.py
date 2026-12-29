"""
  GPS - the raw sentences, MicroPython                  TK110 / /p/tk110

  Wiring. Count from the square pad on the TinkerBlock board, parts
  up, header at the bottom:

    GND -> GND
    VCC -> 3V3
    RX  -> GPIO 17 on an ESP32 or ESP32-S3, GP4 on a Raspberry Pi Pico
    TX  -> GPIO 18 on an ESP32-S3, GPIO 16 on an ESP32,
           GP5 on a Raspberry Pi Pico

  TX is the block talking and RX is the block listening, so TX goes
  to the pin your board receives on.

  The antenna: plug an active GPS antenna into the small round
  socket, and put the antenna where it sees the sky.

  Thonny
    Run > Configure interpreter   MicroPython (ESP32) or
                                  MicroPython (Raspberry Pi Pico)
    Save it to the board as main.py to run it on every power-up.
    Nothing to install: machine and time are built in.
"""

from machine import UART, Pin
import time

# The pin the block's TX is wired to (the board receives on it), and
# the pin its RX is wired to (the board sends on it).
# ESP32-S3: 18 and 17. ESP32: 16 and 17. Pico: 5 and 4.
GPS_RX_PIN = 18
GPS_TX_PIN = 17

# The GPS talks at 9600 baud out of the box.
gps = UART(1, baudrate=9600, tx=Pin(GPS_TX_PIN), rx=Pin(GPS_RX_PIN))

print("TK110 GPS: every sentence the module sends, as it sends it")

last_line = time.ticks_ms()
while True:
    line = gps.readline()
    if line:
        last_line = time.ticks_ms()
        try:
            print(line.decode().strip())
        except UnicodeError:
            pass    # a damaged line: skip it, the next burst is a second away
    elif time.ticks_diff(time.ticks_ms(), last_line) > 5000:
        # The module sends a burst of sentences every second, fix or
        # no fix. Five seconds of silence means the wiring, not the sky.
        print("nothing from the GPS: check VCC, GND, and that TX goes to the receive pin")
        last_line = time.ticks_ms()
    time.sleep_ms(20)
