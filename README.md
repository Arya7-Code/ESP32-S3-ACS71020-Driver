
# ESP32-S3 ACS71020 Power Monitor Driver

A native, production-grade C driver for the **Allegro ACS71020 Energy Monitoring IC** built using the **ESP-IDF v6.0.2** framework. This driver eliminates Arduino dependencies, utilizing ESP-IDF's native `i2c_master` component driver layer.

---

## ⚡ Features
* Reads **RMS Voltage (V)** and **RMS Current (A)**.
* Measures **Active Power (W)**, **Apparent Power (VA)**, and **Reactive Power (VAR)**.
* Tracks **Power Factor** using native compiler bitfield sign extensions.
* Provides a startup boot-time register dump for easy hardware troubleshooting.

---

## 🔌 Hardware Setup

* **Microcontroller:** ESP32-S3
* **SDA Pin:** GPIO 8
* **SCL Pin:** GPIO 9
* **I2C Address:** 0x61
* **Bus Speed:** 100 kHz (Standard)

---

## 📁 Project Structure

```text
├── main/
│   ├── CMakeLists.txt      # Component build rules
│   ├── main.c              # Main loop and measurement printing
│   ├── acs71020.c          # I2C communications and math functions
│   └── acs71020.h          # Bitfield structures and register maps
├── CMakeLists.txt          # Root project build file
└── .gitignore              # Ignores local build cache files

```

---

## 🚀 How to Build & Flash

Open your terminal in the project directory and run the following commands:

### 1. Clear out any old configuration cache

```bash
idf.py fullclean

```

### 2. Build, Flash, and Monitor the output

```bash
idf.py -p COM13 flash monitor

```

*(Replace `COM13` with your actual ESP32-S3 serial port if it changes).*

---

## 📌 Configuration & Calibration

To adjust the scaling matching your custom PCB resistor dividers, modify these parameters directly inside `main/acs71020.h`:

```c
#define ACS_VOLTAGE_RANGE     611.386f
#define ACS_CURRENT_RANGE     90.0f

```

```

---

### How to push it to your GitHub right now:

Once you have saved the file, paste these exact commands into your PowerShell terminal to update your repository:

```powershell
# 1. Stage the README file
git add README.md

# 2. Commit the change
git commit -m "Docs: Add simplified project README"

# 3. Push it instantly to GitHub
git push origin main

```
