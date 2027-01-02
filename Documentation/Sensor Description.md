Sensor Description

1. A3144 Hall Effect Sensor

Purpose: Motor speed (RPM) measurement.

The A3144 Hall Effect sensor detects magnetic fields. A permanent magnet attached to the rotating motor passes near the sensor, generating electrical pulses.

The ESP8266 counts these pulses and calculates the motor speed in Revolutions Per Minute (RPM).

Connected Pin: D5 (GPIO14)

2. DS18B20 Temperature Sensor

Purpose: Motor temperature monitoring.

The DS18B20 is a digital temperature sensor used to measure the motor's operating temperature.

It communicates with the ESP8266 using the One-Wire communication protocol. The temperature readings help identify abnormal heating conditions.

Connected Pin: D4 (GPIO2)

3. MPU6050 Accelerometer

Purpose: Motor vibration monitoring.

The MPU6050 is a six-axis motion tracking sensor containing a three-axis accelerometer and a three-axis gyroscope.

In this project, the accelerometer readings are used to analyse motor vibration and identify abnormal vibration conditions.

Connected Pins:

- SDA – D2 (GPIO4)
- SCL – D1 (GPIO5)

4. 16×2 I2C LCD Display

Purpose: Local display of motor monitoring parameters.

The LCD displays the measured motor RPM, temperature, vibration level, and motor health status.

It communicates with the ESP8266 through the I2C interface.

Connected Pins:

- SDA – D2 (GPIO4)
- SCL – D1 (GPIO5)

5. ESP8266 NodeMCU

Purpose: Main processing and communication unit.

The ESP8266 collects data from all connected sensors, processes the readings, evaluates motor health conditions, and updates the LCD display.

It also creates a Wi-Fi access point and hosts a web dashboard that can be accessed using a smartphone.

6. Sensor Integration

All sensors are connected to the ESP8266 NodeMCU. The collected information is processed and used for real-time motor monitoring through the LCD and Wi-Fi web dashboard.
