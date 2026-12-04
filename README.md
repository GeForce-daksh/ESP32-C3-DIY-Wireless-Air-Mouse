# DIY Wireless Air Mouse Using ESP32-C3

A DIY Bluetooth wireless air mouse built using ESP32-C3 and MPU6050.

This project allows you to control your computer cursor using hand movements without a traditional mouse.

## Features

- Hand movement cursor control
- Bluetooth wireless connection
- Left and Right mouse click
- Middle mouse click
- Scroll up and down
- No USB receiver required

## Components Required

- ESP32-C3 SuperMini
- MPU6050 Gyroscope and Accelerometer
- 2 Push Buttons
- Rotary Encoder with Push Button
- LiPo Battery
- Perfboard and Jumper Wires

## Pin Connections

| Component | ESP32-C3 Pin |
|---|---|
| MPU6050 SDA | GPIO 8 |
| MPU6050 SCL | GPIO 9 |
| Left Button | GPIO 2 |
| Right Button | GPIO 3 |
| Encoder CLK | GPIO 4 |
| Encoder DT | GPIO 5 |
| Encoder SW | GPIO 6 |

## Required Libraries

Install these libraries in Arduino IDE:

- Adafruit MPU6050
- Adafruit Unified Sensor
- HijelHID BLE Mouse

## How It Works

The MPU6050 detects hand movements and rotation.

The ESP32-C3 reads the sensor data and converts it into mouse movements.

It sends mouse commands to the computer through Bluetooth.

The push buttons control mouse clicks, while the rotary encoder controls scrolling.

## Setup

1. Install the required libraries.
2. Connect all components according to the pin connections.
3. Open the `.ino` file in Arduino IDE.
4. Select your ESP32-C3 board.
5. Upload the code.
6. Keep the device still during gyro calibration.
7. Pair the device with your computer through Bluetooth.

## Project Demo

Add your project video or images here.

## Author

**Daksh Kumar**

GitHub: [GeForce-daksh]

Instagram: [@maxturbodiy]

Youtube: [@MaxturboDIY]
---

If you like this project, don't forget to ⭐ the repository!
