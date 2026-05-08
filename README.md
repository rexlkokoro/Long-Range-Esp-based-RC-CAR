# 4WD ESP32 Captive Portal Robot

A high-torque, WiFi-controlled 4WD robot built using an ESP32 and L298N motor driver. This project features a Captive Portal interface, allowing any device to connect and control the robot via a web dashboard without needing a dedicated app or internet connection.

## Features
- **Captive Portal:** Automatic redirection to the control dashboard upon WiFi connection.
- **Precision Steering:** "Tap-to-turn" logic for fine adjustments and "Hold-to-move" for forward/reverse.
- **Power Optimized:** Adjusted PWM frequencies to reduce motor jerking and handle battery voltage sag.
- **Mobile Friendly:** Controlled entirely through any mobile or PC web browser.

## Hardware Requirements
- **Microcontroller:** ESP32 (30-pin or 38-pin version)
- **Motor Driver:** L298N Dual H-Bridge
- **Motors:** 4 x DC Hobby Motors (Yellow)
- **Power:** 3 x 18650 Li-ion Batteries (Connected in series for ~11.1V)
- **Chassis:** 4WD Robot Car Chassis

## Wiring Configuration

### Power Distribution
| Source | Target | Purpose |
| :--- | :--- | :--- |
| Battery Holder (+) | L298N 12V Terminal | Main Power |
| Battery Holder (-) | L298N GND Terminal | System Ground |
| L298N 5V Out | ESP32 VIN Pin | Powers Microcontroller |
| L298N GND | ESP32 GND Pin | Common Logic Ground |

### Motor Control Logic (ESP32)
| ESP32 Pin | L298N Pin | Function |
| :--- | :--- | :--- |
| GPIO 14 | ENA | Left Speed (PWM Channel 1) |
| GPIO 27 | IN1 | Left Forward |
| GPIO 26 | IN2 | Left Backward |
| GPIO 25 | IN3 | Right Forward |
| GPIO 33 | IN4 | Right Backward |
| GPIO 32 | ENB | Right Speed (PWM Channel 2) |

## Software Configuration
1. Open the project in **Arduino IDE**.
2. Ensure you have the ESP32 board manager installed.
3. Select your ESP32 board (e.g., **DOIT ESP32 DEVKIT V1**).
4. Upload the code and open the Serial Monitor at **115200 baud**.

## Operation Instructions
1. Power on the robot using the 11.1V battery pack.
2. On your device, connect to the WiFi network: **"Manas_Robot_AP"**.
3. A captive portal "Sign in" prompt should appear automatically.
4. If it doesn't, navigate to `172.217.28.1` in your browser.
5. **Control:**
   - **FWD / REV:** Press and hold to move.
   - **LEFT / RIGHT:** Tap to turn in small increments.
   - **STOP:** Emergency circular button in the center.
  
<img width="720" height="1608" alt="image" src="https://github.com/user-attachments/assets/f732c538-1c82-4fd6-9ed0-433976c91f82" />
<img width="899" height="1599" alt="image" src="https://github.com/user-attachments/assets/f0a62fcd-8f99-461f-bc08-682b6c44e3d3" />


## Important Build Notes
- **Avoid Breadboard Power:** High current for 4 motors should never be routed through breadboard rails. Wire the battery holder directly to the L298N.
- **Heat Sink:** The L298N will dissipate heat when regulating 11.1V down to 5V. Ensure the module is not enclosed in a small airtight space.
- **Common Ground:** The robot will not function correctly if the ESP32 GND and L298N GND are not connected.

---
**Developer:** Manas Kumar Singh  
**Course:** B.Tech CSE, Sarala Birla University
