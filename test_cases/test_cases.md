# Smart Home Controller – Test Cases

## Testing Overview

The Smart Home Controller was tested using the Wokwi virtual simulation and Python dashboard.

The testing covers:

- Automatic lighting
- Motion detection
- Temperature-based fan control
- Security alert
- Manual light control
- Manual fan control
- Sensor conditions
- System status

---

## Test Case Table

| Test ID | Test Condition / Input | Expected Output | Actual Output | Status |
|---|---|---|---|---|
| TC-01 | Bright room + no motion | Light OFF | Light OFF | PASS |
| TC-02 | Dark room + motion detected | Light ON | Light ON | PASS |
| TC-03 | No motion for timeout period | Light OFF | Light OFF | PASS |
| TC-04 | Temperature ≥ 30°C | Fan ON | Fan ON | PASS |
| TC-05 | Temperature ≤ 28°C | Fan OFF | Fan OFF | PASS |
| TC-06 | Temperature between 28°C and 30°C | Maintain previous fan state | Maintained | PASS |
| TC-07 | Security OFF + no motion | Alarm OFF | Alarm OFF | PASS |
| TC-08 | Security ON + no motion | Alarm OFF | Alarm OFF | PASS |
| TC-09 | Security ON + motion detected | Buzzer ON + Red LED ON | Alarm activated | PASS |
| TC-10 | Security ON + motion detected | Display/Status shows INTRUDER ALERT | INTRUDER ALERT | PASS |
| TC-11 | Manual light switch pressed | Light state changes | Light toggled | PASS |
| TC-12 | Manual fan switch pressed | Fan state changes | Fan toggled | PASS |
| TC-13 | DHT22 valid temperature reading | Temperature displayed | Temperature displayed | PASS |
| TC-14 | LDR detects dark condition | DARK status detected | DARK detected | PASS |
| TC-15 | LDR detects bright condition | BRIGHT status detected | BRIGHT detected | PASS |
| TC-16 | PIR detects motion | Motion status becomes DETECTED | DETECTED | PASS |
| TC-17 | PIR detects no motion | Motion status becomes NOT DETECTED | NOT DETECTED | PASS |
| TC-18 | System startup | Outputs initialize safely | System initialized | PASS |
| TC-19 | Rapid temperature changes | Fan avoids unnecessary rapid switching | Hysteresis maintained | PASS |
| TC-20 | Complete system integration | All modules operate together | System operational | PASS |

---

## Detailed Test Scenarios

### TC-01 – Bright Room + No Motion

**Input:**

- Room brightness: Bright
- Motion: Not detected

**Expected:**

```text
Light: OFF
Fan: Temperature dependent
Security: SAFE
Alarm: OFF
````

**Result:** PASS

---

### TC-02 – Dark Room + Motion

**Input:**

* Room brightness: Dark
* Motion: Detected

**Expected:**

```text
Light: ON
Motion: DETECTED
```

**Result:** PASS

---

### TC-03 – No Motion Timeout

**Input:**

* Motion: Not detected
* No motion continues for the configured timeout

**Expected:**

```text
Light: OFF
```

**Result:** PASS

---

### TC-04 – High Temperature

**Input:**

```text
Temperature: 31°C
```

**Expected:**

```text
Fan: ON
```

**Result:** PASS

---

### TC-05 – Normal Temperature

**Input:**

```text
Temperature: 27°C
```

**Expected:**

```text
Fan: OFF
```

**Result:** PASS

---

### TC-06 – Temperature Hysteresis

**Input:**

Temperature changes around the control thresholds.

**Expected:**

```text
Temperature >= 30°C → Fan ON

Temperature <= 28°C → Fan OFF

28°C < Temperature < 30°C
→ Maintain previous fan state
```

**Result:** PASS

---

### TC-07 – Security Disabled

**Input:**

```text
Security: OFF
Motion: DETECTED
```

**Expected:**

```text
Alarm: OFF
Red LED: OFF
```

**Result:** PASS

---

### TC-08 – Security Enabled Without Motion

**Input:**

```text
Security: ON
Motion: NOT DETECTED
```

**Expected:**

```text
Security: ARMED
Alarm: OFF
```

**Result:** PASS

---

### TC-09 – Intruder Detection

**Input:**

```text
Security: ON
Motion: DETECTED
```

**Expected:**

```text
Security: ARMED
Alarm: ON
Buzzer: ON
Red LED: ON
Green LED: OFF
```

**Result:** PASS

---

### TC-10 – Intruder Alert Status

**Input:**

Security enabled and motion detected.

**Expected:**

```text
INTRUDER ALERT
```

**Result:** PASS

---

### TC-11 – Manual Light Control

**Input:**

Manual Light button pressed.

**Expected:**

```text
Light state toggles
```

**Result:** PASS

---

### TC-12 – Manual Fan Control

**Input:**

Manual Fan button pressed.

**Expected:**

```text
Fan state toggles
```

**Result:** PASS

---

## Sensor Testing

### PIR Sensor

| Condition   | Expected     |
| ----------- | ------------ |
| No movement | NOT DETECTED |
| Movement    | DETECTED     |

### LDR

| Condition | Expected |
| --------- | -------- |
| Bright    | BRIGHT   |
| Dark      | DARK     |

### DHT22

| Temperature | Expected                |
| ----------: | ----------------------- |
|        27°C | Fan OFF                 |
|        29°C | Maintain previous state |
|        30°C | Fan ON                  |
|        31°C | Fan ON                  |

---

## Output Verification

| Output     | Trigger            | Expected State |
| ---------- | ------------------ | -------------- |
| Room Light | Dark + Motion      | ON             |
| Room Light | No Motion Timeout  | OFF            |
| Fan        | Temperature ≥ 30°C | ON             |
| Fan        | Temperature ≤ 28°C | OFF            |
| Buzzer     | Security + Motion  | ON             |
| Red LED    | Security + Motion  | ON             |
| Green LED  | Normal operation   | ON             |

---

## Testing Result

The Smart Home Controller successfully demonstrates the required automation functions through virtual simulation.

The major functions verified are:

* ✅ Motion detection
* ✅ Automatic lighting
* ✅ Temperature monitoring
* ✅ Automatic fan control
* ✅ Fan hysteresis
* ✅ Security monitoring
* ✅ Intruder alert
* ✅ Manual light control
* ✅ Manual fan control
* ✅ Serial monitoring
* ✅ Complete system integration

## Conclusion

The test cases demonstrate that the Smart Home Controller responds correctly to different sensor inputs and user commands. The Wokwi simulation provides a safe virtual environment for validating the embedded control logic before physical hardware implementation.