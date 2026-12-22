/*
 * Renewable Energy Monitoring System
 * ESP32 + voltage/current sensors + OLED + LEDs/buzzer + SD card logging
 *
 * Built for the KPR Institute of Engineering and Technology mini project.
 */
#include <Wire.h>
#include <SPI.h>
#include <SD.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// ---- Pin map ----
const int V_PIN = 34, I_PIN = 35, POT_V = 32, POT_I = 33;
const int RED = 25, YELLOW = 26, GREEN = 27, BUZZER = 14, SD_CS = 5;

// ---- Calibration ----
const float V_RATIO = 5.0;     // 0-25 V sensor module (check the divider on your module!)
const float I_SENS = 0.185;    // ACS712 5 A, volts per amp
const float I_DIVIDER = 1.0;   // change if a divider is used on the current sensor output

Adafruit_SSD1306 oled(128, 64, &Wire, -1);
float zeroVolt = 2.5;
bool sdReady = false;
unsigned long lastLog = 0;

// Average 100 samples and return volts
float readVolts(int pin) {
  long sum = 0;
  for (int i = 0; i < 100; i++) sum += analogReadMilliVolts(pin);
  return sum / 100000.0;
}

void setup() {
  Serial.begin(115200);
  pinMode(RED, OUTPUT);
  pinMode(YELLOW, OUTPUT);
  pinMode(GREEN, OUTPUT);
  pinMode(BUZZER, OUTPUT);

  if (!oled.begin(SSD1306_SWITCHCAPVCC, 0x3C))
    Serial.println("OLED not found");

  zeroVolt = readVolts(I_PIN) * I_DIVIDER;  // zero-current calibration, no load
  sdReady = SD.begin(SD_CS);
}

void loop() {
  float voltage = readVolts(V_PIN) * V_RATIO;
  float current = (readVolts(I_PIN) * I_DIVIDER - zeroVolt) / I_SENS;
  if (fabs(current) < 0.05) current = 0;
  float power = voltage * current;

  float lowV = analogRead(POT_V) * 15.0 / 4095;  // voltage limit
  float maxI = analogRead(POT_I) * 5.0 / 4095;   // current limit
  bool overI = current > maxI;
  bool underV = voltage < lowV;

  digitalWrite(RED, overI);
  digitalWrite(YELLOW, underV && !overI);
  digitalWrite(GREEN, !underV && !overI);
  digitalWrite(BUZZER, overI);  // active buzzer

  oled.clearDisplay();
  oled.setTextColor(SSD1306_WHITE);
  oled.setCursor(0, 0);
  oled.printf("Voltage: %.2f V\n", voltage);
  oled.printf("Current: %.2f A\n", current);
  oled.printf("Power : %.2f W\n", power);
  oled.println(overI ? "OVERCURRENT" : underV ? "LOW VOLTAGE" : "NORMAL");
  oled.display();

  if (sdReady && millis() - lastLog >= 5000) {
    lastLog = millis();
    File f = SD.open("/log.csv", FILE_APPEND);
    if (f) {
      f.printf("%lu,%.2f,%.2f,%.2f\n", lastLog / 1000, voltage, current, power);
      f.close();
    }
  }
  delay(500);
}
