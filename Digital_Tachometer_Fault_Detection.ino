/*
  ================================================================
  DIGITAL TACHOMETER + MOTOR HEALTH MONITOR
  ================================================================
  Board   : ESP8266 (NodeMCU)
  Sensors : A3144 Hall Sensor  -> RPM
            DS18B20            -> Motor body temperature
            MPU6050            -> Vibration (accelerometer)
  Display : 16x2 I2C LCD + live Web Dashboard (ESP creates its own WiFi)
  Output  : None (no motor control, no buzzer/LED). All status
            (RPM, temperature, vibration, health verdict) is shown
            on the LCD AND on a live-updating web page served
            directly from the NodeMCU. The motor runs entirely on
            its own external switch/power supply.

  LOGIC
  -----
  Motor is declared "HEALTHY" only when BOTH temperature AND
  vibration are within normal range.
  If EITHER one crosses the WARNING threshold  -> "WARNING"
  If EITHER one crosses the CRITICAL threshold -> "FAULT"
  (i.e. the worse of the two readings decides the final status)

  WIRING (NodeMCU pin -> device)
  -------------------------------
  D1 (GPIO5)  -> SCL  (LCD + MPU6050, shared I2C bus)
  D2 (GPIO4)  -> SDA  (LCD + MPU6050, shared I2C bus)
  D4 (GPIO2)  -> DS18B20 data pin (needs 4.7k pull-up to 3V3)
  D5 (GPIO14) -> A3144 Hall sensor output (INPUT_PULLUP, interrupt)
  3V3/5V, GND -> power all sensors as per their datasheet
                 (A3144 & DS18B20 need pull-up resistors)

  NOTE: The motor itself is powered/switched externally and is NOT
  wired to the NodeMCU at all. Only the sensors (Hall, DS18B20,
  MPU6050) need to physically sense the motor (Hall sensor near the
  shaft/magnet, DS18B20 on the motor body, MPU6050 mounted rigidly
  on the motor housing).

  LIBRARIES NEEDED (Arduino Library Manager)
  -------------------------------------------
  - LiquidCrystal I2C   (by Frank de Brabander / Marco Schwartz)
  - OneWire
  - DallasTemperature
  - Adafruit MPU6050
  - Adafruit Unified Sensor
  - ESP8266WiFi        (built-in with ESP8266 board package)
  - ESP8266WebServer   (built-in with ESP8266 board package)

  WEB DASHBOARD (ESP-created WiFi / Access Point mode)
  ------------------------------------------------------
  After upload, open the Serial Monitor at 115200 baud. The
  NodeMCU creates its OWN WiFi network (no router needed). Connect
  your phone/laptop to that network using WIFI_SSID / WIFI_PASSWORD
  below, then open http://192.168.4.1 in a browser to see the live
  dashboard (auto-refreshes every second, no page reload needed).
  ================================================================
*/

#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>

#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <OneWire.h>
#include <DallasTemperature.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>

// ---------------- PIN DEFINITIONS ----------------
#define HALL_PIN      D5   // GPIO14 - interrupt capable
#define ONE_WIRE_BUS  D4   // GPIO2

// ---------------- WIFI CREDENTIALS (ESP creates this network) ----------------
const char* WIFI_SSID     = "MotorMonitor";  // <-- name of the WiFi the ESP will broadcast
const char* WIFI_PASSWORD = "12345678";      // <-- must be 8+ characters

// ---------------- OBJECTS ----------------
LiquidCrystal_I2C lcd(0x27, 16, 2);      // change to 0x3F if 0x27 doesn't work
OneWire oneWire(ONE_WIRE_BUS);
DallasTemperature dsSensor(&oneWire);
Adafruit_MPU6050 mpu;
ESP8266WebServer server(80);

// ---------------- RPM VARIABLES ----------------
volatile unsigned long pulseCount = 0;
unsigned long lastRpmCalcTime = 0;
float rpm = 0;
const int PULSES_PER_REV = 1;     // change if more than 1 magnet on shaft
const unsigned long RPM_SAMPLE_MS = 1000; // recompute RPM every 1 sec

// ---------------- VIBRATION VARIABLES ----------------
float vibrationG = 0;             // RMS deviation from gravity, in "g"
const int VIB_SAMPLES = 40;       // samples averaged per vibration reading

// ---------------- TEMPERATURE VARIABLES ----------------
float temperatureC = 0;

// ---------------- THRESHOLDS (TUNE THESE FOR YOUR MOTOR) ----------------
const float TEMP_WARN     = 50.0;   // deg C
const float TEMP_CRITICAL = 70.0;   // deg C

const float VIB_WARN      = 5.5;   // g  (deviation from 1g at rest)
const float VIB_CRITICAL  = 6.5;   // g

// ---------------- DISPLAY TIMING ----------------
unsigned long lastDisplaySwitch = 0;
int displayPage = 0;               // cycles through screens
const unsigned long DISPLAY_INTERVAL = 2000;

// ---------------- ISR ----------------
void ICACHE_RAM_ATTR hallISR() {
  pulseCount++;
}

void setup() {
  Serial.begin(115200);

  Wire.begin(D2, D1); // SDA, SCL

  // LCD
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("Motor Health");
  lcd.setCursor(0, 1);
  lcd.print("Monitor Booting");

  // DS18B20
  dsSensor.begin();

  // MPU6050
  if (!mpu.begin()) {
    lcd.clear();
    lcd.print("MPU6050 ERROR!");
    Serial.println("MPU6050 not found - check wiring");
    while (1) delay(10);
  }
  mpu.setAccelerometerRange(MPU6050_RANGE_4_G);
  mpu.setGyroRange(MPU6050_RANGE_500_DEG);
  mpu.setFilterBandwidth(MPU6050_BAND_21_HZ);

  // Hall sensor
  pinMode(HALL_PIN, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(HALL_PIN), hallISR, FALLING);

  // ---- WiFi: ESP creates its own Access Point (no router needed) ----
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Starting WiFi");
  lcd.setCursor(0, 1);
  lcd.print("Access Point");

  WiFi.mode(WIFI_AP);
  WiFi.softAP(WIFI_SSID, WIFI_PASSWORD);

  IPAddress ip = WiFi.softAPIP();
  Serial.println();
  Serial.print("Access Point started. SSID: ");
  Serial.println(WIFI_SSID);
  Serial.print("IP address: ");
  Serial.println(ip);

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("AP: ");
  lcd.print(WIFI_SSID);
  lcd.setCursor(0, 1);
  lcd.print(ip);

  // Web server routes
  server.on("/", handleRoot);
  server.on("/data", handleData);
  server.begin();

  delay(2500);
  lcd.clear();
}

// ---------------- READ TEMPERATURE ----------------
void readTemperature() {
  dsSensor.requestTemperatures();
  float t = dsSensor.getTempCByIndex(0);
  if (t != DEVICE_DISCONNECTED_C) {
    temperatureC = t;
  }
}

// ---------------- READ VIBRATION ----------------
// Takes several quick accelerometer samples and computes the
// RMS deviation of total acceleration magnitude from 1g (at rest).
// A perfectly still motor reads ~0g deviation; imbalance / bearing
// wear / looseness shows up as increased deviation.
void readVibration() {
  double sumSquares = 0;
  sensors_event_t a, g, temp;

  for (int i = 0; i < VIB_SAMPLES; i++) {
    mpu.getEvent(&a, &g, &temp);

    float ax = a.acceleration.x;
    float ay = a.acceleration.y;
    float az = a.acceleration.z;

    float magnitude = sqrt(ax * ax + ay * ay + az * az) / 9.80665; // convert to g
    float deviation = magnitude - 1.0; // subtract gravity baseline
    sumSquares += deviation * deviation;

    delay(5); // ~200 Hz sampling
  }

  vibrationG = sqrt(sumSquares / VIB_SAMPLES);
}

// ---------------- CALCULATE RPM ----------------
void calculateRPM() {
  unsigned long now = millis();
  if (now - lastRpmCalcTime >= RPM_SAMPLE_MS) {
    noInterrupts();
    unsigned long pulses = pulseCount;
    pulseCount = 0;
    interrupts();

    float revs = (float)pulses / PULSES_PER_REV;
    rpm = (revs / (RPM_SAMPLE_MS / 1000.0)) * 60.0;

    lastRpmCalcTime = now;
  }
}

// ---------------- DETERMINE MOTOR HEALTH ----------------
// Both DS18B20 (temperature) and MPU6050 (vibration) are checked.
// The worse of the two verdicts decides the overall status.
String getMotorHealth() {
  int tempLevel = 0; // 0=ok,1=warn,2=critical
  int vibLevel  = 0;

  if (temperatureC >= TEMP_CRITICAL) tempLevel = 2;
  else if (temperatureC >= TEMP_WARN) tempLevel = 1;

  if (vibrationG >= VIB_CRITICAL) vibLevel = 2;
  else if (vibrationG >= VIB_WARN) vibLevel = 1;

  int worst = max(tempLevel, vibLevel);

  if (worst == 2) return "FAULT";
  if (worst == 1) return "WARNING";
  return "HEALTHY";
}

// ---------------- WEB DASHBOARD ----------------
// Serves a self-contained HTML page that polls /data every second
// via JavaScript fetch() and updates the numbers live - no page
// reload needed. /data returns plain JSON with the latest readings.

void handleRoot() {
  String html = R"HTML(
<!DOCTYPE html>
<html>
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>Motor Health Monitor</title>
<style>
  body { font-family: Arial, sans-serif; background:#111; color:#eee; text-align:center; padding:20px; }
  h1 { font-size: 1.4em; margin-bottom: 20px; }
  .card { background:#1e1e1e; border-radius:12px; padding:20px; margin:12px auto; max-width:320px; }
  .label { font-size:0.9em; color:#999; }
  .value { font-size:2em; font-weight:bold; margin-top:4px; }
  .status { font-size:1.6em; font-weight:bold; padding:14px; border-radius:12px; margin-top:10px; }
  .HEALTHY { background:#1b5e20; color:#a5d6a7; }
  .WARNING { background:#8d6e00; color:#ffe082; }
  .FAULT   { background:#7f0000; color:#ff8a80; }
</style>
</head>
<body>
  <h1>Motor Health Monitor</h1>

  <div class="card">
    <div class="label">RPM</div>
    <div class="value" id="rpm">--</div>
  </div>

  <div class="card">
    <div class="label">Temperature (&deg;C)</div>
    <div class="value" id="temp">--</div>
  </div>

  <div class="card">
    <div class="label">Vibration (g)</div>
    <div class="value" id="vib">--</div>
  </div>

  <div id="status" class="status">--</div>

<script>
async function refresh() {
  try {
    const res = await fetch('/data');
    const d = await res.json();
    document.getElementById('rpm').innerText = d.rpm;
    document.getElementById('temp').innerText = d.temp;
    document.getElementById('vib').innerText = d.vib;
    const statusEl = document.getElementById('status');
    statusEl.innerText = d.status;
    statusEl.className = 'status ' + d.status;
  } catch (e) {
    console.log('fetch failed', e);
  }
}
setInterval(refresh, 1000);
refresh();
</script>
</body>
</html>
)HTML";

  server.send(200, "text/html", html);
}

void handleData() {
  String status = getMotorHealth();
  String json = "{";
  json += "\"rpm\":" + String((int)rpm) + ",";
  json += "\"temp\":" + String(temperatureC, 1) + ",";
  json += "\"vib\":" + String(vibrationG, 2) + ",";
  json += "\"status\":\"" + status + "\"";
  json += "}";
  server.send(200, "application/json", json);
}

void updateDisplay(String status) {
  unsigned long now = millis();
  if (now - lastDisplaySwitch >= DISPLAY_INTERVAL) {
    displayPage = (displayPage + 1) % 3;
    lastDisplaySwitch = now;
    lcd.clear();
  }

  lcd.setCursor(0, 0);
  if (displayPage == 0) {
    lcd.print("RPM: ");
    lcd.print((int)rpm);
  } else if (displayPage == 1) {
    lcd.print("Temp: ");
    lcd.print(temperatureC, 1);
    lcd.print((char)223); // degree symbol
    lcd.print("C");
  } else {
    lcd.print("Vib: ");
    lcd.print(vibrationG, 2);
    lcd.print("g");
  }

  lcd.setCursor(0, 1);
  lcd.print("Status: ");
  lcd.print(status);
}

// ---------------- MAIN LOOP ----------------
void loop() {
  server.handleClient();

  calculateRPM();
  readTemperature();
  readVibration();

  String status = getMotorHealth();
  updateDisplay(status);

  // Debug output
  Serial.print("RPM: "); Serial.print(rpm);
  Serial.print(" | Temp: "); Serial.print(temperatureC);
  Serial.print(" | Vib(g): "); Serial.print(vibrationG);
  Serial.print(" | Status: "); Serial.println(status);
}
