# BLUETOOTH SIGNAL SCANNER
### DIY Elektronics

<img width="1280" height="720" alt="2026-11-28_13-41-42" src="https://github.com/user-attachments/assets/7bc11c3b-3263-44a0-8f44-78b71da40f6f" />

<img width="1280" height="720" alt="2026-11-28_13-41-47" src="https://github.com/user-attachments/assets/5733840a-3278-470d-85bc-a92236bd1120" />

An ESP32-based Bluetooth Low Energy (BLE) scanner featuring a 2.8-inch ILI9341 TFT color display.

This project uses the built-in Bluetooth capabilities of the ESP32 to detect nearby BLE advertising devices and display their signal strength in real time.

No internet connection, Bluetooth pairing, or external scanning equipment is required.

## Features

- Detects nearby Bluetooth Low Energy devices.
- Displays device names when available.
- Identifies unknown or unnamed devices.
- Displays Bluetooth signal strength (RSSI) in dBm.
- Highlights the strongest detected signal.
- Displays the total number of detected devices.
- Uses colored signal-strength indicators.
- Automatically rescans every 5 seconds.
- Displays results directly on the TFT screen.

## Hardware

- ESP32 Dev Module
- 2.8-inch ILI9341 TFT display
- USB cable for programming and power

## Software

- Visual Studio Code
- PlatformIO IDE
- Arduino Framework
- TFT_eSPI library
- ESP32 BLE Arduino library

## How It Works

When powered on, the ESP32 activates its Bluetooth Low Energy scanning capability and listens for nearby advertising devices.

Detected devices are displayed with their available names and signal strengths.

Devices that do not broadcast a recognizable name appear as Unknown Device.

The scanner identifies the strongest detected signal and automatically repeats its scan every five seconds.

## Important Notes

- This project scans Bluetooth Low Energy (BLE) advertising signals.
- It does not scan every type of classic Bluetooth device.
- Devices that are not advertising may not appear.
- Some devices use randomized Bluetooth addresses.
- Unknown Device does not necessarily mean an unidentified physical device.
- Signal strength varies with distance, obstacles, and radio interference.

## Installation

1. Download or clone this repository.
2. Open the project in Visual Studio Code with PlatformIO installed.
3. Connect your ESP32.
4. Build and upload the firmware.

## Project Creator

**DIY Elektronics**

Created for educational electronics experimentation and ESP32 wireless technology projects.

Support future projects:

https://ko-fi.com/diyelektronics
