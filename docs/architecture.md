# System Architecture

## Smart Home Controller – Embedded System

The Smart Home Controller follows a sensor–controller–actuator architecture. The ESP32 collects data from multiple sensors, processes the inputs using automation and security logic, and controls the corresponding outputs.

## Architecture Diagram

```text
                    SMART HOME ENVIRONMENT
                             │
              ┌──────────────┼──────────────┐
              │              │              │
              ▼              ▼              ▼
        ┌──────────┐   ┌──────────┐   ┌──────────┐
        │   PIR    │   │   LDR    │   │  DHT22   │
        │  Sensor  │   │  Sensor  │   │  Sensor  │
        └────┬─────┘   └────┬─────┘   └────┬─────┘
             │              │              │
             └──────────────┼──────────────┘
                            ▼
                    ┌───────────────┐
                    │     ESP32     │
                    │ Microcontroller│
                    └───────┬───────┘
                            │
                    ┌───────▼───────┐
                    │ Control Logic  │
                    ├───────────────┤
                    │ Light Control  │
                    │ Fan Control    │
                    │ Security Logic │
                    │ Manual Control │
                    └───────┬───────┘
                            │
              ┌─────────────┼─────────────┐
              │             │             │
              ▼             ▼             ▼
        ┌──────────┐  ┌──────────┐  ┌────────────┐
        │  Light   │  │   Fan    │  │  Security  │
        │   LED    │  │   LED    │  │   System   │
        └──────────┘  └──────────┘  └─────┬──────┘
                                          │
                                  ┌───────┴───────┐
                                  │               │
                                  ▼               ▼
                              Red LED          Buzzer
````

## Input Layer

### PIR Motion Sensor

Connected to GPIO 13.

Purpose:

* Detect human motion.
* Trigger automatic lighting.
* Trigger the security alarm when security mode is enabled.

### LDR / Photoresistor

Connected to GPIO 34.

Purpose:

* Measure room brightness.
* Determine whether the room is bright or dark.
* Support automatic lighting.

### DHT22

Connected to GPIO 14.

Purpose:

* Measure room temperature.
* Control the fan automatically based on temperature.

### Manual Switches

| Switch          |    GPIO | Purpose              |
| --------------- | ------: | -------------------- |
| Light Switch    | GPIO 18 | Manual light control |
| Fan Switch      | GPIO 19 | Manual fan control   |
| Security Switch | GPIO 23 | Security mode        |

## Processing Layer

The ESP32 acts as the central processing unit.

It:

1. Reads sensor inputs.
2. Processes the sensor values.
3. Evaluates automation conditions.
4. Checks security conditions.
5. Processes manual controls.
6. Updates the output devices.
7. Displays system status through Serial Monitor.

## Output Layer

### Room Light

GPIO 26 controls the simulated room light LED.

### Fan

GPIO 25 controls the simulated fan LED.

### Security Alarm

GPIO 27 controls the buzzer.

### Alert LED

GPIO 32 controls the red alert LED.

### Status LED

GPIO 2 controls the green system-status LED.

## Python Dashboard

A separate Python Streamlit dashboard provides a visual monitoring and control interface.

```text
ESP32 / Simulation
        │
        ▼
 Sensor & System States
        │
        ▼
 Python Streamlit Dashboard
        │
        ├── Temperature
        ├── Motion
        ├── Light
        ├── Fan
        ├── Security
        └── Alarm
```

The current dashboard also includes simulation controls for demonstrating system behaviour.

## Simulation Architecture

The Wokwi environment provides virtual hardware components that represent the physical embedded system.

```text
Wokwi
  │
  ├── ESP32
  ├── PIR
  ├── DHT22
  ├── Photoresistor
  ├── LEDs
  ├── Buzzer
  └── Pushbuttons
```

## Safety

The project uses LEDs to represent appliances in the virtual demonstration. Direct connection of mains-voltage appliances to ESP32 GPIO pins is not part of this implementation.

````

---

# `docs/automation_logic.md`

Replace the content with:

```markdown
# Automation Logic

## Smart Home Controller

The system uses sensor inputs and predefined rules to automatically control simulated home appliances and security outputs.

---

## 1. Automatic Lighting

The lighting system uses the PIR motion sensor and LDR.

### Inputs

- PIR motion status
- LDR light level

### Logic

```text
IF Motion = DETECTED
AND Room = DARK
        │
        ▼
   Light = ON
````

When no motion is detected for the configured timeout:

```text
IF Motion = NOT DETECTED
AND Timeout Reached
        │
        ▼
   Light = OFF
```

### Threshold

```text
LDR Value < 1800 → DARK
LDR Value >= 1800 → BRIGHT
```

### Example

```text
Dark + Motion
      ↓
Light ON
```

```text
Bright + Motion
      ↓
Automatic Light remains OFF
```

---

## 2. Temperature-Based Fan Control

The DHT22 provides the temperature value.

The fan uses two temperature thresholds.

### Fan ON

```text
Temperature >= 30°C
        ↓
     Fan ON
```

### Fan OFF

```text
Temperature <= 28°C
        ↓
     Fan OFF
```

### Hysteresis

The system does not immediately change the fan state between 28°C and 30°C.

```text
Temperature >= 30°C
        ↓
     FAN ON

28°C < Temperature < 30°C
        ↓
 Maintain Previous State

Temperature <= 28°C
        ↓
     FAN OFF
```

This prevents unnecessary rapid switching when the temperature is close to the control threshold.

---

## 3. Security Logic

The security system uses the security switch and PIR sensor.

### Security OFF

```text
Security = OFF
        ↓
Alarm = OFF
Red LED = OFF
Green LED = ON
```

### Security ON

```text
Security = ON
        ↓
Security System ARMED
```

### Intruder Detection

```text
Security = ON
        +
Motion = DETECTED
        ↓
┌─────────────────────┐
│   INTRUDER ALERT     │
├─────────────────────┤
│ Buzzer   → ON        │
│ Red LED  → ON        │
│ Green LED → OFF      │
└─────────────────────┘
```

When security is enabled without detected motion:

```text
Security = ARMED
Motion = NOT DETECTED
        ↓
Alarm = OFF
```

---

## 4. Manual Light Control

The manual light switch is connected to GPIO 18.

When the switch is pressed:

```text
Button Press
     ↓
Manual Light Control
     ↓
Toggle Light State
```

The light can therefore be controlled manually in addition to automatic operation.

---

## 5. Manual Fan Control

The manual fan switch is connected to GPIO 19.

When pressed:

```text
Button Press
     ↓
Manual Fan Control
     ↓
Toggle Fan State
```

---

## 6. System Processing Sequence

The main program repeatedly performs the following operations:

```text
START
  │
  ▼
Initialize Sensors and Outputs
  │
  ▼
Read PIR
  │
  ▼
Read LDR
  │
  ▼
Read DHT22
  │
  ▼
Check Security
  │
  ▼
Check Manual Controls
  │
  ▼
Process Automatic Lighting
  │
  ▼
Process Fan Control
  │
  ▼
Update Outputs
  │
  ▼
Print System Status
  │
  ▼
Repeat
```

---

## 7. Control Priority

The system processes safety and user controls before applying automatic behaviour.

### Security

Security conditions are continuously checked so that an active security condition can trigger the alarm.

### Manual Control

Manual light and fan controls can override their corresponding automatic behaviour.

### Automatic Control

When manual control is not active, the system uses sensor values to control the light and fan.

---

## 8. Decision Summary

| Input Condition         | Output       |
| ----------------------- | ------------ |
| Dark + Motion           | Light ON     |
| No Motion + Timeout     | Light OFF    |
| Temperature ≥ 30°C      | Fan ON       |
| Temperature ≤ 28°C      | Fan OFF      |
| Security OFF            | Alarm OFF    |
| Security ON + No Motion | Alarm OFF    |
| Security ON + Motion    | Alarm ON     |
| Manual Light Button     | Toggle Light |
| Manual Fan Button       | Toggle Fan   |

---

## 9. Python Dashboard Logic

The Streamlit dashboard provides a visual representation of the automation logic.

### Dashboard Controls

The user can simulate:

* Temperature
* Motion
* Room darkness
* Security mode
* Manual light control
* Manual fan control

### Dashboard Alert

```text
Security = ON
Motion = ON
        ↓
INTRUDER ALERT
```

### Dashboard Fan

```text
Temperature >= 30°C
        ↓
FAN ON
```

### Dashboard Light

```text
Dark Room + Motion
        ↓
LIGHT ON
```

---

## 10. Overall Automation Model

```text
              SENSOR INPUTS
                    │
        ┌───────────┼───────────┐
        ▼           ▼           ▼
       PIR         LDR         DHT22
        │           │           │
        └───────────┼───────────┘
                    ▼
             ┌─────────────┐
             │    ESP32    │
             │ Control     │
             │ Logic       │
             └──────┬──────┘
                    │
        ┌───────────┼───────────┐
        ▼           ▼           ▼
      LIGHT         FAN       SECURITY
        │           │           │
        ▼           ▼      ┌────┴────┐
      LED          LED      ▼         ▼
                         RED LED    BUZZER
```

The automation logic is designed to demonstrate sensor-driven decision making, actuator control, security monitoring, and manual override in a single embedded system.