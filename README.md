# Distance Meter

An Arduino distance meter. An HC-SR04 ultrasonic sensor measures how far away an object is, and the reading is shown on a small OLED screen.

## Parts

- Arduino Uno R4
- HC-SR04 ultrasonic sensor
- 0.96" SSD1306 OLED display (128×64, I2C)
- Jumper wires

## Wiring

| HC-SR04 | Uno R4 |
|---------|--------|
| VCC     | 5V     |
| GND     | GND    |
| TRIG    | D9     |
| ECHO    | D10    |

| OLED (I2C) | Uno R4                       |
|------------|------------------------------|
| VCC        | 5V (or 3.3V)                 |
| GND        | GND                          |
| SDA        | SDA (next to AREF, or A4)    |
| SCL        | SCL (next to AREF, or A5)    |

## Setup

1. In the Arduino IDE, open **Library Manager** and install **Adafruit SSD1306** and **Adafruit GFX Library**.
2. Open `distance_meter.ino`, select your board and port, and upload.
3. If the screen stays blank, change `OLED_ADDRESS` from `0x3C` to `0x3D`.

## How it works

Each update takes several readings and uses the median, which filters out stray echoes. The sensor is rated for about 2 cm to 400 cm, and readings outside that range are treated as out of range.
