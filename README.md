# Hydroponics System for IoT-Based Farming

A team-built hydroponics prototype that combines environmental sensing, local display, Wi-Fi connectivity, and mobile monitoring/control to support small-scale soilless farming.

> **Project type:** Final-year Bachelor of Engineering project (2024–2025)  
> **Institution:** Maharaja Institute of Technology Mysore, VTU  
> **Domain:** IoT, embedded systems, smart agriculture

## Project overview

The prototype uses an **ESP8266 NodeMCU** as its central controller. A **DHT11** sensor measures ambient temperature and humidity, while an **LDR module** senses ambient light. Readings are shown on a **16×2 I2C LCD** and sent over Wi-Fi to the **Blynk IoT platform**.

A relay module interfaces the controller with three actuators:

- LED grow light
- Cooling fan
- Water-circulation pump

The Blynk dashboard provides remote visibility of sensor readings and manual ON/OFF control of the actuators. The report also describes threshold-based operating logic for environmental conditions. The exact division between automatic actions and user-triggered controls should be checked against the firmware version used in the physical prototype.

## System architecture

![System block diagram](images/block-diagram.png)

The ESP8266 receives sensor inputs, updates the LCD and Blynk dashboard, and interfaces with the actuators through relays.

## System workflow

![System flowchart](images/system-flowchart.png)

The controller initializes the sensors and connectivity, reads environmental data, updates the local and remote displays, and supports actuator control.

## Hardware components

| Component | Purpose |
|---|---|
| ESP8266 NodeMCU | Main controller with Wi-Fi connectivity |
| DHT11 | Temperature and humidity sensing |
| LDR module | Ambient light detection |
| 16×2 I2C LCD | Local display of readings and system status |
| 4-channel relay module | Switching interface for actuators |
| LED grow light | Supplemental plant lighting |
| DC cooling fan | Air circulation / cooling |
| Water circulation pump | Circulation of nutrient solution |

### Component images

| ESP8266 NodeMCU | LDR module |
|---|---|
| ![ESP8266 NodeMCU](images/esp8266-nodemcu.png) | ![LDR sensor module](images/ldr-sensor-module.png) |

| DHT11 sensor | 16×2 I2C LCD |
|---|---|
| ![DHT11 sensor](images/dht11-sensor.png) | ![16x2 LCD](images/16x2-i2c-lcd.png) |

| LED grow light | Cooling fan |
|---|---|
| ![LED grow light](images/led-grow-light.png) | ![Cooling fan](images/cooling-fan.png) |

![Water circulation pump](images/water-circulation-pump.png)

## Software and IoT platform

- **Arduino IDE** — firmware development for the ESP8266.
- **Blynk IoT** — mobile dashboard for remote monitoring and manual actuator control.
- **ESP8266WiFi** — Wi-Fi connectivity.
- **BlynkSimpleEsp8266** — Blynk communication.
- **DHT** — DHT11 sensor interface.
- **LiquidCrystal_I2C** — LCD interface.

![Arduino IDE reference image](images/arduino-ide.png)

![Blynk platform overview](images/blynk-platform-overview.png)

## Prototype and app snapshots

![Hydroponics prototype](images/hydroponics-prototype.png)

![Blynk monitoring and control screenshots](images/blynk-monitoring-control.png)

## Pin configuration

The report's appendix lists the following ESP8266 connections:

| ESP8266 pin | Connected component | Function |
|---|---|---|
| D5 | LDR module | Light sensor input |
| D6 | DHT11 | Temperature and humidity data |
| D7 | LED relay input | Grow-light control |
| D8 | Fan relay input | Cooling-fan control |
| D3 | Pump relay input | Circulation-pump control |
| GPIO2 / SDA | I2C LCD | I2C data |
| GPIO0 / SCL | I2C LCD | I2C clock |

**Wiring note:** Verify the board's pin labels, LCD I2C mapping, supply voltages, relay trigger polarity, and common-ground arrangement before powering the circuit. The report contains both explanatory sections and an appendix; use the actual assembled circuit and firmware as the final authority.

## Repository contents

```text
Hydroponics-IoT-GitHub/
├── README.md
├── images/
│   ├── block-diagram.png
│   ├── system-flowchart.png
│   ├── esp8266-nodemcu.png
│   ├── ldr-sensor-module.png
│   ├── dht11-sensor.png
│   ├── 16x2-i2c-lcd.png
│   ├── led-grow-light.png
│   ├── cooling-fan.png
│   ├── water-circulation-pump.png
│   ├── arduino-ide.png
│   ├── blynk-platform-overview.png
│   ├── hydroponics-prototype.png
│   └── blynk-monitoring-control.png
└── firmware/
    └── appendix-c-code-reference.txt
```

## Team

This was submitted as a group final-year project by:

- Sandeep Y G
- Sanjana
- Shravani K S
- Yashith Kumar B R

**Guide:** Mrs. Renuka C, Assistant Professor, Department of Electronics & Communication Engineering, Maharaja Institute of Technology Mysore.

## Notes

- The images in this repository are cropped from the team's submitted project report.
- The firmware file is an extracted reference transcription of Appendix C, not a compile-tested release.
- Do not publish Wi-Fi passwords, Blynk authentication tokens, or other credentials. Keep real credentials out of Git and use placeholders or a private configuration file excluded by `.gitignore`.
- If you extend this project, consider adding a verified firmware `.ino`, wiring photographs, a bill of materials, and a short demonstration video.

## Academic reference

Project report: *Hydroponics System for IoT Based Farming*, Department of Electronics and Communication Engineering, Maharaja Institute of Technology Mysore, 2024–2025.
