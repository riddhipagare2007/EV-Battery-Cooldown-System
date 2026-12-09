# ⚡ EV Battery Cooldown System

An Arduino-based **EV Battery Temperature Monitoring and Automatic Cooling System** designed to improve battery temperature management through real-time monitoring and automated cooling.

## 📌 Project Overview

Electric vehicle batteries generate heat during charging and operation. Excessive temperatures can affect battery performance, efficiency, and lifespan.

To address this problem, we designed and developed an Arduino-based Battery Cooldown System that continuously monitors battery temperature and automatically activates a cooling fan when the temperature exceeds a predefined threshold.

The system uses temperature sensors, an Arduino microcontroller, a relay module, and a cooling fan to demonstrate an automated temperature-control mechanism.

## 🎯 Objectives

- Monitor battery temperature in real time.
- Detect overheating conditions.
- Automatically activate the cooling fan.
- Display temperature and cooling status.
- Improve battery temperature management.
- Demonstrate an embedded-system solution for EV applications.

## 🛠️ Components Used

| Component | Purpose |
|---|---|
| Arduino Nano | Main controller |
| Temperature Sensor (DS18B20)* | Temperature monitoring |
| Relay Module | Fan switching |
| DC Cooling Fan | Cooling mechanism |
| 16×2 LCD Display | Temperature and status display |
| Jumper Wires | Circuit connections |
| Power Supply | Powering the system |

*Verify the sensor model against your actual hardware before publishing.*

## ⚙️ Working Principle

1. The temperature sensor continuously measures the battery temperature.
2. The Arduino receives and processes the temperature readings.
3. The system compares the temperature with predefined thresholds.
4. When the temperature reaches the upper threshold
