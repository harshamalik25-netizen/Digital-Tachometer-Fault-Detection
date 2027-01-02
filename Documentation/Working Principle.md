Working Principle

1. Introduction

The Digital Tachometer with Fault Detection and Health Analysis works by continuously monitoring motor speed, temperature, and vibration using multiple sensors connected to an ESP8266 NodeMCU.

The collected data is processed to evaluate the motor's operating condition and identify abnormal conditions.

2. Motor Speed Measurement

- A permanent magnet is attached to the rotating motor.
- The A3144 Hall Effect sensor detects the magnetic field whenever the magnet passes near it.
- Each detection generates an electrical pulse.
- The ESP8266 counts the pulses and calculates the motor speed in Revolutions Per Minute (RPM).

3. Temperature Measurement

- The DS18B20 sensor measures the motor temperature.
- It sends digital temperature data to the ESP8266 using the One-Wire protocol.
- The controller processes the temperature reading and checks for abnormal heating conditions.

4. Vibration Measurement

- The MPU6050 accelerometer continuously collects acceleration readings along three axes.
- The ESP8266 processes these readings to estimate the motor vibration level.
- The vibration value is compared with predefined threshold limits to identify abnormal vibrations.

5. Motor Health Analysis

The ESP8266 evaluates the temperature and vibration readings using predefined threshold values.

The system classifies motor health into three conditions:

- HEALTHY: Temperature and vibration are within normal operating limits.
- WARNING: Temperature or vibration exceeds the warning threshold.
- FAULT: Temperature or vibration reaches the critical threshold.

6. Data Display and Monitoring

The processed information is displayed through two interfaces:

16×2 I2C LCD

- Motor RPM
- Temperature
- Vibration level
- Motor health status

Wi-Fi Web Dashboard

- Displays real-time motor monitoring parameters.
- Allows monitoring through a smartphone connected to the ESP8266 Wi-Fi access point.

7. Overall Working Process

1. Motor starts rotating.
2. Sensors collect speed, temperature, and vibration data.
3. ESP8266 receives and processes sensor readings.
4. Motor health is evaluated using predefined thresholds.
5. Results are displayed on the LCD.
6. Data is updated on the Wi-Fi web dashboard.

8. Conclusion

The system provides an integrated approach to motor condition monitoring by combining RPM measurement, temperature monitoring, and vibration analysis. It helps identify abnormal operating conditions and supports preventive maintenance.
