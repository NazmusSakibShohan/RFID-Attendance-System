# 📌 RFID Attendance System (ESP32 + RFID + Google Sheets)

A **smart, WiFi-enabled RFID attendance system** built using **ESP32**, **MFRC522 RFID module**, and **Google Sheets** as a real-time cloud database. The system automatically logs **Name, Reg_ID, Date, Entry Time, Exit Time**, and **Exit Count** whenever a registered RFID card is scanned.

This project is ideal for **universities, clubs, classrooms, labs, offices**, and any environment that requires **automated, paperless attendance tracking**.

---

## 🚀 Key Features

* RFID-based automatic attendance (tap & go)
* ESP32 with built-in WiFi
* Google Sheets as live cloud database (no backend server needed)
* Entry & Exit time tracking (same card, same day)
* Multiple exits counted per day
* Real-time Serial Monitor logs
* Debounce logic (prevents duplicate scans)
* Audible buzzer feedback
* Clean, modular, and well-commented code

---

## 🧠 System Overview

**Flow:**
![alt text](./RFID_Attendance_System/flow-chart.png)

1. User taps RFID card
2. ESP32 reads **Name** & **Reg_ID** from RFID memory blocks
3. ESP32 sends data via HTTPS to Google Apps Script
4. Apps Script updates Google Sheet in real time
5. Entry or Exit time is recorded automatically
---

## 🛠️ Hardware Requirements

* ESP32 Dev Board
* MFRC522 RFID Module
* RFID Cards / Tags (MIFARE Classic)
* Jumper Wires
* Breadboard
* Active LOW Buzzer (optional)
* LED indicators (optional)

---

## 🔌 Pin Connections

| MFRC522 | ESP32   |
| ------- | ------- |
| SDA     | GPIO 21 |
| RST     | GPIO 22 |
| MOSI    | GPIO 23 |
| MISO    | GPIO 19 |
| SCK     | GPIO 18 |
| 3.3V    | 3.3V    |
| GND     | GND     |

| Buzzer | ESP32   |
| ------ | ------- |
| VCC   | 3.3V  |
| I/O | GPIO 15 |
| GND  | GND     |

⚠️ **Important:** MFRC522 works only on **3.3V**, not 5V.

---

## 🗂️ Google Sheet Structure

| Name   | Reg_ID | Date       | Entry Time  | Exit Time   | No of Exit Time |
| ------ | ------ | ---------- | ----------- | ----------- | --------------- |
| Shohan | 37     | 2025-11-21 | 02:32:12 AM | 02:55:40 AM | 1               |

---

## 📜 Google Apps Script Features

* Auto-creates headers if missing
* Asia/Dhaka timezone support
* First scan → Entry Time
* Next scans → Exit Time update
* Exit count tracking
* Prevents duplicate rows for same day
* AM/PM formatted time

---

## 💻 Firmware Structure

### 1️⃣ RFID Card Writer Code

Used to **store Name & Reg_ID** into RFID card memory blocks.

**Memory Blocks Used:**
* Block 4 → Name
* Block 5 → Reg_ID

**Serial Commands:**
* `NAME:John Doe`
* `ID:37`
* `WRITE`
* `STATUS`
* `CLEAR`
* `TEST`
* `HELP`

---

### 2️⃣ Main Attendance Code (ESP32)

* Reads RFID card data
* Connects to WiFi
* Sends HTTPS GET request to Google Apps Script
* Buzzer feedback on scan
* 3-second debounce protection

---

## 🌐 Network & Security

* Uses `WiFiClientSecure`
* HTTPS communication
* `setInsecure()` used for testing
* URL encoding for safe data transfer

> 🔒 For production, SSL certificate pinning is recommended.

---

## 🧪 Known Issues & Fixes

| Issue                  | Solution                    |
| ---------------------- | --------------------------- |
| Authentication failed  | Check 3.3V power & wiring   |
| Exit time not updating | Use latest Apps Script      |
| Duplicate scans        | Debounce logic added        |
| Garbled text           | Ensure printable ASCII only |

---

## 📈 Possible Enhancements

* OLED/LCD display
* Firebase / MySQL backend
* Admin dashboard
* Student photo linking
* Card UID encryption
* Mobile app integration

---

## 🤝 Contributing

Pull requests are welcome!

* Fork the repo
* Create a feature branch
* Commit your changes
* Open a Pull Request

---

## 📜 License

This project is licensed under the **MIT License**.

---

## 🧑‍💻 Author

**Nazmus Sakib Shohan**
CSE Student | IoT & Embedded Systems Enthusiast
RFID Attendance System Developer

---

⭐ If you find this project useful, don’t forget to **star the repository**!
