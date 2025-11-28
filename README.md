# 📌 RFID Attendance System (ESP32 + RFID + Google Sheets)

The **RFID Attendance System** is a smart attendance-tracking solution built using **ESP32**, **MFRC522 RFID module**, and **Google Sheets** as a cloud database.
It automatically records **Name / Reg_ID / Date / Entry Time / Exit Time** every time a registered card is tapped.

This project is ideal for clubs, classrooms, labs, offices, and any environment that requires automated attendance logging.

---

## 🚀 Features

* RFID-based automatic attendance
* WiFi-enabled ESP32 backend
* Google Apps Script integration (no server required)
* Entry & Exit time tracking
* Google Sheet as a live database
* Real-time Serial Monitor output
* Fault-tolerant reading (no duplicates within seconds)
* Clean code structure with comments

---

## 🛠️ Hardware Requirements

* ESP32 Dev Board
* MFRC522 RFID Module
* Jumper Wires
* Breadboard (Half size is enough)
* Optional: Buzzer + LED Indicators

---

## 📝 How It Works

1. Student taps RFID card
2. ESP32 reads UID
3. UID is matched with **Name & Reg_ID**
4. Data is sent to Google Apps Script
5. Apps Script inserts:

   * Date
   * Entry Time
   * Exit Time (if entry exists)
6. Sheet updates in real-time

---
## 📊 Attendance Format

| Name   | Reg_ID | Date       | Entry Time | Exit Time |
| ------ | ------ | ---------- | ---------- | --------- |
| Shohan | 37     | 2025-11-21 | 02:32:12   | 02:55:40  |

---

## 🧩 Known Issues & Fixes

* **Authentication failed for write** → Check 3.3V pin and wiring
* **Exit time not updating** → Use final updated Google Script
* **Multiple duplicate entries** → Debounce logic added

---

## 🤝 Contributing

Pull requests are welcome!
If you find a bug or want a new feature, open an issue.

---

## 📜 License

This project is open-source under the **MIT License**.

---

## 🧑‍💻 Author

**Nazmus Sakib Shohan**
RFID Attendance System Developer | CSE Student

---
