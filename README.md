# door-bazaar
# Door Bazaar Checklist

**Pack Smart. Go Smart.**

An IoT-based smart school bag checklist system built with **NodeMCU (ESP8266)** and a **16x2 I2C LCD** to help students pack the right textbooks, notebooks, and daily essentials according to their school timetable—and alert parents automatically if anything is missing.

---

## Problem Statement

School students frequently forget subject textbooks, notebooks, lunch boxes, water bottles, or ID cards while rushing in the morning. **Door Bazaar Checklist** turns daily bag packing into a guided routine synced between a mobile interface and a doorway LCD display.

---

## Key Features

- **Timetable-Driven Checklist:** Add subjects for Monday through Sunday and map each subject to its required textbooks and notebooks, plus everyday essentials (ID card, water bottle, lunch box).
- **Live 16x2 I2C LCD Display:** Syncs over Wi-Fi in real time to show the packed item count (`PACKED: X/Y`) and scroll through any missing items at the door.
- **Offline-First Architecture:** The NodeMCU creates its own Wi-Fi Access Point (`DoorBazar`), so the checklist, LCD, and parent receiver work reliably without internet or school Wi-Fi.
- **Parent Voice Call Alerts (English + Hindi):** A dedicated receiver view (`/parent`) rings with an incoming-call interface and speaks missing-item reminders aloud using browser Text-to-Speech.
- **Student Account Profile:** Saves school name, student name, and parent phone number on the device to personalize voice announcements.
- **Mobile-First UI:** Includes progress tracking, one-tap checklist sharing, and timetable reference photo selection.

---

## Hardware Components

- **NodeMCU ESP8266** (Wi-Fi microcontroller)
- **16x2 LCD Display** soldered with an **I2C Adapter** (`PCF8574T` / `PCF8574AT`)
- Jumper wires & micro-USB data cable

### Wiring Connections

| 16x2 I2C LCD Pin | NodeMCU Pin | Function |
| :--- | :--- | :--- |
| `VCC` | `Vin` (5V) | Power & backlight |
| `GND` | `GND` | Ground |
| `SDA` | `D2` (`GPIO4`) | I2C Data |
| `SCL` | `D1` (`GPIO5`) | I2C Clock |

> **Note:** Default I2C address is `0x27` for `PCF8574T` (or `0x3F` for `PCF8574AT`). Adjust the blue potentiometer on the back of the I2C adapter if no text appears.

---

## Project Structure

```text
door-bazaar/
├── Door_Bazaar_NodeMCU_Updated/   # Main ESP8266 firmware, mobile checklist UI & parent receiver
├── doorbazaar3D/                  # 3D interface and interactive prototype assets
├── lcd/                           # I2C scanner and standalone 16x2 LCD test sketches
└── .gitignore
```

---

## Quick Start

### 1. Upload Firmware to NodeMCU
1. Open the `.ino` sketch inside `Door_Bazaar_NodeMCU_Updated/` using **Arduino IDE**.
2. Install the **ESP8266 Board Package** and the **`LiquidCrystal_I2C`** library.
3. Verify `LCD_ADDR` (`0x27` or `0x3F`), select your NodeMCU board and COM port, and click **Upload**.
4. Confirm the LCD displays `Door Bazaar` and `192.168.4.1`.

### 2. Use the Student & Parent Interfaces
1. Turn off Mobile Data briefly and connect your phone to the Wi-Fi network:
   - **SSID:** `DoorBazar`
   - **Password:** `12345678`
2. Open **`http://192.168.4.1`** in Chrome or Safari to set up the timetable, student account, and pack items.
3. *(Optional two-phone demo)* Connect a second phone to `DoorBazar`, open **`http://192.168.4.1/parent`**, and enable audio to receive live voice reminders.

---

## Future Scope

- **Android App (APK):** Package the mobile interface using Capacitor for native notifications and offline installation.
- **Timetable OCR:** Automatically read school subjects from an uploaded timetable photo.
- **Cloud & Cellular Calling:** Connect to cloud voice APIs (such as Exotel, Plivo, or CallMeBot) with scheduled nightly reminders.
- **Automated Door Trigger:** Add an ultrasonic or IR sensor at the doorway to trigger missing-item alerts as the student steps out.

---

## Author

**Samiksha Satre**  
GitHub: [@samikshasatre](https://github.com/samikshasatre)
