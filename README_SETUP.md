# ESP32 + AI Waste Classification System

Production-grade IoT waste classifier using ESP32, IR/Ultrasonic sensors, Python ML inference, and LED feedback.

---

## 📋 Table of Contents

- [System Overview](#system-overview)
- [Hardware Requirements](#hardware-requirements)
- [Software Requirements](#software-requirements)
- [Installation](#installation)
  - [Windows](#windows)
  - [macOS](#macos)
  - [Linux](#linux)
- [Hardware Setup](#hardware-setup)
- [Running the System](#running-the-system)
- [Troubleshooting](#troubleshooting)
- [Architecture](#architecture)

---

## System Overview

This system classifies waste objects as **biodegradable** or **non-biodegradable** using:
1. **ESP32** microcontroller creating a WiFi access point
2. **IR motion sensor** to detect objects
3. **Ultrasonic sensor** to measure distance (5-50cm range)
4. **Python AI model** (98% accuracy) running on PC for classification
5. **LED indicators** (D2=non-bio, D4=bio) for visual feedback

**Workflow:**
- IR detects motion → Ultrasonic validates distance → ESP32 polls PC → Python captures webcam & classifies → Returns 0/1 → ESP32 blinks LED

---

## Hardware Requirements

| Component | Specification | Quantity |
|-----------|--------------|----------|
| ESP32 Dev Board | WiFi-enabled | 1 |
| IR Motion Sensor | Active LOW output | 1 |
| Ultrasonic Sensor | HC-SR04 or similar | 1 |
| LEDs | Any color | 2 |
| Resistors | 220-330Ω for LEDs | 2 |
| Webcam | USB camera (for PC) | 1 |
| Jumper Wires | Male-to-male/female | ~15 |
| Breadboard | Standard size | 1 |
| USB Cable | For ESP32 power/upload | 1 |

---

## Software Requirements

### Python Dependencies
- Python 3.8-3.11 (tested with 3.9)
- opencv-python (cv2)
- numpy
- pillow (PIL)
- transformers (Hugging Face)
- torch or tensorflow (for model backend)

### Arduino/ESP32 Tools
- Arduino IDE 1.8.x or 2.x
- ESP32 Board Support (via Board Manager)
- ESP32 WiFi & HTTPClient libraries (included)

---

## Installation

### Windows

#### 1. Install Python & Dependencies
```powershell
# Check Python version (must be 3.8-3.11)
python --version

# Navigate to project folder
cd "D:\10th Sem\CSE461\Project"

# Create virtual environment (recommended)
python -m venv .venv

# Activate virtual environment
& ".\.venv\Scripts\Activate.ps1"

# Install Python packages
pip install opencv-python numpy pillow transformers torch
```

#### 2. Install Arduino IDE
- Download from: https://www.arduino.cc/en/software
- Install ESP32 board support:
  - Open Arduino IDE → File → Preferences
  - Additional Board Manager URLs: `https://dl.espressif.com/dl/package_esp32_index.json`
  - Tools → Board → Boards Manager → Search "ESP32" → Install

#### 3. Upload ESP32 Sketch
```powershell
# Open Arduino IDE
# File → Open → Navigate to sketch_jan2a/sketch_jan2a.ino
# Tools → Board → ESP32 Arduino → ESP32 Dev Module
# Tools → Port → Select COM port for ESP32
# Click Upload (→) button
```

---

### macOS

#### 1. Install Python & Dependencies
```bash
# Check Python version
python3 --version

# Navigate to project folder
cd ~/Documents/CSE461/Project

# Create virtual environment
python3 -m venv .venv

# Activate virtual environment
source .venv/bin/activate

# Install Python packages
pip install opencv-python numpy pillow transformers torch
```

#### 2. Install Arduino IDE
```bash
# Using Homebrew (recommended)
brew install --cask arduino

# Or download from: https://www.arduino.cc/en/software

# Install ESP32 board support (same as Windows step 2)
```

#### 3. Upload ESP32 Sketch
```bash
# Find USB port
ls /dev/tty.*

# Open Arduino IDE and upload (same as Windows step 3)
# Select port: /dev/tty.usbserial-XXXX or /dev/cu.SLAB_USBtoUART
```

---

### Linux (Ubuntu/Debian)

#### 1. Install Python & Dependencies
```bash
# Update package list
sudo apt update

# Install Python 3 and pip
sudo apt install python3 python3-pip python3-venv

# Navigate to project folder
cd ~/CSE461/Project

# Create virtual environment
python3 -m venv .venv

# Activate virtual environment
source .venv/bin/activate

# Install Python packages
pip install opencv-python numpy pillow transformers torch

# Install additional system libraries for OpenCV
sudo apt install libgl1-mesa-glx libglib2.0-0
```

#### 2. Install Arduino IDE
```bash
# Download AppImage
wget https://downloads.arduino.cc/arduino-ide/arduino-ide_latest_Linux_64bit.AppImage

# Make executable
chmod +x arduino-ide_*_Linux_64bit.AppImage

# Run
./arduino-ide_*_Linux_64bit.AppImage

# Install ESP32 board support (same as Windows step 2)
```

#### 3. USB Permissions
```bash
# Add user to dialout group for serial access
sudo usermod -a -G dialout $USER

# Reboot or log out/in for changes to take effect
```

#### 4. Upload ESP32 Sketch
```bash
# Find USB port
ls /dev/ttyUSB*

# Open Arduino IDE and upload (same as Windows step 3)
# Select port: /dev/ttyUSB0 or /dev/ttyACM0
```

---

## Hardware Setup

### ESP32 Pin Connections

```
ESP32 Pin    | Component          | Notes
-------------|--------------------|--------------------------
GPIO 5       | Ultrasonic TRIG    | Trigger pin
GPIO 18      | Ultrasonic ECHO    | Echo receive pin
GPIO 19      | IR Sensor OUT      | Motion detection (active LOW)
GPIO 23      | LED Bio (D4)       | Biodegradable indicator
GPIO 32      | LED Non-Bio (D2)   | Non-biodegradable indicator
GND          | All sensor GNDs    | Common ground
5V/3.3V      | Sensor VCC         | Check sensor voltage requirements
```

### Ultrasonic Sensor (HC-SR04)
```
HC-SR04 Pin | ESP32 Pin
------------|----------
VCC         | 5V
TRIG        | GPIO 5
ECHO        | GPIO 18
GND         | GND
```

### IR Motion Sensor
```
IR Sensor Pin | ESP32 Pin
--------------|----------
VCC           | 3.3V or 5V (check sensor)
OUT           | GPIO 19
GND           | GND
```

### LED Connections
```
LED (Bio)    : GPIO 23 → 220Ω resistor → LED + → LED - → GND
LED (Non-Bio): GPIO 32 → 220Ω resistor → LED + → LED - → GND
```

---

## Running the System

### Step 1: Power ESP32 and Connect to WiFi AP

1. Connect ESP32 to power (USB or battery)
2. ESP32 creates WiFi AP:
   - **SSID**: `ESP32`
   - **Password**: `123456789`
3. On your PC, connect to the `ESP32` WiFi network

### Step 2: Verify PC IP Address

**Windows:**
```powershell
ipconfig
# Look for "Wireless LAN adapter Wi-Fi" → IPv4 Address
# Should be: 192.168.4.2
```

**macOS/Linux:**
```bash
ifconfig
# Or
ip addr show
# Look for interface connected to ESP32 AP
# Should be: 192.168.4.2
```

If IP is different, update `classifierHost` in `sketch_jan2a.ino` and re-upload.

### Step 3: Start Python Classification Server

**Windows:**
```powershell
cd "D:\10th Sem\CSE461\Project"
& ".\.venv\Scripts\Activate.ps1"
python "python classifier_server.py"
```

**macOS/Linux:**
```bash
cd ~/CSE461/Project
source .venv/bin/activate
python "python classifier_server.py"
```

Expected output:
```
Serving /classify on 0.0.0.0:8000 (Ctrl+C or ESC in terminal to stop)...
```

### Step 4: Test the System

1. Place waste object in front of sensors (5-50cm range)
2. ESP32 Serial Monitor shows:
   ```
   Motion detected! Distance: 25.3 cm
   Distance within range - will trigger classification
   === Triggering classification ===
   Classifier response: 1
   Biodegradable detected -> blink D4 (GPIO23)
   === Classification cycle complete ===
   ```
3. Server terminal shows:
   ```
   [server] ---- Tester run ----
   [server] return code: 0
   [server] stdout:
   ... (model output) ...
   [server] payload sent: 1
   [server] --------------------
   ```
4. LED blinks:
   - **GPIO 23 (D4)**: 3 blinks = Biodegradable (1)
   - **GPIO 32 (D2)**: 3 blinks = Non-Biodegradable (0)

---

## Troubleshooting

### Issue: Cannot connect to ESP32 WiFi

**Solution:**
- Check ESP32 serial monitor for "AP IP address: 192.168.4.1"
- Ensure ESP32 is powered and running
- Try forgetting the WiFi network and reconnecting
- Check WiFi SSID/password in `sketch_jan2a.ino` (lines 5-6)

### Issue: `UnicodeEncodeError` when running Tester.py

**Solution:**
- This is fixed in the current version (all emojis removed)
- If persists, set environment variable:
  ```bash
  # Windows PowerShell
  $env:PYTHONIOENCODING="utf-8"
  
  # macOS/Linux
  export PYTHONIOENCODING=utf-8
  ```

### Issue: HTTP GET failed, code: -1

**Solution:**
- Verify PC is connected to ESP32 AP (IP: 192.168.4.2)
- Ensure Python server is running on port 8000
- Check firewall allows connections on port 8000:
  ```powershell
  # Windows: Allow port 8000
  netsh advfirewall firewall add rule name="Python Server" dir=in action=allow protocol=TCP localport=8000
  ```

### Issue: Camera not found / ERROR: Could not open camera 0

**Solution:**
- Verify webcam is connected: `ls /dev/video*` (Linux) or Device Manager (Windows)
- Try different camera index:
  ```bash
  python Tester.py --camera 1  # Try camera 1 instead of 0
  ```
- Check camera permissions (macOS: System Preferences → Security → Camera)

### Issue: Model download is slow/fails

**Solution:**
- First run downloads the 98% accuracy model (~500MB)
- Ensure stable internet connection
- Model cached in `~/.cache/huggingface/` (reused after first download)

### Issue: Ultrasonic returns 0.00 cm always

**Solution:**
- Check wiring (TRIG to GPIO 5, ECHO to GPIO 18)
- Ensure HC-SR04 has 5V power
- Try adding voltage divider for ECHO pin (5V → 3.3V) if ESP32 is sensitive
- Check Serial Monitor for distance readings

### Issue: IR sensor not detecting motion

**Solution:**
- Check wiring (OUT to GPIO 19)
- Verify sensor power (3.3V or 5V depending on module)
- Test sensor: read `digitalRead(irPin)` - should be HIGH normally, LOW when motion
- Adjust sensor sensitivity potentiometer if available

### Issue: Both LEDs blink (error condition)

**Solution:**
- Check server logs for error payload
- Verify Tester.py returns 0 or 1:
  ```bash
  python Tester.py --verbose
  # Last line should be: 0 or 1
  ```
- Ensure model loaded successfully (check for TensorFlow/PyTorch errors)

---

## Architecture

```
┌─────────────────────────────────────────────────────────────┐
│                         ESP32 (AP Mode)                      │
│  ┌──────────────┐  ┌──────────────┐  ┌──────────────┐      │
│  │ IR Sensor    │  │  Ultrasonic  │  │   LEDs       │      │
│  │ (GPIO 19)    │  │  (5, 18)     │  │  (23, 32)    │      │
│  └──────┬───────┘  └──────┬───────┘  └──────▲───────┘      │
│         │                  │                  │              │
│         └──────────┬───────┘                  │              │
│                    ▼                          │              │
│         ┌──────────────────────┐              │              │
│         │   Main Loop Logic    │              │              │
│         │  - Motion detection  │              │              │
│         │  - Distance check    │              │              │
│         │  - HTTP client       │              │              │
│         └──────────┬───────────┘              │              │
│                    │                          │              │
│                    │ HTTP GET /classify       │              │
└────────────────────┼──────────────────────────┼──────────────┘
                     │                          │
                     ▼                          │
            ┌─────────────────┐                 │
            │   WiFi (AP)     │                 │
            │  192.168.4.1    │                 │
            └────────┬────────┘                 │
                     │                          │
                     ▼                          │
┌─────────────────────────────────────────────────┐
│              PC (192.168.4.2)                   │
│  ┌───────────────────────────────────────────┐  │
│  │  Python HTTP Server (port 8000)           │  │
│  │  - classifier_server.py                   │  │
│  │  - Receives /classify requests            │  │
│  │  - Spawns Tester.py subprocess            │  │
│  └───────────────────┬───────────────────────┘  │
│                      │                           │
│                      ▼                           │
│  ┌───────────────────────────────────────────┐  │
│  │  Tester.py (ML Classifier)                │  │
│  │  - Captures webcam frame                  │  │
│  │  - Loads HuggingFace model                │  │
│  │  - Runs inference (12 waste classes)      │  │
│  │  - Maps to bio/non-bio                    │  │
│  │  - Returns: 1 (bio) or 0 (non-bio)        │  │
│  └───────────────────┬───────────────────────┘  │
│                      │                           │
│                      │ stdout: "0" or "1"        │
└──────────────────────┼───────────────────────────┘
                       │
                       └──────────► Response sent back to ESP32
```

---

## File Structure

```
Project/
├── sketch_jan2a/
│   └── sketch_jan2a.ino          # ESP32 Arduino sketch
├── Tester.py                      # AI waste classifier (captures & classifies)
├── python classifier_server.py   # HTTP server wrapping Tester.py
├── README_SETUP.md                # This file
└── .venv/                         # Python virtual environment (created during setup)
```

---

## Configuration Options

### ESP32 (sketch_jan2a.ino)

| Variable | Default | Description |
|----------|---------|-------------|
| `ssid` | "ESP32" | WiFi AP name |
| `password` | "123456789" | WiFi AP password |
| `classifierHost` | "192.168.4.2" | PC IP address |
| `classifierPort` | 8000 | Server port |
| `MIN_DISTANCE` | 5.0 cm | Minimum detection distance |
| `MAX_DISTANCE` | 50.0 cm | Maximum detection distance |
| `POLL_INTERVAL_MS` | 8000 ms | Debounce time between classifications |

### Python (Tester.py)

| Argument | Default | Description |
|----------|---------|-------------|
| `--camera` | 0 | Webcam index |
| `--threshold` | 0.70 | Confidence threshold (0-1) |
| `--model` | watersplash/waste-classification | HuggingFace model ID |
| `--crop-size` | 240 | Center crop size (pixels) |
| `--zoom` | 1.2 | Zoom factor (1.0=none) |
| `--verbose` | False | Detailed logging |

**Example:**
```bash
python Tester.py --camera 1 --threshold 0.75 --verbose
```

---

## Credits

- **Waste Classification Model**: [watersplash/waste-classification](https://huggingface.co/watersplash/waste-classification) (98% accuracy on Kaggle dataset)
- **ESP32 Arduino Core**: Espressif Systems
- **ML Framework**: HuggingFace Transformers

---

## License

Educational project for CSE461 - IoT Systems.

---

**Last Updated**: January 4, 2026
