# 🏠 Smart Hybrid Home Automation System using ESP32 & Blynk

## 📌 Overview
This project is a Smart Home Automation System built using the ESP32 microcontroller. It integrates multiple sensors and control methods to automate and manually control home appliances like lights and fans.

The system supports:
- Automatic control based on environment
- Manual control via mobile app (Blynk)
- IR Remote control
- Touch-based control

---

## ⚙️ Features

✅ Automatic Light Control using LDR + PIR  
✅ Temperature-based Fan Speed Control  
✅ Manual Control via Blynk App  
✅ IR Remote Control  
✅ Touch Sensor Control  
✅ Manual Override System  
✅ Real-time Monitoring  

---

## 🧠 Working Principle

### 🔄 Modes

**1. Automatic Mode**
- Light turns ON when:
  - Environment is dark (LDR)
  - Motion is detected (PIR)
- Fan speed adjusts based on temperature:
  - <25°C → OFF
  - 25–28°C → Speed 1
  - 28–31°C → Speed 2
  - 31–34°C → Speed 3
  - >34°C → Speed 4

**2. Manual Mode**
- Controlled via:
  - 📱 Blynk App
  - 🎮 IR Remote
  - ✋ Touch Sensor

**3. Manual Override**
- Overrides automatic mode for 10 seconds after user input

---

## 🧰 Components Used

- ESP32 Microcontroller  
- LDR Sensor  
- DHT22 Sensor  
- PIR Motion Sensor  
- IR Receiver + Remote  
- TTP223 Touch Sensor  
- 8-Channel Relay Module  
- Bulb (AC Load)  
- Fan (AC Load)  
- Capacitors (2.2µF, 3.3µF)  
- Jumper Wires  
- Perfboard  
- 5V Power Supply  

---

## 🖼️ Project Images

### 🔌 Complete Setup
![Setup](images/setup.jpg)

### 📡 Sensor Interface
![Sensors](images/sensors.jpg)

### ⚡ Fan Regulator Circuit
![Regulator](images/regulator.jpg)

---

## 🔧 Circuit Description

### Sensors:
- **DHT22** → Temperature measurement  
- **LDR** → Light intensity detection  
- **PIR** → Motion detection  
- **IR Receiver** → Remote input  
- **Touch Sensor** → Manual toggle  

### Output:
- Relay Module controls:
  - 💡 Light
  - 🌀 Fan (via capacitor regulator)

---

## 💻 Code

The complete ESP32 code is available in:


---

## 📱 Blynk Configuration

- Template Name: Smart Home  
- Virtual Pins:
  - V0 → Temperature
  - V1 → LDR
  - V2 → Motion
  - V3 → Fan Speed
  - V4 → Light State
  - V5 → Light Button
  - V8 → Mode Switch
  - V9 → Fan Speed Slider  

---

## ⚠️ Safety Note

⚡ This project involves AC power supply.  
Ensure proper insulation and handling while working with high voltage.

---

## 🚀 Future Improvements

- Voice Control (Google Assistant / Alexa)  
- Mobile Notifications  
- Energy Monitoring  
- AI-based automation  

---

## 👨‍💻 Team Members

- Karthik S Prabhu  
- Harish Ramesh Kumar  
- Harshit Vaish  

---

## 📜 License

This project is for educational purposes.