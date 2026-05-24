# IoT Smart Lamp 

A hardware-software complex for smart lighting with Wi-Fi support, infrared control, and an automation system based on ambient light levels.

![IoT Smart Lamp Preview](images/lamp_preview.jpg)

---

## Project Structure

The project is organized as a monorepo consisting of three main modules:

- `arduino_firmware/` — firmware (C++) for the ESP8266 microcontroller.
- `backend/` — Node.js + Express server responsible for business logic, SQLite database interaction, and automation.
- `frontend/` — client web application (Vanilla JS, HTML, CSS) for lamp control and analytics dashboard.

---

## Hardware Components

![Hardware Assembly Components](images/hardware_assembly_numbered.jpg)

**Assembly Legend:**
1. **AC/DC Power Supply (5V)** — converts 220V mains voltage to 5V DC for the system.
2. **Wemos D1 mini (ESP8266)** — the core microcontroller handling Wi-Fi, server logic, and LED control.
3. **VS1838B IR Receiver** — captures signals from the infrared remote control.
4. **Photoresistor (Light Sensor)** — analog sensor for real-time ambient light measurement (used for Auto Night Mode).
5. **WS2812B LED Strip** — addressable RGB LEDs.
6. **Electrolytic Capacitor** — smooths voltage spikes and drops to ensure stable LED operation.

**Internal Mounting:**
![Internal Mounting](images/internal_mounting.jpg)

---

## Features

- Wi-Fi lamp control
- Infrared remote control support
- Automatic brightness adjustment based on ambient light
- Real-time analytics dashboard
- Preset management
- SQLite database integration

---

## Deployment Instructions

### 1. Microcontroller (ESP8266)

1. Open the firmware file from the `arduino_firmware/` folder in the Arduino IDE.
2. Install the required libraries:
   - `FastLED`
   - `IRremoteESP8266`
3. Select the **LOLIN(WEMOS) D1 R2 & mini** board.
4. Upload the firmware to the ESP8266.
5. After booting, the microcontroller will create a Wi-Fi Access Point named `smart-lamp`.

---

### 2. Backend Server (Node.js)

Make sure Node.js is installed on your computer.

1. Open a terminal in the `backend/` folder.
2. Install dependencies:

```bash
npm install
```

3. Start the server:

```bash
node server.js
```

The server will start on port 3000, and the `lamp.db` database will be created automatically.

---

### 3. Frontend Client

1. Connect your computer to the `smart-lamp` Wi-Fi network (or ensure that the ESP8266 and the computer are on the same local network).
2. Open the `index.html` file from the `frontend/` folder in any modern web browser.

---

## Technologies Used

**Hardware:**
- ESP8266 (Wemos D1 mini)
- WS2812B LED Strip
- VS1838B IR Receiver
- Photoresistor

**Software:**
- Arduino C++
- Node.js & Express.js
- SQLite
- HTML5, CSS3, Vanilla JavaScript

---

## Authors

This project was developed as a coursework assignment.
**Developers:** Tetiana Danylo, Anna Abramiak