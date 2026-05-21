# Smart Street Light Dimming System (ESP32)

An advanced, energy-efficient IoT street lighting solution built on the ESP32 platform. This system utilizes a multi-sensor array to eliminate electrical waste in urban environments by checking ambient light conditions, monitoring pedestrian/vehicle presence, and dynamically altering brightness based on oncoming vehicle proximity.

## 🛠️ System Architecture & Hardware
Microcontroller: ESP32 (38-pin DevKit variant)
Light Detection:LDR Module (Digital Output configuration)
Presence Detection: PIR Motion Sensor (Passive Infrared)
Proximity Sensing: HC-SR04 Ultrasonic Sensor
Power Isolation: Electromagnetic Relay Module (Active LOW)
Dimming Driver: IRF-series MOSFET (Utilizing Hardware PWM via `ledc`)

---

## 📌 Pin Configuration Matrix

# ESP32 GPIO Pin
LDR Sensor( GPIO 32 ):Digital Input (Day/Night detection) 
PIR Sensor(GPIO 19) :Digital Input (Motion tracking) 
Ultrasonic TRIG (GPIO 5):Digital Output (Trigger Pulse)
Ultrasonic ECHO (GPIO 18 ): Digital Input (Echo Read via Voltage Divider) 
Relay Module(GPIO 26) : Digital Output (Main Power Isolation) 
MOSFET Gateway( GPIO 14) :Hardware PWM Output (Brightness Control) 

---

## Key Engineering Features

Dual-Layer Energy Management: Active day/night power isolation using a Relay, coupled with high-speed MOSFET PWM dimming (5 kHz frequency, 8-bit resolution).
Proximity-Based Adaptive Brightness: Features an active mapping algorithm that translates vehicle distance into step-wise power profiles:
  Close Range ( 80 cm): 100% Power (`BR_FULL`)
  Medium Range ( 200 cm):~78% Power (`BR_HIGH`)
  Far Range (400 cm):~50% Power (`BR_MED`)
Smooth Fading Logic: Implements non-blocking, timer-based firmware fading (`smoothFade`) to eliminate harsh flickering and step-changes in public lighting.
Firmware Hold Buffer:Holds high-brightness illumination for 30 seconds (`MOTION_HOLD_MS`) post-detection before gently dropping back down to standby mode (`BR_DIM`).

---

## Repository Structure

This repository includes both individual module calibration files and the complete automated firmware stack:

* `Main_Program.ino` — The core production-ready firmware linking all sensor feedback loops, PWM channels, and fail-safes.
* `Ultrasonic_Test.ino` — Independent validation code for sound-velocity time-of-flight measurements.
* `LDR_Test.ino` — Threshold debounce testing for ambient light transitions.
* `PIR_Test.ino` — Isolated motion trigger evaluation logic.
* `Relay_Test.ino` — Active-LOW mechanical latch verification.

