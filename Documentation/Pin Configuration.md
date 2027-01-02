Pin Configuration

1. ESP8266 NodeMCU Pin Connections

Component| Component Pin| ESP8266 Pin| GPIO
A3144 Hall Sensor| OUT| D5| GPIO14
DS18B20| DATA| D4| GPIO2
MPU6050| SDA| D2| GPIO4
MPU6050| SCL| D1| GPIO5
16×2 I2C LCD| SDA| D2| GPIO4
16×2 I2C LCD| SCL| D1| GPIO5

2. Power Connections

- ESP8266 NodeMCU is the main controller.
- DS18B20 is connected to 3.3V and GND.
- MPU6050 is powered according to module specifications.
- LCD power is connected according to the LCD backpack specifications.
- A3144 Hall sensor power connections follow the sensor module specifications.
- The DC motor uses an external power supply.

3. Additional Connections

DS18B20:

- A 4.7kΩ pull-up resistor is connected between DATA and 3.3V.

A3144 Hall Sensor:

- The sensor output uses the ESP8266 internal pull-up configuration ("INPUT_PULLUP").

MPU6050 and LCD:

- Both devices share the same I2C communication bus.
- SDA is connected to D2.
- SCL is connected to D1.

4. Communication Interfaces

Component| Communication Protocol
A3144 Hall Sensor| Digital pulse signal
DS18B20| One-Wire
MPU6050| I2C
16×2 LCD| I2C
Web Dashboard| Wi-Fi

5. Important Notes

- All components must share a common ground.
- Check voltage compatibility before connecting modules.
- Ensure the LCD I2C signal voltage is safe for the ESP8266's 3.3V GPIO pins.
- The motor must be powered independently and must not be connected directly to ESP8266 GPIO pins.

6. Project Status

The pin configuration represents the connections used in the developed motor monitoring prototype.
