ESP32 Wi-Fi Temperature & Humidity Monitoring

Rajan Robotics | ESP32 Project 08

Overview

This project demonstrates a Wi-Fi-based environmental monitoring system using an ESP32 DevKit V1 and a DHT11 temperature and humidity sensor.

The DHT11 measures the surrounding temperature and relative humidity. The ESP32 reads the sensor data and hosts a web dashboard that can be accessed using a smartphone.

The ESP32 works as a Wi-Fi Access Point, so no external internet connection is required.

Features

- Real-time temperature monitoring
- Relative humidity monitoring
- Smartphone-accessible web dashboard
- ESP32 Wi-Fi Access Point
- Automatic sensor reading updates
- No internet connection required

Components Required

Component| Quantity
ESP32 DevKit V1| 1
DHT11 sensor| 1
10KΩ resistor (bare sensor only)| 1
Breadboard| 1
Jumper wires| As required

Circuit Connections

DHT11 Pin| ESP32 Pin
VCC| 3.3V
DATA| GPIO 4
GND| GND

For a bare DHT11 sensor, connect a 10KΩ pull-up resistor between DATA and VCC. A module with an onboard pull-up resistor generally does not need an additional resistor.

Required Arduino Libraries

Install the following libraries through Arduino IDE Library Manager:

1. DHT sensor library by Adafruit
2. Adafruit Unified Sensor

Wi-Fi Configuration

Parameter| Value
Wi-Fi SSID| Rajan_Robotics
Password| RR123456
ESP32 IP Address| 192.168.4.1
Dashboard URL| http://192.168.4.1

Working Principle

1. DHT11 senses the surrounding temperature and humidity.
2. The sensor sends digital data to ESP32 through GPIO 4.
3. ESP32 processes the sensor readings.
4. ESP32 hosts a local Wi-Fi web server.
5. The smartphone connects to the ESP32 Access Point.
6. The dashboard displays the latest temperature and humidity readings.

Arduino IDE Setup

1. Install the ESP32 board package.
2. Install the required DHT libraries.
3. Select ESP32 Dev Module.
4. Open "ESP32_Temperature_Humidity_Monitor.ino".
5. Select the correct COM port.
6. Upload the program.
7. Open Serial Monitor at 115200 baud.

How to Use

1. Power up the ESP32.
2. Connect your smartphone to "Rajan_Robotics".
3. Enter the password "RR123456".
4. Open a browser.
5. Visit "http://192.168.4.1".
6. View the temperature and humidity readings.

Applications

- Indoor environmental monitoring
- Classroom IoT demonstrations
- Home temperature monitoring
- Basic weather station prototypes
- Embedded systems learning

Learning Outcomes

- DHT11 sensor interfacing
- Digital sensor communication
- ESP32 Wi-Fi Access Point configuration
- Web server implementation
- JSON data communication
- Real-time IoT monitoring

Future Improvements

- Add OLED display
- Store readings with timestamps
- Add temperature and humidity alerts
- Display historical readings using charts
- Upload sensor data to a cloud platform

Project Information

Project: ESP32 Project 08
Developed by: Rajan Robotics
Category: ESP32 | IoT | Embedded Systems
Hardware: ESP32 DevKit V1


![ESP32 Temperature and Humidity Monitoring](ESP32_Temperature_Humidity_Monitoring.png)

Vision to Reality – Rajan Robotics
