# Mechanical-Oto-Manuel-Car-With-Arduino

## 📌 Overview

This project is an Arduino-powered robotic car designed to operate in two different modes: **Autonomous Mode** and **Manual Mode**.

In Autonomous Mode, the vehicle uses an ultrasonic distance sensor mounted on a servo motor to detect obstacles, scan its surroundings, and choose a direction to avoid collisions.

In Manual Mode, the vehicle can be controlled remotely via Bluetooth, allowing the user to move the car forward, backward, left, and right.

The main goal of this project is to combine sensor-based autonomous navigation with wireless manual control in a single robotic platform.

## ✨ Features

- **Autonomous Driving:** Moves forward and detects obstacles using an ultrasonic sensor.
- **Obstacle Avoidance:** Stops, reverses, scans both directions, and turns toward the side with more available space.
- **Bluetooth Control:** Supports wireless manual control through a Bluetooth connection.
- **Dual Operating Modes:** Switch between autonomous and manual driving.
- **Servo-Based Scanning:** Rotates the ultrasonic sensor to measure distances on the left and right.
- **Dual DC Motor System:** Uses an L298N motor driver to control the vehicle's motors.



## 🧰 Hardware Components

| Component                     | Purpose                                     |
| ----------------------------- | ------------------------------------------- |
| Arduino Board                 | Main controller                             |
| HC-SR04 Ultrasonic Sensor     | Distance measurement and obstacle detection |
| Servo Motor                   | Rotates the ultrasonic sensor               |
| L298N Motor Driver            | Controls the DC motors                      |
| 2x DC Motors                  | Vehicle movement                            |
| Bluetooth Module (e.g. HC-05) | Wireless communication                      |
| Robot Car Chassis             | Mechanical structure                        |
| Battery                       | Power supply                                |
| Jumper Wires                  | Electrical connections                      |

## ⚙️ Pin Configuration

The following pin configuration is used in the Arduino sketch.

| Component          | Arduino Pin |
| ------------------ | ----------- |
| Ultrasonic Trigger | A1          |
| Ultrasonic Echo    | A0          |
| Servo Motor        | 5           |
| Bluetooth RX       | 12          |
| Bluetooth TX       | 13          |
| L298N ENA          | 6           |
| L298N IN1          | 7           |
| L298N IN2          | 8           |
| L298N IN3          | 9           |
| L298N IN4          | 10          |
| L298N ENB          | 11          |

## 🧠 How It Works

### 1. Autonomous Mode

When autonomous mode is active, the car continuously measures the distance in front of it.

The operating logic is:

1. The ultrasonic sensor measures the distance to the nearest obstacle.
2. If the path is clear (more than 50 cm), the car continues moving forward.
3. If an obstacle is detected within 50 cm:
   - The car stops.
   - It moves backward briefly.
   - The servo rotates the sensor toward the left and measures the distance.
   - The servo rotates toward the right and measures the distance.
   - The car compares both measurements.
   - It turns toward the direction with more available space.
4. The vehicle resumes autonomous navigation.

### 2. Manual Mode

In manual mode, the vehicle receives commands through Bluetooth communication.

The user can control the car remotely using a compatible Bluetooth controller application.

| Command | Action                 |
| ------- | ---------------------- |
| F       | Move Forward           |
| B       | Move Backward          |
| L       | Turn Left              |
| R       | Turn Right             |
| S       | Stop                   |
| A       | Enable Autonomous Mode |
| M       | Enable Manual Mode     |

### 3. Mode Switching

The system uses a Boolean variable called `autonomousMode` to determine the active driving mode.

- `true`: Autonomous obstacle avoidance mode.
- `false`: Bluetooth-controlled manual mode.

This allows both control systems to operate through the same Arduino program.

## 💻 Software & Libraries

- **Arduino IDE**
- **C++ / Arduino Programming**
- `Servo.h` – Servo motor control.
- `SoftwareSerial.h` – Bluetooth serial communication.

Both libraries are included with the standard Arduino environment.

## 🚀 Getting Started

Follow these steps to build and run the project:

1. Assemble the robotic car chassis and attach the DC motors.
2. Connect the L298N motor driver to the Arduino.
3. Connect the ultrasonic sensor and servo motor.
4. Connect the Bluetooth module according to the pin configuration.
5. Check the circuit connections.
6. Open `arabaornekmodel.ino` in Arduino IDE.
7. Select your Arduino board and the correct COM port.
8. Upload the program.
9. Connect to the Bluetooth module using a compatible controller application.
10. Test both autonomous and manual operating modes.

**Note:** Make sure the power supply is suitable for the motors and that the Arduino and motor driver share a common ground.

## 🎯 Learning Objectives

This project provided practical experience with:

- Arduino programming and embedded systems.
- Sensor integration and distance measurement.
- DC motor control and motor drivers.
- Servo motor positioning.
- Bluetooth-based wireless communication.
- Autonomous navigation logic.
- Combining multiple hardware components into one system.

## 🔮 Future Improvements

Some possible improvements for future versions include:

- More advanced obstacle detection algorithms.
- Adjustable motor speed through Bluetooth.
- Improved turning and navigation logic.
- A dedicated mobile application for vehicle control.
- Battery level monitoring.
- More efficient, non-blocking sensor and motor control.

## 📂 Repository Structure
Mechanical-Oto-Manuel-Car-With-Arduino/
│
├── arabaornekmodel.ino
├── Car Circuit plan.png
├── car Photo1.jpeg
├── car Photo2.jpeg
├── car Photo3.jpeg
├── LICENSE
├── .gitignore
└── README.md

