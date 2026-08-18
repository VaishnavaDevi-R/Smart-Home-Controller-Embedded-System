# Automation Logic

## Smart Home Controller

The Smart Home Controller uses sensor inputs and predefined rules to automatically control the simulated home appliances and security system.

---

## 1. Automatic Lighting

The lighting system uses the **PIR motion sensor** and **LDR/photoresistor**.

### Inputs

- PIR motion status
- LDR light level

### Logic

```text
Motion Detected + Dark Room
            ↓
        Light ON
````

If there is no motion for the configured timeout:

```text
No Motion + Timeout Reached
            ↓
        Light OFF
```

### LDR Threshold

```text
LDR Value < 1800  → DARK
LDR Value >= 1800 → BRIGHT
```

### Example

```text
Dark Room
   +
Motion Detected
   ↓
Light ON
```

---

## 2. Temperature-Based Fan Control

The **DHT22 temperature sensor** is used to control the fan.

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

The system maintains the previous fan state when the temperature is between the two thresholds.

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

This prevents unnecessary rapid switching of the fan around the threshold temperature.

---

## 3. Security Logic

The security system uses the **security switch** and **PIR motion sensor**.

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
INTRUDER ALERT
```

When an intruder is detected:

```text
Buzzer    → ON
Red LED   → ON
Green LED → OFF
Alarm     → INTRUDER ALERT
```

When security is armed but no motion is detected:

```text
Security = ARMED
Motion = NOT DETECTED
      ↓
Alarm = OFF
```

---

## 4. Manual Light Control

The manual light switch is connected to **GPIO 18**.

When the switch is pressed:

```text
Button Press
     ↓
Manual Light Control
     ↓
Toggle Light State
```

The manual control allows the user to toggle the simulated room light.

---

## 5. Manual Fan Control

The manual fan switch is connected to **GPIO 19**.

When the switch is pressed:

```text
Button Press
     ↓
Manual Fan Control
     ↓
Toggle Fan State
```

The manual control allows the user to toggle the simulated fan.

---

## 6. System Processing Sequence

The ESP32 continuously performs the following sequence:

```text
START
  │
  ▼
Initialize Sensors and Outputs
  │
  ▼
Read PIR Sensor
  │
  ▼
Read LDR Sensor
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
Display System Status
  │
  ▼
Repeat
```

---

## 7. Decision Table

| Condition                   | Result                      |
| --------------------------- | --------------------------- |
| Dark + Motion Detected      | Light ON                    |
| No Motion + Timeout         | Light OFF                   |
| Temperature >= 30°C         | Fan ON                      |
| Temperature <= 28°C         | Fan OFF                     |
| 28°C < Temperature < 30°C   | Maintain Previous Fan State |
| Security OFF                | Alarm OFF                   |
| Security ON + No Motion     | Alarm OFF                   |
| Security ON + Motion        | Intruder Alert              |
| Manual Light Button Pressed | Toggle Light                |
| Manual Fan Button Pressed   | Toggle Fan                  |

---

## 8. Python Dashboard Logic

The Streamlit dashboard provides a visual representation of the smart home automation system.

The dashboard allows simulation of:

* Temperature
* Motion detection
* Room darkness
* Security mode
* Manual light control
* Manual fan control

### Dashboard Light Automation

```text
Dark Room + Motion
       ↓
    Light ON
```

### Dashboard Fan Automation

```text
Temperature >= 30°C
       ↓
    Fan ON
```

### Dashboard Security

```text
Security ON + Motion
       ↓
 INTRUDER ALERT
```

---

## 9. Overall Automation Model

```text
                 SENSOR INPUTS
                      │
        ┌─────────────┼─────────────┐
        │             │             │
        ▼             ▼             ▼
       PIR           LDR          DHT22
    Motion        Brightness   Temperature
        │             │             │
        └─────────────┼─────────────┘
                      ▼
                ┌───────────┐
                │   ESP32   │
                │ Controller│
                └─────┬─────┘
                      │
             ┌────────┼────────┐
             │        │        │
             ▼        ▼        ▼
           LIGHT      FAN    SECURITY
             │        │        │
             ▼        ▼     ┌──┴───┐
            LED       LED    ▼      ▼
                          RED LED  BUZZER
```

---

## 10. Summary

The automation logic combines:

* Motion sensing
* Light-level sensing
* Temperature monitoring
* Automatic appliance control
* Manual control
* Security monitoring
* Intruder detection
* Temperature hysteresis

The ESP32 processes the sensor inputs continuously and updates the simulated outputs according to the defined control rules.