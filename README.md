# ☁️ Cloud-Connected Environmental Data Logger with Excel Reporting

<p align="center">
  <img src="block_diagram.png" alt="System Block Diagram" width="800"/>
</p>

<p align="center">
  <a href="#"><img src="https://img.shields.io/badge/Platform-ThingSpeak-9b59b6?style=flat-square&logo=mathworks" alt="ThingSpeak"/></a>
  <a href="#"><img src="https://img.shields.io/badge/MCU-LPC2148-2c3e50?style=flat-square&logo=arm" alt="LPC2148"/></a>
  <a href="#"><img src="https://img.shields.io/badge/Language-Embedded%20C-blue?style=flat-square&logo=c" alt="Embedded C"/></a>
  <a href="#"><img src="https://img.shields.io/badge/IDE-Keil%20μVision-0091BD?style=flat-square&logo=arm" alt="Keil"/></a>
  <a href="#"><img src="https://img.shields.io/badge/Status-Complete-brightgreen?style=flat-square" alt="Status"/></a>
</p>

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
- [Future Scope](#-future-scope)
- [Troubleshooting](#-troubleshooting)
- [References](#-references)

---

## 🎯 Overview

An **IoT-based environmental monitoring system** built around the **NXP LPC2148** ARM7 microcontroller. The system continuously measures ambient **temperature** (via LM35) and detects **gas/smoke** presence (via MQ-2), transmits data to the **ThingSpeak IoT cloud** via Wi-Fi (ESP01), and provides local feedback through an LCD and buzzer alerts. All threshold setpoints are persistently stored in external EEPROM (AT24C256) to survive power cycles.

> **Key Highlight:** Data can be exported from ThingSpeak in **Excel format** for reporting, analysis, and documentation.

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

```
┌─────────────────┐     ┌─────────────────────────────────────┐     ┌──────────────────┐
│  INPUT SENSORS  │     │         LPC2148 (ARM7)              │     │ OUTPUT & ALERTS  │
├─────────────────┤     ├─────────────────────────────────────┤     ├──────────────────┤
│ LM35 (Analog)   │────▶│ • On-Chip 10-bit ADC                │────▶│ 16×2 LCD Display │
│ MQ-2 (Digital)  │────▶│ • UART0 → ESP01 Wi-Fi               │────▶│ Buzzer Alert     │
│ 4×4 Keypad      │────▶│ • I2C → AT24C256 EEPROM             │     └──────────────────┘
│ Switch (INT)    │────▶│ • External Interrupt (EINT)         │              │
└─────────────────┘     │ • GPIO → LCD, Buzzer, Keypad        │              │
                        └─────────────────────────────────────┘              │
                                    │                                          │
                                    ▼                                          ▼
                        ┌─────────────────────┐                   ┌─────────────────────┐
                        │   ESP01 Wi-Fi       │                   │   AT24C256 EEPROM   │
                        │   (UART Interface)  │                   │   (I2C Interface)   │
                        └──────────┬──────────┘                   └─────────────────────┘
                                   │
                                   ▼ HTTP GET
                        ┌─────────────────────┐
                        │   ThingSpeak Cloud  │
                        │  • Data Logging      │
                        │  • Visualization    │
                        │  • Excel Export     │
                        └─────────────────────┘
```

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
| EEPROM | **AT24C256** (32KB, I2C) | Non-volatile setpoint storage |
| Interface Cable | **DB-9 / USB-UART Converter** | PC debugging and programming |
| Alert Device | **Buzzer** | Audible threshold alarm |
| Power Supply | **5V DC Regulated** | System power |

---

## 💻 Software Requirements

- **Keil μVision IDE** with ARM Compiler
- **Flash Magic** — for HEX file programming via UART
- **HyperTerminal / PuTTY / Tera Term** — for UART debugging
- **ThingSpeak Account** — [https://thingspeak.com](https://thingspeak.com)
- **Device Drivers:** LCD, Keypad, Delay, I2C, UART, ADC, ESP01

---

## 🔌 Pin Connections

### LPC2148 Pin Mapping

| Peripheral | LPC2148 Pin | Direction | Connected To |
|------------|-------------|-----------|--------------|
| **ADC** | P0.28 (AD0.1) | Input | LM35 Vout |
| **Digital IN** | P0.X (GPIO) | Input | MQ-2 Digital Out |
| **I2C SDA** | P0.3 (SDA) | Bidirectional | AT24C256 SDA |
| **I2C SCL** | P0.2 (SCL) | Output | AT24C256 SCL |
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

> **Note:** Replace `P0.X` with your specific GPIO assignment based on board availability.

---

## 📁 Project Structure

```
Environmental-Data-Logger/
│
├── 📂 drivers/                 # Hardware abstraction layer
│   ├── lcd.c / lcd.h           # 16×2 LCD driver (4-bit/8-bit mode)
│   ├── keypad.c / keypad.h     # 4×4 matrix keypad driver
│   ├── delay.c / delay.h       # Software delay routines
│   ├── i2c.c / i2c.h           # I2C master driver for EEPROM
│   ├── uart.c / uart.h         # UART0/UART1 driver
│   ├── adc.c / adc.h           # On-chip ADC driver
│   └── esp01.c / esp01.h       # ESP01 Wi-Fi AT command driver
│
├── 📂 main/
│   └── main.c                  # Application logic & state machine
│
├── 📂 docs/
│   ├── block_diagram.png       # System architecture diagram
│   └── circuit_diagram.pdf     # Full schematic (optional)
│
├── 📂 references/
│   └── esp01_at_commands.pdf   # ESP01 AT command reference
│
├── README.md                   # This file
└── .gitignore
```

---

## 🚀 Getting Started

### 1. Clone the Repository
```bash
git clone https://github.com/yourusername/Environmental-Data-Logger.git
cd Environmental-Data-Logger
```

### 2. Hardware Setup
1. Connect all sensors and modules as per the [Pin Connections](#-pin-connections) table.
2. Ensure the **ESP01** is powered with a dedicated 3.3V regulator (do not power from LPC2148 VCC).
3. Connect **USB-UART** converter to UART1 for debugging.

### 3. Keil Project Configuration
1. Open **Keil μVision** → `Project` → `New μVision Project`.
2. Select **NXP → LPC2148** as the target device.
3. Add all `.c` files from the `drivers/` folder to the project.
4. Configure **Target Options**:
   - **Crystal Frequency:** 12 MHz
   - **Memory Model:** Small
   - **Code Generation:** ARM
5. Build the project (`F7`) and generate the `.hex` file.

### 4. Flash Programming
1. Open **Flash Magic**.
2. Select **Device:** LPC2148, **COM Port:** your USB-UART port.
3. Load the generated `.hex` file.
4. Check **"Erase blocks used by Hex File"** and click **Start**.

### 5. Peripherals Verification (Step-by-Step)

| Step | Test | Expected Result |
|------|------|-----------------|
| 1 | LCD standalone | Display character, string, and integer constants |
| 2 | Keypad standalone | Display pressed key values on LCD |
| 3 | UART standalone | Transmit string on HyperTerminal |
| 4 | UART Interrupt | Receive data correctly via interrupt handler |
| 5 | EEPROM | Write N bytes, read back, and display on LCD |
| 6 | External Interrupt | Toggle LED/buzzer on switch press |
| 7 | LM35 + ADC | Read temperature and display on LCD |
| 8 | MQ-2 | Detect gas presence (digital HIGH/LOW) |
| 9 | ESP01 (Terminal) | Send AT commands, verify `OK` response |
| 10 | ESP01 + Cloud | Send constant data to ThingSpeak channel |

---

## ☁️ ThingSpeak Cloud Setup

### Create a Channel
1. Sign up at [https://thingspeak.com](https://thingspeak.com).
2. Create a **New Channel** with the following fields:
   - **Field 1:** Temperature (°C)
   - **Field 2:** Gas Status (0 = Safe, 1 = Leak Detected)
3. Note down your **Channel ID** and **Write API Key**.

### Update Firmware
In `esp01.c`, configure your credentials:
```c
#define WIFI_SSID       "Your_WiFi_SSID"
#define WIFI_PASSWORD   "Your_WiFi_Password"
#define THINGSPEAK_API  "Your_Write_API_Key"
#define THINGSPEAK_HOST "api.thingspeak.com"
```

### Data Upload Logic
```c
// Upload every 3 minutes OR immediately on threshold breach
if (minutes_elapsed >= 3 || temp > setpoint || gas_detected) {
    esp01_send_thingspeak(temperature, gas_status);
}
```

### Excel Export
1. Navigate to your ThingSpeak channel.
2. Go to **Data Import / Export** → **Export**.
3. Select **CSV** or **Excel** format and date range.
4. Download for offline analysis and reporting.

---

## ⚙️ Working Principle

### Normal Operation Mode
```
┌─────────────┐    ┌──────────────┐    ┌─────────────┐    ┌──────────────┐
│   START     │───▶│ Initialize   │───▶│ Read EEPROM │───▶│   Main Loop  │
│             │    │ Peripherals  │    │ Setpoints   │    │              │
└─────────────┘    └──────────────┘    └─────────────┘    └──────┬───────┘
                                                                 │
                    ┌────────────────────────────────────────────┘
                    ▼
        ┌───────────────────────┐
        │ Read LM35 (ADC)       │
        │ Read MQ-2 (Digital)   │
        │ Display on LCD        │
        └───────────┬───────────┘
                    │
        ┌───────────▼───────────┐
        │ Temp > Setpoint OR    │
        │ Gas Detected ?        │
        └───────────┬───────────┘
              Yes / │ \ No
                 ▼     ▼
        ┌──────────┐  ┌────────────────────────┐
        │  ALERT   │  │ 3 min elapsed?           │
        │ Buzzer   │  │ Yes → Upload to Cloud  │
        │ ON/OFF   │  │ No  → Continue Loop    │
        └──────────┘  └────────────────────────┘
```

### Interrupt Service (Setpoint Edit)
```
Switch Pressed (EINT0)
        │
        ▼
┌───────────────────┐
│ Stop Main Loop    │
│ Display Menu      │
│ Accept Keypad     │
│ New Setpoint      │
│ Save to EEPROM    │
│ Resume Main Loop  │
└───────────────────┘
```

---

## 🔮 Future Scope

- [ ] **Cloud-Based Setpoint Update:** Modify temperature thresholds remotely via ThingSpeak TalkBack or MQTT.
- [ ] **RTC Integration:** Add DS1307/DS3231 for timestamped data logging.
- [ ] **OLED Upgrade:** Replace 16×2 LCD with 0.96″ I2C OLED for richer UI.
- [ ] **Multi-Node Mesh:** Deploy multiple sensor nodes with ESP-NOW or LoRa.
- [ ] **Mobile App:** Build Android/iOS app for real-time monitoring.
- [ ] **SD Card Logging:** Local backup of all sensor data on microSD.
- [ ] **OTA Updates:** Firmware over-the-air via ESP01.

---

## 🛠️ Troubleshooting

| Problem | Possible Cause | Solution |
|---------|-------------|----------|
| LCD shows garbage | Contrast not set | Adjust 10K potentiometer on VEE pin |
| ESP01 not responding | Insufficient 3.3V current | Use external 3.3V regulator (≥500mA) |
| Temperature reading erratic | ADC noise | Add 100nF capacitor across LM35 output |
| EEPROM write fail | I2C pull-ups missing | Add 4.7kΩ pull-ups on SDA and SCL |
| Buzzer always ON | Wrong GPIO logic | Verify active-high vs active-low configuration |
| Cloud upload fails | Wi-Fi credentials wrong | Re-check SSID, password, and API key |

---

## 📚 References

- [LPC2148 User Manual (UM10139)](https://www.nxp.com/docs/en/user-guide/UM10139.pdf)
- [LM35 Datasheet (Texas Instruments)](https://www.ti.com/lit/ds/symlink/lm35.pdf)
- [MQ-2 Gas Sensor Datasheet](https://www.pololu.com/file/0J309/MQ2.pdf)
- [AT24C256 EEPROM Datasheet](https://ww1.microchip.com/downloads/en/DeviceDoc/doc0670.pdf)
- [ESP01 AT Command Set](https://docs.espressif.com/projects/esp-at/en/latest/AT_Command_Set/)
- [ThingSpeak API Documentation](https://www.mathworks.com/help/thingspeak/)

---

## 📝 License

This project is licensed under the **MIT License**. See [LICENSE](LICENSE) for details.

---

<p align="center">
  <b>Built with ❤️ for IoT & Embedded Systems Learning</b><br/>
  <sub>LPC2148 · ARM7 · ThingSpeak · Embedded C</sub>
</p>
