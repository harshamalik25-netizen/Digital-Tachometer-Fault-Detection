# Components List

## 1. Hardware Components

| S.No | Component | Purpose |
|---|---|---|
| 1 | ESP8266 NodeMCU | Main microcontroller for sensor data processing and Wi-Fi communication |
| 2 | A3144 Hall Effect Sensor | Measures motor RPM by detecting magnetic pulses |
| 3 | DS18B20 Temperature Sensor | Measures motor temperature |
| 4 | MPU6050 Accelerometer | Measures motor vibration and acceleration |
| 5 | 16×2 I2C LCD Display | Displays motor parameters and health status |
| 6 | DC Motor | Motor used for monitoring and testing |
| 7 | Permanent Magnet | Generates magnetic pulses for RPM measurement |
| 8 | External Power Supply | Provides power to the motor |
| 9 | Jumper Wires | Provides electrical connections between components |
| 10 | 4.7kΩ Resistor | Pull-up resistor for the DS18B20 data line |

## 2. Software Requirements

- Arduino IDE
- Embedded C/C++
- ESP8266 Wi-Fi
- HTML
- CSS
- JavaScript

## 3. Required Libraries

- ESP8266WiFi
- ESP8266WebServer
- Wire
- LiquidCrystal_I2C
- OneWire
- DallasTemperature
- Adafruit MPU6050
- Adafruit Unified Sensor

## 4. Project Status

The physical prototype has been developed and tested. The sensors are integrated with the ESP8266 NodeMCU to monitor motor speed, temperature, and vibration. The measured parameters are displayed through a 16×2 I2C LCD and a Wi-Fi-based web dashboard.

## 5. Application

This system can be used for motor condition monitoring, identifying abnormal operating conditions, and supporting predictive maintenance.
