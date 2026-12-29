# Home Automation System

An Arduino UNO based home automation system that combines password-based access control, presence-based lighting and temperature-responsive motor control. The project is simulated in Tinkercad and demonstrates core C programming concepts applied to an embedded system.

## Overview

The system automates three everyday household functions:

- **Secure access** — entry is protected by a password check.
- **Smart lighting** — lights respond automatically to a person's presence.
- **Temperature control** — a motor (fan) adjusts its speed according to room temperature.

## Features

### 1. Password Security
- 4-bit password verification before access is granted.
- A maximum of **3 attempts** is allowed.
- The retry logic is implemented using **recursion**, re-invoking the verification routine until the password is correct or the attempt limit is reached.

### 2. Ultrasonic Lighting
- An **HC-SR04 ultrasonic sensor** continuously measures the distance to the nearest object/person.
- When the measured distance is **≤ 30 cm**, the lighting is switched on automatically; otherwise it remains off.

### 3. Temperature-Controlled Motor
- An **LM35 temperature sensor** reads the ambient temperature.
- The motor speed is controlled using **PWM (Pulse Width Modulation)**, increasing as the temperature rises.

## Hardware / Simulation Components

| Component | Purpose |
| --- | --- |
| Arduino UNO | Main controller |
| HC-SR04 ultrasonic sensor | Presence/distance detection for lighting |
| LM35 temperature sensor | Ambient temperature sensing |
| DC motor | Temperature-responsive fan/output |
| LEDs | Lighting output |

## C Programming Concepts Used

- **Structures** — to organise related system data.
- **Arrays** — to store and compare password/data values.
- **Functions** — modular routines for password verification, distance measurement and temperature control.
- **Recursion** — for the password retry mechanism (up to 3 attempts).

## Simulation

The complete circuit and code can be explored in the Tinkercad simulation:

[▶ Open the Tinkercad simulation](https://www.tinkercad.com/things/hfvKvkKEecE-home-automation?sharecode=xVXh1qrsU28Trn5qMSKQmWhnloQrRZkzASvcsMFsNq4)

## Project Report

The full project report is available in this repository: [project-report.docx](project-report.docx)

## Applications

- Smart homes and automated lighting for energy saving.
- Secure access control for rooms and cabinets.
- Automatic fan/ventilation control based on room temperature.

## Tech Stack

- Arduino UNO
- C / Arduino sketch (`home_automation.ino`)
- HC-SR04 ultrasonic sensor, LM35 temperature sensor, DC motor and LEDs
- Tinkercad (circuit simulation)

## Download and Run

Clone the repository, or download it as a ZIP (**Code → Download ZIP**) and unzip it:

```bash
git clone https://github.com/hrudhaylade/home-automation-arduino.git
```

Open `home_automation.ino` in the Arduino IDE and upload it to an Arduino UNO wired as shown in `circuit.png`, or run the Tinkercad simulation linked above.

## How to Use


1. Enter the password (up to 3 attempts) to gain access.
2. Move within 30 cm of the HC-SR04 sensor to switch the lighting on automatically.
3. Change the LM35 temperature reading to see the motor speed adjust via PWM.

## Project Structure

```text
README.md            # This file
home_automation.ino  # Arduino sketch
circuit.png          # Circuit diagram
project-report.docx  # Project report
```

## Future Scope

- **IoT integration** — remote monitoring and control over the internet (for example with ESP8266/ESP32 or Arduino IoT Cloud).
- **RFID access** — card-based entry in place of, or alongside, the password system.
- Mobile app control, voice assistants and energy-usage analytics.

## Code and Circuit

- **Arduino sketch:** [home_automation.ino](home_automation.ino)
- **Circuit diagram:** [circuit.png](circuit.png)

![Home automation circuit](circuit.png)
