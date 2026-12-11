Smart Home Automation and Monitoring System Using ESP32

Project Overview

This project demonstrates an IoT-based Smart Home Automation and Monitoring System using ESP32. It monitors temperature, humidity, light intensity and motion, performs automatic actions, and uploads sensor data to the ThingSpeak cloud platform.

The project is implemented and tested using Wokwi simulation without physical hardware.

Objectives

- Monitor environmental conditions using sensors.
- Automate lighting based on light intensity.
- Activate a relay when temperature exceeds the set threshold.
- Detect motion and activate a buzzer.
- Upload sensor readings to ThingSpeak for cloud monitoring.

Technologies Used

- ESP32
- Arduino C++
- Wokwi Simulator
- ThingSpeak IoT Cloud

Components

- DHT22 temperature and humidity sensor
- PIR motion sensor
- LDR / photoresistor
- Relay module
- LED and 220Ω resistor
- Buzzer

Pin Connections

Component| ESP32 GPIO
DHT22| GPIO 15
PIR| GPIO 27
LDR| GPIO 34
Relay| GPIO 26
LED| GPIO 25
Buzzer| GPIO 18

Working Principle

1. DHT22 measures temperature and humidity.
2. LDR measures light intensity.
3. PIR detects movement.
4. LED turns ON when light intensity is below the programmed threshold.
5. Relay turns ON when temperature exceeds 30°C.
6. Buzzer activates when motion is detected.
7. Sensor data is uploaded to ThingSpeak every 20 seconds.

ThingSpeak Cloud Monitoring

Field| Parameter
Field 1| Temperature
Field 2| Humidity
Field 3| Light Intensity
Field 4| Motion Status
Field 5| Relay Status

Project Screenshots

See the "screenshots" folder in this repository for the Wokwi circuit, Serial Monitor output and ThingSpeak dashboard.

Project Files

- "sketch.ino" – ESP32 source code
- "diagram.json" – Wokwi circuit configuration
- "screenshots/" – Project output screenshots
- "Project_Report.pdf" – Detailed project report

Simulation

Platform: Wokwi

Future Scope

- Add mobile-based appliance control.
- Integrate additional smart home sensors.
- Implement secure remote monitoring.
- Extend the system to physical hardware.

Conclusion

The project demonstrates how ESP32, sensors, automation logic and cloud monitoring can be combined to build a simulated smart home monitoring system.

Note: This implementation uses Wokwi simulation. Physical hardware testing was not performed.
