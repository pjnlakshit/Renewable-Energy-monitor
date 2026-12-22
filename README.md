# Renewable Energy Monitoring System

An embedded monitoring prototype built around an ESP32. It measures voltage and current from a renewable source, calculates power, shows readings on an OLED, signals status with LEDs and a buzzer, and logs data to an SD card.

Built as a mini project at KPR Institute of Engineering and Technology (Autonomous), Department of Electronics and Communication Engineering. Demonstrated at Fusion Hackathon 2026.

## Team
- Navin S
- Yogesh S
- Karthikeyan T
- Suraj Kumar Shah
- Lakshith P.J.N

## Features
- Voltage, current and power measurement with averaged samples (100 per reading)
- Zero-current calibration of the current sensor at startup
- OLED display of readings and system state
- Red / yellow / green LEDs and buzzer for OVERCURRENT, LOW VOLTAGE and NORMAL states
- Two potentiometers set the voltage and current limits without reprogramming
- CSV logging to the SD card every 5 seconds (`/log.csv`)

## Hardware
| Component | Purpose |
|---|---|
| ESP32 | Main controller |
| Voltage sensor module | Scales source voltage down for the ADC |
| ACS712 (5 A) current sensor | Measures load current |
| SSD1306 OLED (128x64, I2C) | Local display |
| SD card module (SPI) | Data logging |
| Red, yellow, green LEDs + resistors | Status indication |
| Active buzzer | Audible alert |
| 2 potentiometers | Adjustable limits |
| Li-ion battery pack | Power |

## Pin map
| Signal | ESP32 pin |
|---|---|
| Voltage sensor | GPIO 34 |
| Current sensor | GPIO 35 |
| Potentiometer (voltage limit) | GPIO 32 |
| Potentiometer (current limit) | GPIO 33 |
| Red LED | GPIO 25 |
| Yellow LED | GPIO 26 |
| Green LED | GPIO 27 |
| Buzzer | GPIO 14 |
| SD card CS | GPIO 5 |

OLED uses I2C at address 0x3C (SDA/SCL default pins for the ESP32).

## Software setup
1. Install the Arduino IDE and add the ESP32 board package (Boards Manager: "esp32" by Espressif).
2. Install these libraries from the Library Manager:
   - Adafruit GFX Library
   - Adafruit SSD1306
3. Open `src/renewable_energy_monitor/renewable_energy_monitor.ino`.
4. Select your ESP32 board and port, then upload.
5. Open the Serial Monitor at 115200 baud.

## Important notes before connecting a real source
- **ESP32 ADC inputs must not exceed 3.3 V.** Check that your voltage sensor output stays under 3.3 V at full scale. The `V_RATIO` value must match your module's divider ratio.
- Only connect low-voltage, small-current sources while using the breadboard. It is not suitable for permanent outdoor use.
- Recalibrate `I_SENS` and `zeroVolt` for your specific current sensor.

## Formulas
- Voltage: `V = measured_voltage × V_RATIO`
- Current: `I = (measured_voltage − zero_voltage) / I_SENS`
- Power: `P = V × I`

## Future work
- Wi-Fi remote monitoring using the ESP32's built-in radio
- Mobile or web dashboard
- Cloud storage
- Graphical trends
- Energy (kWh) calculation
- Improved calibration and tested alert thresholds

## License
Add a license before publishing (MIT is a common choice for student projects).
