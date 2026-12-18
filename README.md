# RFID and Keypad Access Prototype

An ESP32 access-control demo using RFID, a keypad, a small display, and a servo. A local Python service handles the corresponding camera alert.

**Full build guide:** wiring, parts list, firmware notes and bench photos are in the [complete RFID and Keypad Access Prototype guide on SMB Robotics](https://smbrobotic.com/robotics-build-guides/rfid-and-keypad-access-prototype/).

**Stage** · Firmware and services prototype

## System overview

```mermaid
flowchart TD
    n0["RFID or keypad input"] --> n1["ESP32 access decision"]
    n1["ESP32 access decision"] --> n2["Display and servo response"]
    n2["Display and servo response"] --> n3["Local camera alert service"]
```

## Project notes

- The controller records enrolled credentials locally and reports access state on the display.
- The separate Python service receives alert events and handles camera capture for the demonstration.

## Components

| Component | Use | Verified model or detail |
| --- | --- | --- |
| ESP32 DevKit | Local controller | PlatformIO esp32dev |
| MFRC522 | RFID reader | SPI interface |
| 4 × 3 matrix keypad | Keypad input | Pin arrays define four rows and three columns |
| 16 × 2 I2C LCD | Prompts and access result | Address 0x27 |
| Status LED and buzzer | Local feedback | Separate outputs |
| PWM servo | Original demonstrator output | Model unrecorded. The shareable bench copy leaves it inactive by default. |

## Pin assignments

| Board | Signal | Pin | Notes |
| --- | --- | --- | --- |
| ESP32 DevKit (esp32dev) | Status LED | GPIO15 | Output |
| ESP32 DevKit (esp32dev) | Buzzer | GPIO2 | Output |
| ESP32 DevKit (esp32dev) | Servo control | GPIO32 | PWM signal |
| ESP32 DevKit (esp32dev) | MFRC522 reset | GPIO4 | Reset signal |
| ESP32 DevKit (esp32dev) | MFRC522 chip select | GPIO5 | SPI chip-select signal |
| ESP32 DevKit (esp32dev) | MFRC522 SPI signals | Board default | Sketch calls SPI.begin() without explicit bus pin numbers. |
| ESP32 DevKit (esp32dev) | Keypad rows 1–4 | GPIO13, GPIO12, GPIO14, GPIO27 | Listed in array order |
| ESP32 DevKit (esp32dev) | Keypad columns 1–3 | GPIO26, GPIO25, GPIO33 | Listed in array order |
| ESP32 DevKit (esp32dev) | 16x2 LCD I2C bus | Board default | Address 0x27. SDA and SCL are not explicitly assigned in the application. |

## Setup and verification

1. Use an isolated bench setup with demo tags and a load-free servo or indicator.
2. With test values only, observe the display and servo response to each demo input.
3. Use mock alert events and a camera pointed at an empty test area when checking the separate Python service.

## Configuration notes

- This is a controlled access-control demonstration. Original credentials, private endpoints and integration configuration are excluded.

## Release notes

- The public copy is a bench-only RFID and keypad demonstration with empty lab placeholders and no remote alert endpoint. Keep it separate from live access control.

## Source files

- [source/platformio.ini](source/platformio.ini)
- [source/src/main.cpp](source/src/main.cpp)

## Built by SMB Robotics

This project was built and tested by [SMB Robotics](https://smbrobotic.com/), an engineering team in Pakistan. Browse more open builds in our [ESP32 project ideas we have actually built](https://smbrobotic.com/esp32-project-ideas/). Need a custom version? See our [custom robotics services](https://smbrobotic.com/custom-robotics-services/) and [custom PCB design services](https://smbrobotic.com/custom-pcb-design-services/).
