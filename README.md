# Lab Activity: SPI Multi-Module Communication with ESP32

## 📌 Project Overview
This project demonstrates the implementation of the **Serial Peripheral Interface (SPI)** protocol using an **ESP32** microcontroller. The objective of this lab was to interface multiple SPI slave devices on a shared bus and manage data collisions using dedicated **Chip Select (CS)** pins.

### The System Logic:
1.  **RFID Reader (RC522):** Acts as the primary input device, scanning for 13.56MHz Mifare tags.
2.  **LED Matrix (MAX7219):** Acts as the output device, providing visual feedback (an "X" pattern) upon a successful tag read.

---

## 🛠️ Hardware Components
* **Microcontroller:** ESP32 DevKit V1
* **Input Module:** RFID-RC522 Reader/Writer
* **Output Module:** MAX7219 8x8 LED Dot Matrix
* **Tags:** Mifare 1KB Card and Key Fob

---

## 🔌 SPI Pin Configuration
In an SPI setup, the **SCK**, **MOSI**, and **MISO** lines are shared. The **CS** pins are unique to each device to prevent data contention.

| SPI Function | ESP32 Pin | RC522 (RFID) | MAX7219 (Matrix) |
| :--- | :--- | :--- | :--- |
| **3.3V** | 3V3 | VCC | - |
| **5V** | VIN | - | VCC |
| **GND** | GND | GND | GND |
| **SCK (Clock)** | GPIO 18 | SCK | CLK |
| **MOSI (Data Out)** | GPIO 23 | MOSI | DIN |
| **MISO (Data In)** | GPIO 19 | MISO | - |
| **CS / SS (Select)**| **GPIO 5** | SDA (SS) | - |
| **CS / SS (Select)**| **GPIO 4** | - | CS (LOAD) |
| **RST (Reset)** | GPIO 22 | RST | - |

---

## ⚙️ Key Technical Features
* **Manual CS Management:** The code explicitly toggles the CS pins `HIGH` and `LOW` to ensure that only one device is active on the SPI bus at any given time.
* **Antenna Gain Optimization:** The RC522 antenna gain is set to `RxGain_max` to ensure reliable tag detection through the shared SPI bus overhead.
* **Hardware Abstraction:** Utilizes the `MD_MAX72XX` library for efficient LED matrix control on the Xtensa (ESP32) architecture.

---

## 📂 Repository Contents
* `SPI_MultiModule_System.ino`: The main Arduino sketch implementing the RFID-to-Matrix logic.
* `README.md`: Project documentation.

---

## 📚 Required Libraries
* `MFRC522` by GithubCommunity
* `MD_MAX72XX` by MajicDesigns

---

## 👨‍💻 Author
**Wayne** Third-Year Student | Mindanao State University - Iligan Institute of Technology 
Date: March 2026