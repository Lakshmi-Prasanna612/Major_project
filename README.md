# ☁️ Cloud-Connected Environmental Data Logger with Excel Reporting

&lt;p align="center"&gt;
  &lt;img src="https://img.shields.io/badge/Platform-ThingSpeak-9b59b6?style=flat-square&logo=mathworks" alt="ThingSpeak"/&gt;
  &lt;img src="https://img.shields.io/badge/MCU-LPC2148-2c3e50?style=flat-square&logo=arm" alt="LPC2148"/&gt;
  &lt;img src="https://img.shields.io/badge/Language-Embedded%20C-blue?style=flat-square&logo=c" alt="Embedded C"/&gt;
  &lt;img src="https://img.shields.io/badge/IDE-Keil%20μVision-0091BD?style=flat-square&logo=arm" alt="Keil"/&gt;
  &lt;img src="https://img.shields.io/badge/Status-Complete-brightgreen?style=flat-square" alt="Status"/&gt;
&lt;/p&gt;

&lt;p align="center"&gt;
  &lt;b&gt;IoT-based environmental monitoring system using ARM7 LPC2148, ESP01 Wi-Fi, and ThingSpeak Cloud&lt;/b&gt;
&lt;/p&gt;

---

## 📋 Table of Contents

- [Overview](#-overview)
- [Features](#-features)
- [System Architecture](#-system-architecture)
- [Hardware Requirements](#-hardware-requirements)
- [Software Requirements](#-software-requirements)
- [Pin Connections](#-pin-connections)
- [Project Structure](#-project-structure)
- [Getting Started](#-getting-started)
- [ThingSpeak Cloud Setup](#-thingspeak-cloud-setup)
- [Working Principle](#-working-principle)
- [Results & Output](#-results--output)
- [Future Scope](#-future-scope)
- [Troubleshooting](#-troubleshooting)
- [References](#-references)

---

## 🎯 Overview

An **IoT-based environmental monitoring system** built around the **NXP LPC2148** ARM7 microcontroller. The system continuously measures ambient **temperature** (via LM35) and detects **gas/smoke** presence (via MQ-2), transmits data to the **ThingSpeak IoT cloud** via Wi-Fi (ESP01), and provides local feedback through an LCD and buzzer alerts. All threshold setpoints are persistently stored in external EEPROM (AT24C256) to survive power cycles.

&gt; **Key Highlight:** Data can be exported from ThingSpeak in **Excel format** for reporting, analysis, and documentation.

---

## ✨ Features

| Feature | Description |
|---------|-------------|
| 🌡️ **Real-Time Temperature Monitoring** | LM35 analog output read via LPC2148 on-chip 10-bit ADC |
| 💨 **Gas/Smoke Detection** | MQ-2 digital output for leak detection and air quality alerts |
| ☁️ **Cloud Connectivity** | ESP01 Wi-Fi module pushes data to ThingSpeak every 3 minutes |
| 🔔 **Smart Alerts** | Buzzer turns ON/OFF with configurable delay when thresholds are breached |
| 💾 **Persistent Storage** | AT24C256 EEPROM stores temperature setpoints across power failures |
| 🖥️ **Local Display** | 16×2 LCD shows real-time temperature, gas status, and system state |
| ⌨️ **On-Device Configuration** | 4×4 keypad + interrupt switch for local setpoint modification |
| 📊 **Excel Reporting** | Export historical data from ThingSpeak cloud for analysis |

---

## 🏗️ System Architecture

&lt;p align="center"&gt;
  &lt;img src="assets/block_diagram.png" alt="System Block Diagram" width="900"/&gt;
&lt;/p&gt;
&lt;p align="center"&gt;&lt;i&gt;System Architecture Block Diagram — LPC2148 ARM7 Microcontroller with input sensors, output devices, storage, and cloud communication interfaces&lt;/i&gt;&lt;/p&gt;

---

## 🔧 Hardware Requirements

| Component | Model / Specification | Purpose |
|-----------|----------------------|---------|
| Microcontroller | **NXP LPC2148** (ARM7 TDMI-S) | Main processing unit |
| Temperature Sensor | **LM35** (Analog, 10mV/°C) | Ambient temperature sensing |
| Gas Sensor | **MQ-2** (Digital Output) | Smoke / LPG / CO detection |
| Display | **16×2 Character LCD** | Local data visualization |
| Input Device | **4×4 Matrix Keypad** | Setpoint entry and menu navigation |
| Interrupt Switch | **Push Button** | Trigger setpoint edit mode |
| Wi-Fi Module | **ESP01 (ESP8266)** | Cloud connectivity via UART |
| EEPROM | **AT24C256** (32KB, I²C) | Non-volatile setpoint storage |
| RTC | **DS1307 / DS3231** *(optional)* | Real-time timestamping |
| Interface Cable | **DB-9 / USB-UART Converter** | PC debugging and programming |
| Alert Device | **Buzzer** | Audible threshold alarm |
| Power Supply | **5V DC Regulated** | System power |

&gt; ⚠️ **Important:** ESP01 requires a **dedicated 3.3V regulator (≥500mA)**. Do not power directly from LPC2148 VCC.

---

## 💻 Software Requirements

- **Keil μVision IDE** with ARM Compiler
- **Flash Magic** — for HEX file programming via UART
- **HyperTerminal / PuTTY / Tera Term** — for UART debugging
- **ThingSpeak Account** — [https://thingspeak.com](https://thingspeak.com)
- **Device Drivers:** LCD, Keypad, Delay, I²C, UART, ADC, ESP01

---

## 🔌 Pin Connections

### LPC2148 Pin Mapping

| Peripheral | LPC2148 Pin | Direction | Connected To |
|------------|-------------|-----------|--------------|
| **ADC** | P0.28 (AD0.1) | Input | LM35 Vout |
| **Digital IN** | P0.X (GPIO) | Input | MQ-2 Digital Out |
| **I²C SDA** | P0.3 (SDA) | Bidirectional | AT24C256 SDA |
| **I²C SCL** | P0.2 (SCL) | Output | AT24C256 SCL |
| **UART0 TX** | P0.0 (TXD0) | Output | ESP01 RX |
| **UART0 RX** | P0.1 (RXD0) | Input | ESP01 TX |
| **UART1** | P0.8 / P0.9 | Bidirectional | DB-9 / USB-UART |
| **LCD Data** | P1.16 – P1.23 | Output | LCD D0 – D7 |
| **LCD RS** | P1.24 | Output | LCD RS |
| **LCD RW** | P1.25 | Output | LCD RW |
| **LCD EN** | P1.26 | Output | LCD EN |
| **Keypad Row** | P1.0 – P1.3 | Output | Keypad R1 – R4 |
| **Keypad Col** | P1.4 – P1.7 | Input | Keypad C1 – C4 |
| **Buzzer** | P0.X (GPIO) | Output | Buzzer (+) |
| **External INT** | P0.16 (EINT0) | Input | Push Switch |

&gt; **Note:** Replace `P0.X` with your specific GPIO assignment based on board availability.

---

## 📁 Project Structure
