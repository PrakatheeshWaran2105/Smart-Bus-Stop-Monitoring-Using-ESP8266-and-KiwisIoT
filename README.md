
# Smart-Bus-Stop-Monitoring-Using-ESP8266-and-KiwisIoT

IoT-based smart bus stop monitoring using NodeMCU ESP8266, IR sensors, DHT11, LDR, HC-SR04 and KiwisIoT for passenger counting, environmental monitoring and crowd alerts.

# Smart Bus Stop Monitoring Using ESP8266 and KiwisIoT

## About the Project

The Smart Bus Stop Monitoring System is an IoT project developed using NodeMCU ESP8266 to monitor passenger activity and environmental conditions at a bus stop. It uses two IR sensor modules to detect passenger entry and exit events, a DHT11 sensor to measure temperature and humidity, an LDR sensor to monitor lighting conditions, and an HC-SR04 ultrasonic sensor to measure distance.

The ESP8266 collects sensor readings, processes the passenger count, and sends the collected data over Wi-Fi to the KiwisIoT dashboard. LED indicators and a buzzer are used to provide a crowd-limit alert.

This project demonstrates an IoT-based approach to smart public transportation infrastructure by combining sensor monitoring, passenger activity tracking and cloud dashboard visualization.

## Components Used

- NodeMCU ESP8266
- DHT11 Temperature and Humidity Sensor
- IR Sensor Module × 2
- HC-SR04 Ultrasonic Sensor
- LDR Sensor Module
- Green LED Module
- Red LED Module
- Buzzer
- Jumper Wires
- USB Cable

## Features

- Passenger entry event detection
- Passenger exit event detection
- Passenger count monitoring
- Temperature monitoring
- Humidity monitoring
- Light condition monitoring
- Ultrasonic distance measurement
- Crowd-limit LED indication
- Buzzer alert
- Wi-Fi connectivity
- Real-time KiwisIoT dashboard monitoring

## Working

The IR sensor modules detect entry and exit events, allowing the ESP8266 to update the passenger count. The DHT11 sensor measures temperature and humidity, while the LDR module detects the surrounding light condition.

The HC-SR04 sensor measures distance. When the passenger count reaches the configured limit, the red LED and buzzer are activated. Otherwise, the green LED indicates the normal status.

The ESP8266 sends the sensor values to the KiwisIoT platform, allowing users to monitor the bus stop conditions remotely.

## KiwisIoT Dashboard

The project uses the KiwisIoT IoT platform to visualize:

- Passenger Count
- Temperature
- Humidity
- Light Status
- Distance
- Crowded Alert

## Project Link

👉 [https://www.kiwisiot.com/](https://www.hackster.io/prakatheesh2105/smart-bus-stop-monitoring-using-esp8266-and-kiwisiot-33dae2)

## Learn More

👉 https://kiwisiot.in/
