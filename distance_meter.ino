/*
  Distance meter: Arduino Uno R4 + HC-SR04 ultrasonic sensor + 0.96" SSD1306 OLED (128x64, I2C)

  Wiring
  ------
  HC-SR04          Uno R4
    VCC     ->     5V
    GND     ->     GND
    TRIG    ->     D9
    ECHO    ->     D10

  OLED (I2C)       Uno R4
    VCC     ->     5V (or 3.3V, most modules accept both)
    GND     ->     GND
    SDA     ->     SDA (the pin next to AREF, or A4)
    SCL     ->     SCL (the pin next to AREF, or A5)

  Libraries (Arduino IDE -> Library Manager)
    - Adafruit SSD1306
    - Adafruit GFX Library
*/

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// ---------- Pins ----------
const uint8_t TRIG_PIN = 9;
const uint8_t ECHO_PIN = 10;

// ---------- OLED ----------
const uint8_t SCREEN_WIDTH  = 128;
const uint8_t SCREEN_HEIGHT = 64;
const uint8_t OLED_ADDRESS  = 0x3C;   // try 0x3D if the screen stays blank
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

// ---------- Measurement settings ----------
const float MAX_RANGE_CM = 400.0;     // HC-SR04 is rated for ~2 cm to 400 cm
const float MIN_RANGE_CM = 2.0;
const uint8_t SAMPLES    = 5;         // readings per update (median filter)
const unsigned long UPDATE_MS = 100;

// Measure once. Returns distance in cm, or -1 if no echo / out of range.
float readDistanceOnce() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  // Timeout ~ time for sound to travel MAX_RANGE_CM there and back (~23.5 ms)
  unsigned long duration = pulseIn(ECHO_PIN, HIGH, 25000UL);
  if (duration == 0) return -1;

  float cm = duration * 0.0343f / 2.0f;  // speed of sound ~343 m/s
  if (cm < MIN_RANGE_CM || cm > MAX_RANGE_CM) return -1;
  return cm;
}

// Take several readings and return the median (ignores invalid ones).
float readDistance() {
  float vals[SAMPLES];
  uint8_t n = 0;
  for (uint8_t i = 0; i < SAMPLES; i++) {
    float d = readDistanceOnce();
    if (d > 0) vals[n++] = d;
    delay(10);
  }
  if (n == 0) return -1;

  // insertion sort, then pick the middle
  for (uint8_t i = 1; i < n; i++) {
    float key = vals[i];
    int8_t j = i - 1;
    while (j >= 0 && vals[j] > key) {
      vals[j + 1] = vals[j];
      j--;
    }
    vals[j + 1] = key;
  }
  return vals[n / 2];
}

void drawScreen(float cm) {
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);

  // Title
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.print(F("DISTANCE"));

  if (cm < 0) {
    display.setTextSize(2);
    display.setCursor(0, 24);
    display.print(F("Out of"));
    display.setCursor(0, 44);
    display.print(F("range"));
  } else {
    // Big centimetre value
    display.setTextSize(3);
    display.setCursor(0, 16);
    display.print(cm, 1);
    display.setTextSize(2);
    display.print(F(" cm"));

    // Inches underneath
    display.setTextSize(1);
    display.setCursor(0, 44);
    display.print(cm / 2.54f, 1);
    display.print(F(" in"));

    // Bar graph (full width = 200 cm)
    const float BAR_FULL_CM = 200.0;
    int w = (int)(min(cm, BAR_FULL_CM) / BAR_FULL_CM * (SCREEN_WIDTH - 2));
    display.drawRect(0, 54, SCREEN_WIDTH, 10, SSD1306_WHITE);
    display.fillRect(1, 55, w, 8, SSD1306_WHITE);
  }

  display.display();
}

void setup() {
  Serial.begin(115200);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  digitalWrite(TRIG_PIN, LOW);

  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDRESS)) {
    Serial.println(F("SSD1306 not found. Check wiring / I2C address."));
    while (true) { delay(1000); }
  }

  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(2);
  display.setCursor(10, 24);
  display.print(F("Starting.."));
  display.display();
  delay(800);
}

void loop() {
  float cm = readDistance();

  if (cm < 0) Serial.println(F("Out of range"));
  else        { Serial.print(cm, 1); Serial.println(F(" cm")); }

  drawScreen(cm);
  delay(UPDATE_MS);
}
