# RFID and Keypad Access Prototype

An ESP32 access-control demo using RFID, a keypad, a small display, and a servo. A local Python service handles the corresponding camera alert.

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
