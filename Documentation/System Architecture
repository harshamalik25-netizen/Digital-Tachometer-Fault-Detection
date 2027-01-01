
# System Architecture

## Digital Tachometer with Fault Detection

### Input Sensors
1. A3144 Hall Effect Sensor – Motor RPM measurement.
2. DS18B20 – Motor temperature measurement.
3. MPU6050 – Motor vibration measurement.

### Processing Unit
ESP8266 NodeMCU collects sensor readings and performs motor health analysis.

### Output Units
- 16x2 I2C LCD
- Wi-Fi-based web dashboard

### System Flow

A3144 Hall Sensor ----\
DS18B20 ---------------> ESP8266 NodeMCU ---> LCD
MPU6050 ---------------/                 \--> Web Dashboard

### Health Analysis
- HEALTHY: Temperature and vibration are within normal limits.
- WARNING: A warning threshold is crossed.
- FAULT: A critical threshold is crossed.

### Project Status
Conceptual architecture. Hardware validation is pending.
