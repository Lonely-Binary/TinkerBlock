"""
  GPS - position and time, MicroPython                  TK110 / /p/tk110

  Wiring. Count from the square pad on the TinkerBlock board, parts
  up, header at the bottom:

    GND -> GND
    VCC -> 3V3
    RX  -> GPIO 17 on an ESP32 or ESP32-S3, GP4 on a Raspberry Pi Pico
    TX  -> GPIO 18 on an ESP32-S3, GPIO 16 on an ESP32,
           GP5 on a Raspberry Pi Pico

  The antenna: plug an active GPS antenna into the small round
  socket, and put the antenna where it sees the sky.

  Thonny
    Run > Configure interpreter   MicroPython (ESP32) or
                                  MicroPython (Raspberry Pi Pico)
    Save it to the board as main.py to run it on every power-up.
    Nothing to install: the sentences are read by the code below.
"""

from machine import UART, Pin
import time

# The pin the block's TX is wired to (the board receives on it), and
# the pin its RX is wired to (the board sends on it).
# ESP32-S3: 18 and 17. ESP32: 16 and 17. Pico: 5 and 4.
GPS_RX_PIN = 18
GPS_TX_PIN = 17

# How often to print a line.
REPORT_MS = 2000

gps = UART(1, baudrate=9600, tx=Pin(GPS_TX_PIN), rx=Pin(GPS_RX_PIN))


def checksum_ok(line):
    """True when the two hex digits after * match the sentence."""
    if not line.startswith("$") or "*" not in line:
        return False
    body, _, tail = line[1:].partition("*")
    total = 0
    for ch in body:
        total ^= ord(ch)
    try:
        return total == int(tail[:2], 16)
    except ValueError:
        return False


def to_degrees(value, hemisphere):
    """ddmm.mmmm (or dddmm.mmmm) and N, S, E or W to decimal degrees."""
    dot = value.find(".")
    if dot < 3:
        return None
    degrees = int(value[:dot - 2])
    minutes = float(value[dot - 2:])
    result = degrees + minutes / 60
    if hemisphere in ("S", "W"):
        result = -result
    return result


fix = {"lat": None, "lon": None, "alt": None, "sats": 0,
       "date": "", "time": ""}
sentences = 0


def read_sentence(line):
    """Keep what a GGA or an RMC sentence says. The first two letters
    name the satellite system (GP, BD, GN for several), so only the
    last three are looked at."""
    global sentences
    if not checksum_ok(line):
        return
    sentences += 1
    f = line[1:line.index("*")].split(",")
    kind = f[0][2:]

    if kind == "GGA" and len(f) > 9:
        # f[6] is the fix quality: 0 means no position.
        fix["sats"] = int(f[7]) if f[7] else 0
        if f[6] not in ("", "0"):
            fix["lat"] = to_degrees(f[2], f[3])
            fix["lon"] = to_degrees(f[4], f[5])
            fix["alt"] = float(f[9]) if f[9] else None
        else:
            fix["lat"] = fix["lon"] = None

    elif kind == "RMC" and len(f) > 9:
        # f[1] is hhmmss.sss and f[9] is ddmmyy, both UTC.
        if len(f[1]) >= 6:
            fix["time"] = f[1][0:2] + ":" + f[1][2:4] + ":" + f[1][4:6]
        if len(f[9]) == 6:
            d = f[9]
            fix["date"] = "20" + d[4:6] + "-" + d[2:4] + "-" + d[0:2]


print("TK110 GPS: position and time")

last_report = time.ticks_ms()
while True:
    line = gps.readline()
    if line:
        try:
            read_sentence(line.decode().strip())
        except (UnicodeError, ValueError):
            pass    # a damaged line: the next burst is a second away

    if time.ticks_diff(time.ticks_ms(), last_report) >= REPORT_MS:
        last_report = time.ticks_ms()
        if sentences == 0:
            print("nothing from the GPS: check VCC, GND and TX")
        elif fix["lat"] is None:
            print("no fix yet, satellites in use:", fix["sats"])
        else:
            # The time is UTC, not your local time.
            print("{:.6f}, {:.6f}  alt {} m  sats {}  {} {} UTC".format(
                fix["lat"], fix["lon"], fix["alt"], fix["sats"],
                fix["date"], fix["time"]))
    time.sleep_ms(10)
