# 🚀 ARDUINO UNO + NEO-6M GPS MODULE
## VERSION 1.0 — GPS Data Acquisition

This is Version 1.0 of my GPS interfacing project using an **Arduino UNO and NEO-6M GPS module**. The code uses the TinyGPSPlus library to decode GPS data and display real-time location information through the Serial Monitor.


https://github.com/user-attachments/assets/468723a1-322d-4c0f-bc98-3c75cf06823f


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

# 🚀 VERSION 2.0 — ESP32 + NEO-6M Live Cloud Tracker (GeoLinker)

Building on Version 1.0, this upgrade moves from basic Arduino UNO Serial Monitor logging to **real-time cloud GPS tracking** using an **ESP32** and the **CircuitDigest Cloud GeoLinker** platform. It supports live map visualization, offline waypoint buffering, auto-reconnect, and onboard LED status feedback for outdoor field testing.

---



https://github.com/user-attachments/assets/805c84dd-2c0b-495a-8edb-bdb42904970d





## 🔌 Connection Diagram

![ESP32 NEO-6M Connection Diagram](Connection_Diagram.png)

| NEO-6M GPS Pin | ESP32 Pin |
| :--- | :--- |
| **VCC** | `3.3V` / `5V` *(check module rating)* |
| **GND** | `GND` |
| **TX** | `GPIO 16 (RX)` |
| **RX** | `GPIO 17 (TX)` |

---

## 📊 Outdoor Field Test Results (`ESP-32_Tracker`)

Tested outdoors on **25 Dec 2026** via the GeoLinker GPS Visualizer:

| Metric | Value |
| :--- | :--- |
| **Device ID** | `ESP-32_Tracker` |
| **Total Distance** | 0.71 km |
| **Duration** | 21 min |
| **Waypoints Logged** | 104 pts |
| **Average Speed** | 2.03 km/h |
| **Max Speed** | 20.29 km/h |

---

## 🗺️ Live Dashboard & Route Snapshots

### Route Overview
![GeoLinker Route View 1](Esp32_Tracker_view1.png)

### Area & Map Context
![GeoLinker Map View 2](Esp32_Tracker_view2.png)

### Zoomed Waypoint Tracking
![GeoLinker Waypoints View 3](Esp32_Tracker_view3.png)


### 📱 Mobile View
![Mobile View 1](ESP32_GSM_Tracker_Mobileview1.png)
![Mobile View 2](ESP32_GSM_Tracker_Mobileview2.png)


## 💡 Onboard LED Status Indicators (GPIO 2)

Helpful for checking tracker status outdoors without a laptop:

| LED Pattern | Meaning |
| :--- | :--- |
| **1 Quick Blink** | Location synced to GeoLinker Cloud |
| **2 Blinks** | Wi-Fi offline — waypoint saved in offline buffer |
| **3 Blinks** | GPS module error — check RX/TX wiring |
| **4 Blinks (at boot)** | Initial Wi-Fi connection failed (offline mode active) |

---

## 🛠️ Quick Setup Guide

1. Create a free account on [CircuitDigest Cloud (GeoLinker)](https://circuitdigest.cloud/geolinker) and generate your **API Key**.
2. Install the **GeoLinker** library in Arduino IDE.
3. Open the ESP32 `.ino` file from this repository and update `WIFI_SSID`, `WIFI_PASSWORD`, `API_KEY`, and `DEVICE_ID` inside the `Config` block.
4. Upload to the ESP32, take the module outdoors under an open sky, wait for the GPS lock, and monitor your live route on the GeoLinker dashboard.

---

## 🎥 Reference & Credits
* **Tutorial Video (Circuit Digest):** [https://youtu.be/vi_cIuxDpcA?si=TmHQ4P-eKOLoni6D]
* Dedicated website link: [https://circuitdigest.com/microcontroller-projects/simple-gps-tracker-using-esp32-visualize-data-on-map?utm_source=youtube&utm_medium=social&utm_campaign=simple-gps-tracker-using-esp32-visualize-data-on-map&utm_content=description]
* **Cloud Platform:** [CircuitDigest GeoLinker](https://circuitdigest.cloud/geolinker)
