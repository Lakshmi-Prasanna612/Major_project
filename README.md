# Major_project
Cloud-Connected Environmental Data Logger with Excel Reporting using LPC21xx Micro-C0ntroller - IoT-based temperature and gas/smoke monitoring system with ThingSpeak cloud integration
# Cloud-Connected Environmental Data Logger with Excel Reporting

## Overview

The **Cloud-Connected Environmental Data Logger with Excel Reporting** is an IoT-based embedded system developed using the **LPC2148 ARM7 Microcontroller**. The system continuously monitors environmental conditions by measuring temperature using the **LM35 sensor** and detecting gas/smoke using the **MQ-2 sensor**. The collected sensor data is displayed locally on an LCD and transmitted to the **ThingSpeak Cloud** through the **ESP-01 Wi-Fi module** for remote monitoring.

The project includes EEPROM-based storage for user-defined temperature setpoints, RTC support for timestamping, external interrupt-based configuration, buzzer alerts for abnormal conditions, and Excel-compatible cloud reporting for analysis and documentation. 0

---

## Features

- Real-time temperature monitoring
- Gas/Smoke leakage detection
- ThingSpeak cloud integration
- Wi-Fi communication using ESP-01
- Periodic temperature upload
- Instant gas leakage notification
- LCD display for live sensor values
- Keypad-based user interface
- EEPROM storage for temperature setpoint
- RTC support for date and time
- External interrupt for changing setpoint
- Buzzer alert for abnormal conditions
- Excel-compatible data reporting

---

## System Flow

                    +----------------------+
                    |     LM35 Sensor      |
                    +----------------------+
                               |
                               |
                    +----------------------+
                    |   MQ-2 Gas Sensor    |
                    +----------------------+
                               |
                               v
                  +---------------------------+
                  |                           |
                  |      LPC2148 ARM7 MCU     |
                  |                           |
                  +---------------------------+
                    |      |      |      |
                    |      |      |      |
                    |      |      |      |
                    |      |      |      +----------------+
                    |      |      |                       |
                    |      |      v                       v
                    |      |  +---------+         +---------------+
                    |      |  | Buzzer  |         |   ESP-01 WiFi |
                    |      |  +---------+         +---------------+
                    |      |                               |
                    |      |                               v
                    |      |                    +------------------+
                    |      |                    | ThingSpeak Cloud |
                    |      |                    +------------------+
                    |      |                               |
                    |      |                               v
                    |      |                    +------------------+
                    |      |                    | Excel Reporting  |
                    |      |                    +------------------+
                    |      |
                    |      +------------+
                    |                   |
                    v                   v
              +----------+      +---------------+
              | 16x2 LCD |      | AT24C256      |
              +----------+      | EEPROM        |
                                +---------------+
                                         ^
                                         |
                                 +---------------+
                                 |    Keypad     |
                                 +---------------+
                                         |
                                         v
                                  +-------------+
                                  |  DS1307 RTC |
                                  +-------------+


---

## Hardware Components

- LPC2148 ARM7 Microcontroller
- LM35 Temperature Sensor
- MQ-2 Gas/Smoke Sensor
- ESP-01 (ESP8266 Wi-Fi Module)
- AT24C256 EEPROM
- DS1307 RTC
- 16×2 LCD Display
- Matrix Keypad
- Push Button (External Interrupt)
- Buzzer
- USB-UART Converter

---

## Software Requirements

- Embedded C
- Keil µVision
- Flash Magic
- ThingSpeak Cloud

---

## Working

1. The LM35 sensor continuously measures temperature.
2. The MQ-2 sensor detects gas or smoke leakage.
3. LPC2148 reads both sensor values.
4. Sensor values are displayed on the LCD.
5. Temperature data is uploaded to ThingSpeak periodically.
6. Gas leakage is uploaded immediately when detected.
7. If the temperature exceeds the stored setpoint, the buzzer generates an alert.
8. Users can modify the temperature setpoint using the keypad.
9. The updated setpoint is stored in EEPROM.
10. RTC maintains accurate date and time information for logging.

---

## Technologies Used

- Embedded C
- ARM7 LPC2148
- UART
- I2C
- ADC
- EEPROM
- RTC
- ESP8266
- ThingSpeak IoT Platform

---

## Project Structure

```
Project/
│
├── main.c
├── adc.c
├── adc.h
├── lcd.c
├── lcd.h
├── keypad.c
├── keypad.h
├── uart.c
├── uart.h
├── i2c.c
├── i2c.h
├── rtc.c
├── rtc.h
├── esp01.c
├── esp01.h
├── smoke.c
├── eeprom.c
├── delay.c
├── delay.h
└── README.md
```

---

## Applications

- Environmental Monitoring
- Industrial Safety
- Smart Agriculture
- Warehouse Monitoring
- Factory Automation
- Chemical Storage
- Smart Buildings
- Home Safety Systems

---

## Future Scope

- Remote setpoint update from cloud
- Mobile application support
- MQTT protocol integration
- Email/SMS alerts
- Multiple sensor support
- Secure cloud communication
- Advanced data analytics dashboard

---

## Author

**Lakshmi Prasanna Anyalapu**



### Skills

Embedded C • ARM7 • LPC2148 • UART • I2C • ADC • EEPROM • RTC • ESP8266 • IoT • ThingSpeak
