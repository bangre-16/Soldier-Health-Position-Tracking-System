# Soldier Health & Position Tracking System

An Arduino-based IoT system designed to monitor a soldier's heart rate and track their real-time GPS location. In case of abnormal health conditions, the system automatically sends an emergency SMS containing the soldier's current location using a GSM module.

---

## 📌 Overview

The Soldier Health & Position Tracking System improves soldier safety by continuously monitoring vital health parameters and geographical location. The system combines a heartbeat sensor, GPS module, and GSM communication to provide real-time health monitoring and emergency alerts.

---

## ✨ Features

- Real-time heart rate monitoring
- Live GPS location tracking
- Automatic emergency SMS alerts
- Google Maps location sharing
- Portable and low-cost embedded system
- Arduino Uno based implementation

---

## 🛠 Components Used

- Arduino Uno
- GPS Module (NEO-6M)
- GSM Module (SIM800L/SIM900A)
- Heartbeat Sensor
- Breadboard
- Jumper Wires
- USB Cable
- Power Supply

---

## ⚙️ Working Principle

1. The heartbeat sensor continuously monitors the soldier's heart rate.
2. The GPS module acquires the current latitude and longitude.
3. Arduino Uno processes the sensor data.
4. If the heart rate crosses the predefined safety limits, the GSM module sends an emergency SMS.
5. The SMS contains the soldier's heart rate and a Google Maps link with the current location.

---

## 📂 Project Structure

```
Soldier-Health-Position-Tracking-System
│
├── Arduino_Code
│   └── SoldierHealthPositionTrackingSystem.ino
│
├── README.md
└── components.txt
```

---

## 💻 Software Used

- Arduino IDE
- Embedded C / Arduino Programming
- TinyGPS++ Library
- SoftwareSerial Library

---

## 🚀 Future Improvements

- Body Temperature Monitoring
- Blood Oxygen (SpO₂) Sensor
- Cloud-based IoT Dashboard
- Mobile Application
- LoRa Communication
- SOS Push Button
- Battery Monitoring

---

## 📄 License

This project is developed for educational and academic purposes.

---

## 👨‍💻 Author

Abhishek Babu Chandan, Darshan N S, Lohith Arasu, N Likhith

Bachelor of Engineering (Electrical & Electronics Engineering)
