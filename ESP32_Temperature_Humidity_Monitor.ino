
#include <WiFi.h>
#include <WebServer.h>
#include "DHT.h"

// Wi-Fi Access Point
const char* ssid = "Rajan_Robotics";
const char* password = "RR123456";

// DHT sensor configuration
#define DHT_PIN 4
#define DHT_TYPE DHT11

DHT dht(DHT_PIN, DHT_TYPE);
WebServer server(80);

float temperature = NAN;
float humidity = NAN;

unsigned long lastReadTime = 0;
const unsigned long readInterval = 2000;

// Web dashboard
const char webpage[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <title>Rajan Robotics - Environment Monitor</title>
  <style>
    body {
      font-family: Arial, sans-serif;
      background: #eef3f8;
      text-align: center;
      padding: 20px;
    }
    .card {
      max-width: 420px;
      margin: auto;
      background: white;
      padding: 24px;
      border-radius: 16px;
      box-shadow: 0 3px 14px #0002;
    }
    h2 { color: #172b55; }
    .reading {
      font-size: 38px;
      font-weight: bold;
      color: #0878bd;
      margin: 12px;
    }
    .unit { font-size: 18px; }
    .small { color: #666; font-size: 13px; }
    .error { color: red; font-weight: bold; }
  </style>
</head>
<body>
  <div class="card">
    <h2>Rajan Robotics</h2>
    <h3>Temperature & Humidity Monitor</h3>
    <hr>

    <p>Temperature</p>
    <div class="reading">
      <span id="temperature">--</span><span class="unit"> °C</span>
    </div>

    <hr>

    <p>Humidity</p>
    <div class="reading">
      <span id="humidity">--</span><span class="unit"> %</span>
    </div>

    <p id="status" class="small">Connecting...</p>
    <p class="small">ESP32 Wi-Fi Dashboard | No Internet Required</p>
  </div>

<script>
async function updateReadings() {
  try {
    const response = await fetch('/data');
    const data = await response.json();

    if (data.valid) {
      document.getElementById('temperature').textContent =
        data.temperature.toFixed(1);
      document.getElementById('humidity').textContent =
        data.humidity.toFixed(1);
      document.getElementById('status').textContent =
        'Sensor connected | Live readings';
      document.getElementById('status').className = 'small';
    } else {
      document.getElementById('status').textContent =
        'Sensor reading error. Check wiring.';
      document.getElementById('status').className = 'error';
    }
  } catch (error) {
    document.getElementById('status').textContent =
      'Dashboard connection lost';
  }
}

setInterval(updateReadings, 2000);
updateReadings();
</script>
</body>
</html>
)rawliteral";

void readSensor() {
  if (millis() - lastReadTime >= readInterval ||
      lastReadTime == 0) {
    lastReadTime = millis();

    float newHumidity = dht.readHumidity();
    float newTemperature = dht.readTemperature();

    if (!isnan(newHumidity) && !isnan(newTemperature)) {
      humidity = newHumidity;
      temperature = newTemperature;

      Serial.print("Temperature: ");
      Serial.print(temperature);
      Serial.print(" °C | Humidity: ");
      Serial.print(humidity);
      Serial.println(" %");
    } else {
      temperature = NAN;
      humidity = NAN;
      Serial.println("DHT sensor reading failed!");
    }
  }
}

void handleRoot() {
  server.send(200, "text/html", webpage);
}

void handleData() {
  readSensor();

  String json = "{";

  if (!isnan(temperature) && !isnan(humidity)) {
    json += "\"valid\":true,";
    json += "\"temperature\":";
    json += String(temperature, 1);
    json += ",\"humidity\":";
    json += String(humidity, 1);
  } else {
    json += "\"valid\":false,";
    json += "\"temperature\":0,";
    json += "\"humidity\":0";
  }

  json += "}";

  server.send(200, "application/json", json);
}

void setup() {
  Serial.begin(115200);

  dht.begin();
  delay(2000);

  WiFi.softAP(ssid, password);

  Serial.println("\nWi-Fi Access Point Started");
  Serial.print("SSID: ");
  Serial.println(ssid);
  Serial.print("IP Address: ");
  Serial.println(WiFi.softAPIP());

  server.on("/", handleRoot);
  server.on("/data", handleData);

  server.begin();
  Serial.println("Web server started");
}

void loop() {
  server.handleClient();
}
