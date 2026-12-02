# Task 1 : Ultrasonic Distance Detection with LED Response

## Overview
This project uses an HC-SR04 ultrasonic sensor with an Arduino Uno to measure distance. An LED turns ON when an object is detected within 10 cm and turns OFF when the object is farther away.

## Components
- Arduino Uno
- HC-SR04 ultrasonic distance sensor
- LED
- 220 ohm resistor
- Breadboard and jumper wires

## Wiring
| Component | Arduino connection |
|---|---|
| HC-SR04 VCC | 5V |
| HC-SR04 GND | GND |
| HC-SR04 TRIG | D9 |
| HC-SR04 ECHO | D10 |
| LED anode (+) | D3 through 220 ohm resistor |
| LED cathode (-) | GND |

See `wiring_diagram.png`.

## How it works
1. The Arduino sends a short trigger pulse to the HC-SR04.
2. The sensor returns an echo pulse; the Arduino measures its duration.
3. Distance is calculated from the echo duration.
4. The sensor is read approximately every 200 milliseconds.
5. If distance is 10 cm or less, the LED turns ON. Otherwise it turns OFF.

## Code
Open `sensor_actuator.ino` in the Arduino IDE, select the correct Arduino board and port, then upload.

## Simulation
The circuit can also be recreated and tested in Tinkercad Circuits. Adjust the simulated object's distance and check the LED response and Serial Monitor.

## Files
- `sensor_actuator.ino` — Arduino program
- `wiring_diagram.png` — wiring diagram
---

# Task 2: Timers and Non-Blocking Code

## Overview

This task implements non-blocking code using Arduino timers with the "millis()" function instead of "delay()".

## Objectives

- Remove "delay()" from the main loop.
- Use "millis()" for accurate timing.
- Perform multiple tasks at different time intervals.
- Keep the Arduino program responsive.

## Working Principle

1. Arduino continuously checks the elapsed time using "millis()".
2. The first task executes at its defined time interval.
3. The second task executes independently at a different time interval.
4. The main loop remains free without blocking.

## code

File: "task02_nonblocking.ino"

## Key Features

- Non-blocking execution
- Independent task timing
- Efficient use of Arduino
- No "delay()" in the main loop

## Files

- "task02_nonblocking.ino" – Non-blocking Arduino program
- "TASK02_NOTES.md" – Project explanation

## Conclusion

This project demonstrates how Arduino can perform multiple operations simultaneously using non-blocking timing techniques.

# Task 3: Network-Connected Device

## Overview
This task sends HC-SR04 distance readings from an Arduino Uno to an MQTT broker. The Arduino sends JSON data over USB Serial, and a laptop connected to Wi-Fi acts as the network gateway.

## Features
- Sensor readings published over MQTT
- Automatic MQTT reconnection attempts
- Offline readings buffered locally
- Buffered readings sent after reconnection
- Sampling schedule uses `millis()`

## Hardware
- Arduino Uno
- HC-SR04 ultrasonic sensor
- USB-connected laptop with Wi-Fi
- Optional LED and 220-ohm resistor

## Files
- `task03_network.ino` – Arduino Uno program
- `mqtt_gateway.py` – Laptop serial-to-MQTT gateway
- `requirements.txt` – Python dependencies
- `TASK03_NOTES.md` – Wiring, setup, and explanation

## How to Run
Follow the step-by-step instructions in `TASK03_NOTES.md`.

## Network Architecture
Arduino Uno → USB Serial → Laptop Wi-Fi Gateway → MQTT Broker

# Task 4: Capstone: Complete IoT System

## Overview

Task 04 brings the sensor, network transport, and dashboard together. The system uses an Arduino Uno with an HC-SR04 ultrasonic sensor, a Python serial-to-MQTT gateway, an MQTT broker, and a browser dashboard.

## Architecture

See "SYSTEM_DIAGRAM.md" (SYSTEM_DIAGRAM.md) for the system architecture and data flow.

Data path: HC-SR04 → Arduino Uno → USB Serial → Python MQTT Gateway → MQTT Broker → Web Dashboard.

## Dashboard

Open "dashboard/index.html" (dashboard/index.html) in a modern browser.

- Broker: "wss://broker.emqx.io:8084/mqtt"
- MQTT Topic: "upstartinterns/deepak/ultrasonic"

The Python gateway must publish to the same broker and topic.

## Example MQTT Message

{"device":"uno-ultrasonic-01","distance_cm":24.6}

## Reliability

The Python gateway buffers readings locally when its MQTT connection is unavailable and replays them after reconnecting. It publishes with QoS 1. The browser dashboard automatically reconnects and displays the latest 30 readings.

## Security

No broker password or API secret is included in the firmware or dashboard code. The public broker and topic are for demonstration only. Do not send private data.

## Hardware Testing

Wokwi simulation has been used for sensor JSON output. Physical Arduino COM-port and end-to-end hardware testing remain pending because physical Arduino hardware is not available.

## Project Files

- "dashboard/index.html" – IoT dashboard
- "SYSTEM_DIAGRAM.md" – System architecture
- "mqtt_gateway.py" – Python MQTT gateway
- "sensor_actuator.ino" – Arduino firmware
