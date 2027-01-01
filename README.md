# Digital Tachometer with Fault Detection and Health Analysis

## Project Overview
An IoT-based motor monitoring system using ESP8266 to measure motor speed, temperature, and vibration and analyze motor health.

## Problem Statement
Traditional motor monitoring methods may not provide continuous information about motor speed, temperature, and vibration. This project aims to monitor these parameters using sensors and display the information through a web dashboard.

## Objectives
- Measure motor RPM.
- Monitor motor body temperature.
- Measure motor vibration.
- Analyze motor health conditions.
- Display real-time data through Wi-Fi.

## Hardware Components
- ESP8266 NodeMCU
- A3144 Hall Effect Sensor
- DS18B20 Temperature Sensor
- MPU6050 Accelerometer and Gyroscope
- DC Motor
- Power Supply

## Pin Connections

| ESP8266 | Sensor |
|---|---|
| D1 | SCL |
| D2 | SDA |
| D4 | DS18B20 Data |
| D5 | A3144 Output |

## Working Principle
The A3144 Hall sensor measures motor speed, the DS18B20 measures motor temperature, and the MPU6050 monitors vibration.

The ESP8266 collects sensor data and provides monitoring information through a Wi-Fi-based web dashboard.

## Features
- Real-time RPM monitoring
- Temperature monitoring
- Vibration monitoring
- Motor health analysis
- Wi-Fi web dashboard

## Technologies Used
- Arduino IDE
- Embedded C/C++
- ESP8266
- IoT
- Sensor Interfacing

## Future Scope
- Advanced predictive maintenance
- Cloud-based monitoring
- Historical data analysis
- Improved fault detection algorithms

## Project Status
Under Development
