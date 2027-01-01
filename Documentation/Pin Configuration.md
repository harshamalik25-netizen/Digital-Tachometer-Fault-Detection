# Pin Configuration

## 1. ESP8266 NodeMCU Pin Connections

| S.No. | Component | Component Pin | ESP8266 Pin | GPIO |
|---|---|---|---|---|
| 1 | A3144 Hall Sensor | OUT | D5 | GPIO14 |
| 2 | DS18B20 | DATA | D4 | GPIO2 |
| 3 | MPU6050 | SDA | D2 | GPIO4 |
| 4 | MPU6050 | SCL | D1 | GPIO5 |
| 5 | 16x2 I2C LCD | SDA | D2 | GPIO4 |
| 6 | 16x2 I2C LCD | SCL | D1 | GPIO5 |

## 2. Power Supply Connections

| Component | Power Pin | Connection |
|---|---|---|
| A3144 Hall Sensor | VCC | According to module specifications |
| A3144 Hall Sensor | GND | Common GND |
| DS18B20 | VDD | 3.3V |
| DS18B20 | GND | Common GND |
| MPU6050 | VCC | Compatible 3.3V supply |
| MPU6050 | GND | Common GND |
| LCD Module | VCC | According to module specifications |
| LCD Module | GND | Common GND |

## 3. Additional Wiring Requirements

- Connect a 4.7kΩ pull-up resistor between DS18B20 DATA and 3.3V.
- The Hall sensor output uses the ESP8266 internal pull-up configured through `INPUT_PULLUP`.
- The MPU6050 and LCD share the same I2C communication bus.
- The LCD I2C address is configured as `0x27` in the Arduino program. It may need to be changed to `0x3F` depending on the module.

## 4. Motor Power Connection

The DC motor operates using an independent external power supply and switch.

The motor is not directly connected to the ESP8266. The sensors monitor motor speed, temperature, and vibration.

## 5. Important Notes

1. All sensor grounds must share a common ground with the ESP8266.
2. Verify sensor voltage requirements before connecting them.
3. Ensure I2C signals are compatible with ESP8266 3.3V logic.
4. Mount the Hall sensor near the motor shaft and magnet.
5. Attach the DS18B20 to the motor body.
6. Mount the MPU6050 firmly on the motor housing.

## Project Status

This pin configuration is based on the current Arduino program. Physical wiring, sensor calibration, and hardware validation are pending.
