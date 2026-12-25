# 🚀 ARDUINO UNO + NEO-6M GPS MODULE
## VERSION 1.0 — GPS Data Acquisition

This is Version 1.0 of my GPS interfacing project using an **Arduino UNO and NEO-6M GPS module**. The code uses the TinyGPSPlus library to decode GPS data and display real-time location information through the Serial Monitor.

### 🔌 Hardware Connections

| NEO-6M GPS Module | Arduino UNO |
|---|---|
| VCC | 5V |
| GND | GND |
| TX | Digital Pin 4 (D4) |
| RX | NOT CONNECTED (Floating) |

**⚠️ Important:** The GPS module's RX pin is intentionally left unconnected. Arduino UNO operates with 5V logic, which may damage the NEO-6M module's RX input without proper voltage-level conversion.

### ⚙️ Features
- GPS latitude and longitude acquisition.
- Altitude measurement (meters).
- Satellite count monitoring.
- GPS fix status detection.
- IST time conversion (UTC + 5:30).
- Direct Google Maps location link.
- Non-blocking operation using `millis()`.

### 📚 Required Library
- **TinyGPSPlus** by Mikal Hart.
- SoftwareSerial (Arduino library).

### 🖥️ Serial Monitor
- Baud Rate: 9600
- GPS Baud Rate: 9600
- Recommended environment: Open sky for GPS satellite acquisition.

### 📌 Project Information
- **Platform:** Arduino UNO
- **GPS Module:** NEO-6M
- **Version:** 1.0
- **Communication:** SoftwareSerial
- **Developed by:** Srijan Das

---
*Note: This is the initial GPS-only implementation. Additional project versions and functionalities will be added later.*
