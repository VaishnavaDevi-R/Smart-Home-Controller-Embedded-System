# 🏠 Smart Home Controller – Embedded Systems

> An ESP32-based smart home automation system with motion-based lighting, temperature-based fan control, security monitoring, manual override, Wokwi virtual simulation, and a Python Streamlit dashboard.

---

## 📌 Overview

The **Smart Home Controller** is an Embedded Systems project developed using an **ESP32 microcontroller** to demonstrate real-world home automation concepts.

The system monitors environmental conditions using sensors such as a **PIR motion sensor, LDR/photoresistor, and DHT22 temperature sensor**. Based on sensor inputs and predefined automation rules, it controls simulated home appliances such as lights and fans.

The project also includes:

* Automatic lighting
* Temperature-based fan control
* Motion detection
* Security alert system
* Manual appliance control
* Serial monitoring
* Wokwi virtual simulation
* Python Streamlit dashboard
* Test-case documentation

For safe student demonstration, LEDs are used to represent appliances instead of directly switching mains-voltage loads.

---

## 🎯 Problem Statement

Traditional home appliances often depend on manual operation, which can lead to:

* Unnecessary energy consumption
* Appliances remaining switched on
* Lack of automated environmental control
* Limited security monitoring
* Lack of centralized status information

This project addresses these issues by implementing an embedded automation controller capable of sensing environmental conditions and automatically responding to them.

---

## 🎯 Objectives

* Detect human motion using a PIR sensor.
* Detect room brightness using an LDR.
* Monitor temperature using a DHT22.
* Automatically control room lighting.
* Automatically control a simulated fan.
* Implement security monitoring.
* Generate an intruder alert when required.
* Provide manual appliance control.
* Demonstrate the system using Wokwi.
* Provide a Python-based monitoring dashboard.
* Document testing and system behaviour professionally.

---

## ⭐ Features

### 💡 Automatic Lighting

The room light is automatically switched ON when:

```text
Motion Detected + Dark Room
```

The light turns OFF after the configured no-motion timeout.

### 🌀 Temperature-Based Fan

The fan is controlled using temperature thresholds:

```text
Temperature >= 30°C → FAN ON

Temperature <= 28°C → FAN OFF
```

Hysteresis is used to reduce unnecessary rapid switching.

### 🚶 Motion Detection

The PIR sensor detects movement inside the simulated environment.

### 🚨 Security Alert

When security mode is enabled and motion is detected:

```text
Buzzer     → ON
Red LED    → ON
Green LED  → OFF
Alarm      → INTRUDER ALERT
```

### 🎛️ Manual Control

Manual switches allow direct control of:

* Room Light
* Fan
* Security Mode

### 📟 Serial Monitoring

The ESP32 displays system information through the Serial Monitor.

Example:

```text
Temperature : 31 C
LDR Value   : 1200
Room        : DARK
Motion      : DETECTED
Light       : ON
Fan         : ON
Security    : SAFE
Alarm       : OFF
```

### 🖥️ Python Dashboard

A Streamlit dashboard provides a visual interface for:

* Temperature
* Motion status
* Room brightness
* Light status
* Fan status
* Security status
* Alarm status
* Manual controls

---

## 🏗️ System Architecture

```text
                    ┌─────────────────────┐
                    │    PIR Sensor       │
                    │   Motion Detection  │
                    └──────────┬──────────┘
                               │
                    ┌──────────▼──────────┐
                    │       LDR           │
                    │  Light Detection    │
                    └──────────┬──────────┘
                               │
                    ┌──────────▼──────────┐
                    │      DHT22           │
                    │ Temperature Sensor  │
                    └──────────┬──────────┘
                               │
                    ┌──────────▼──────────┐
                    │        ESP32         │
                    │   Microcontroller    │
                    └──────────┬──────────┘
                               │
                    ┌──────────▼──────────┐
                    │   Control Logic      │
                    │ Automation + Safety  │
                    └──────────┬──────────┘
                               │
              ┌────────────────┼────────────────┐
              │                │                │
        ┌─────▼─────┐    ┌─────▼─────┐    ┌────▼─────┐
        │   Light   │    │    Fan    │    │ Security │
        │    LED    │    │    LED    │    │  System  │
        └───────────┘    └───────────┘    └──────────┘
```

---

## 🔌 Hardware Components

| Component           |    GPIO | Purpose                |
| ------------------- | ------: | ---------------------- |
| ESP32 DevKit        |       — | Main controller        |
| PIR Motion Sensor   | GPIO 13 | Motion detection       |
| DHT22               | GPIO 14 | Temperature monitoring |
| LDR / Photoresistor | GPIO 34 | Light sensing          |
| Room Light LED      | GPIO 26 | Simulated light        |
| Fan LED             | GPIO 25 | Simulated fan          |
| Buzzer              | GPIO 27 | Security alarm         |
| Red LED             | GPIO 32 | Intruder alert         |
| Green LED           |  GPIO 2 | System status          |
| Manual Light Button | GPIO 18 | Manual light control   |
| Manual Fan Button   | GPIO 19 | Manual fan control     |
| Security Button     | GPIO 23 | Security mode          |

---

## 🧰 Technologies Used

### Embedded

* ESP32
* Arduino C/C++
* GPIO
* ADC
* Sensor interfacing
* Conditional control logic
* Hysteresis
* Serial communication

### Sensors

* PIR Motion Sensor
* DHT22
* LDR / Photoresistor

### Simulation

* Wokwi

### Dashboard

* Python
* Streamlit

### Development

* Visual Studio Code
* Arduino ecosystem
* Git
* GitHub

---

## 🧠 Embedded Systems Concepts

This project demonstrates:

| Concept              | Implementation                |
| -------------------- | ----------------------------- |
| Microcontroller      | ESP32                         |
| GPIO                 | Sensors, LEDs, switches       |
| Digital Input        | PIR and pushbuttons           |
| Digital Output       | LEDs and buzzer               |
| Analog Input         | LDR through ADC               |
| ADC                  | GPIO 34                       |
| Sensor Interfacing   | PIR, LDR, DHT22               |
| Actuator Control     | LEDs and buzzer               |
| Threshold Logic      | Light and temperature control |
| Hysteresis           | Fan control                   |
| Serial Communication | Serial Monitor                |
| Automation           | Sensor-based decisions        |
| Manual Override      | Physical/manual switches      |
| Security Logic       | Motion-based alarm            |

---

## 💡 Automation Logic

### Automatic Light

```text
IF Motion = DETECTED
AND Room = DARK

THEN
    Light = ON
```

If there is no motion for the configured timeout:

```text
Light = OFF
```

### Automatic Fan

```text
IF Temperature >= 30°C
    Fan = ON

IF Temperature <= 28°C
    Fan = OFF
```

### Security

```text
IF Security Mode = ON
AND Motion = DETECTED

THEN
    Buzzer = ON
    Red LED = ON
    Green LED = OFF
    Alarm = INTRUDER ALERT
```

### Manual Control

Manual switches provide direct control over the simulated appliances.

---

## 🔄 Control Flow

```text
Start
  │
  ▼
Initialize ESP32
  │
  ▼
Read Sensors
  │
  ├── PIR Motion
  ├── LDR
  └── DHT22
  │
  ▼
Check Security
  │
  ▼
Check Manual Controls
  │
  ▼
Automatic Light Control
  │
  ▼
Temperature-Based Fan Control
  │
  ▼
Update Outputs
  │
  ▼
Display System Status
  │
  ▼
Repeat
```

---

## 🖼️ Circuit Diagram

The complete virtual circuit is implemented in Wokwi.

![Complete Wokwi Circuit](screenshots/01-circuit-diagram.png)

---

## 🧪 Virtual Simulation

The project is simulated using **Wokwi**.

### Simulation Components

* ESP32 DevKit
* PIR Motion Sensor
* DHT22
* Photoresistor
* Room Light LED
* Fan LED
* Red Alert LED
* Green Status LED
* Buzzer
* Manual Light Button
* Manual Fan Button
* Security Button

### Simulation Workflow

1. Start the ESP32 simulation.
2. Open Serial Monitor.
3. Adjust the photoresistor.
4. Trigger the PIR sensor.
5. Change DHT22 temperature.
6. Enable security mode.
7. Trigger motion.
8. Test manual controls.
9. Observe output LEDs and buzzer.
10. Record the results.

---

## 🖥️ Python Dashboard

The project includes a Python Streamlit dashboard for visual monitoring and simulation.

### Dashboard Functions

* Temperature monitoring
* Motion monitoring
* Room brightness status
* Light status
* Fan status
* Security mode
* Intruder alert
* Manual controls
* Automation status

### Run Locally

Install the dependency:

```bash
pip install -r requirements.txt
```

Run:

```bash
streamlit run dashboard/app.py
```

### 🌐 Live Dashboard

The Streamlit dashboard is deployed online.

**Live Dashboard:**
`https://smart-home-controller-embedded-system-9z4lhhqnpyju5bllzhizdo.streamlit.app/`

---

## 📊 Dashboard Screenshots

### Dashboard Home

![Dashboard Home](screenshots/02-dashboard-home.png)

### Automatic Light Control

![Dark Room Light ON](screenshots/03-dark-room-light-on.png)

### Security Alert

![Security Alert](screenshots/04-security-alert.png)

---

## 🧪 Testing

The system was tested using multiple sensor and control conditions.

| Test  | Condition               | Expected Result    | Status |
| ----- | ----------------------- | ------------------ | ------ |
| TC-01 | Bright + No Motion      | Light OFF          | PASS   |
| TC-02 | Dark + Motion           | Light ON           | PASS   |
| TC-03 | No Motion Timeout       | Light OFF          | PASS   |
| TC-04 | Temperature ≥ 30°C      | Fan ON             | PASS   |
| TC-05 | Temperature ≤ 28°C      | Fan OFF            | PASS   |
| TC-06 | Temperature 28–30°C     | Maintain State     | PASS   |
| TC-07 | Security OFF            | Alarm OFF          | PASS   |
| TC-08 | Security ON + No Motion | Alarm OFF          | PASS   |
| TC-09 | Security ON + Motion    | Alarm ON           | PASS   |
| TC-10 | Manual Light            | Light Toggle       | PASS   |
| TC-11 | Manual Fan              | Fan Toggle         | PASS   |
| TC-12 | Complete Integration    | System Operational | PASS   |

Detailed test cases are available in:

```text
test_cases/test_cases.md
```

---

## 📟 Serial Monitor Output

Example system output:

```text
========================================
        SMART HOME CONTROLLER
        ESP32 EMBEDDED SYSTEM
========================================
System Initializing...
System Ready!

----------------------------------------
Temperature : 31 C
LDR Value   : 1200
Room        : DARK
Motion      : DETECTED
Light       : ON
Fan         : ON
Security    : SAFE
Alarm       : OFF
----------------------------------------
```

![Serial Monitor](screenshots/07-serial-monitor.png)

---

## 📁 Project Structure

```text
Smart-Home-Controller-Embedded-System/
│
├── circuit_diagram/
│   └── circuit_description.md
│
├── dashboard/
│   └── app.py
│
├── docs/
│   ├── architecture.md
│   └── automation_logic.md
│
├── outputs/
│   └── README.md
│
├── reports/
│   └── project_report.md
│
├── screenshots/
│   ├── 01-circuit-diagram.png
│   ├── 02-dashboard-home.png
│   ├── 03-dark-room-light-on.png
│   ├── 04-high-temperature-fan-on.png
│   ├── 05-security-alert.png
│   ├── 06-manual-control.png
│   ├── 07-serial-monitor.png
│   ├── 08-dashboard-security.png
│   ├── 09-test-results.png
│   └── 10-github-repository.png
│
├── simulation/
│   └── simulation_guide.md
│
├── src/
│   └── README.md
│
├── test_cases/
│   └── test_cases.md
│
├── .gitignore
├── diagram.json
├── README.md
├── requirements.txt
├── smart_home_controller.ino
└── wokwi.toml
```

---

## ▶️ How to Run

### ESP32 / Arduino

1. Install the Arduino environment.
2. Install ESP32 board support.
3. Install the required DHT library.
4. Connect the ESP32.
5. Select the ESP32 board.
6. Select the appropriate COM port.
7. Compile the project.
8. Upload the code.
9. Open Serial Monitor.
10. Test the sensors and outputs.

### Wokwi

1. Open the ESP32 Wokwi project.
2. Load the circuit.
3. Load the Arduino code.
4. Start the simulation.
5. Open Serial Monitor.
6. Change sensor conditions.
7. Verify the automation behaviour.

### Python Dashboard

```bash
pip install -r requirements.txt
streamlit run dashboard/app.py
```

---

## 📸 Project Evidence

The project includes visual proof of:

* Complete Wokwi circuit
* Python dashboard
* Automatic lighting
* Temperature-based fan control
* Security alert
* Manual control
* Serial Monitor
* Dashboard security state
* Test results
* GitHub repository

---

## 📈 Results

The Smart Home Controller successfully demonstrates:

* Motion-based automatic lighting
* LDR-based room brightness detection
* Temperature-based fan automation
* Fan hysteresis
* Security monitoring
* Intruder alert generation
* Manual appliance control
* ESP32 GPIO interfacing
* ADC-based sensing
* Virtual hardware simulation
* Python-based dashboard monitoring

---

## 🌍 Applications

The concepts demonstrated in this project can be applied to:

* Smart homes
* Smart apartments
* Offices
* Hotels
* Hospitals
* Commercial buildings
* Building management systems
* Energy management systems
* Security monitoring systems
* Industrial automation

---

## 💼 Industry Relevance

The project demonstrates skills relevant to:

* Embedded Systems Engineer
* Firmware Engineer
* IoT Engineer
* Electronics Engineer
* Automation Engineer
* Hardware-Software Integration Engineer

The implementation combines **microcontroller programming, sensor interfacing, automation logic, simulation, Python visualization, and system testing**.

---

## ⚠️ Limitations

* The current appliance outputs are simulated using LEDs.
* The Python dashboard currently demonstrates simulated/locally generated control states rather than receiving live ESP32 sensor data.
* No mains-voltage appliances are directly controlled.
* Cloud/mobile integration is not included in the current implementation.
* Physical sensor readings may require calibration in a real deployment.

---

## 🚀 Future Improvements

Future versions can include:

* ESP32 Wi-Fi connectivity
* MQTT communication
* Firebase integration
* Real-time cloud monitoring
* Mobile application
* Web-based remote control
* Voice assistant integration
* Energy consumption monitoring
* Smart scheduling
* Push notifications
* Multiple-room automation
* Real-time sensor graphs
* Database-based historical monitoring
* Machine-learning-based energy optimization

---

## 📚 Learning Outcomes

Through this project, the following concepts were practiced:

* ESP32 programming
* Arduino C/C++
* GPIO configuration
* Digital input/output
* ADC
* Sensor interfacing
* PIR motion detection
* LDR interfacing
* DHT22 temperature sensing
* Actuator control
* Automation logic
* Hysteresis
* Security logic
* Manual override
* Virtual hardware simulation
* Python dashboard development
* Streamlit deployment
* GitHub project documentation
* Embedded system testing

---

## 👩‍💻 Author

**Vaishnava Devi R**

B.Sc. Digital & Cyber Forensic Science Student

Interested in:

* Cyber Security
* Digital Forensics
* Embedded Systems
* IoT
* FPGA / VLSI
* Full-Stack Development
* AI/ML

---

## ⭐ Project Highlights

```text
ESP32 Embedded System
        +
Sensor Interfacing
        +
Automation Logic
        +
Security System
        +
Wokwi Simulation
        +
Python Dashboard
        +
Streamlit Deployment
        +
GitHub Documentation
```

---

## 📜 License

This project is intended for educational, academic, and portfolio purposes.