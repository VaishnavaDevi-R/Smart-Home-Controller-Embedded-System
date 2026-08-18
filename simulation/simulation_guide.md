# Virtual Simulation

## Platform

The project is simulated using Wokwi.

## Components

- ESP32 DevKit
- PIR Motion Sensor
- DHT22
- Photoresistor
- Room Light LED
- Fan LED
- Red Alert LED
- Green Status LED
- Buzzer
- Manual Light Button
- Manual Fan Button
- Security Button

## Simulation Procedure

1. Open the Wokwi ESP32 project.
2. Load the Smart Home Controller code.
3. Start the simulation.
4. Open the Serial Monitor.
5. Change the DHT22 temperature.
6. Change the photoresistor light level.
7. Trigger the PIR sensor.
8. Test the manual switches.
9. Enable security mode.
10. Trigger motion while security is enabled.
11. Observe the LEDs and buzzer.
12. Record the test results.

## Expected Behaviour

### Automatic Lighting

Dark room + motion detected:

Light → ON

No motion for the configured timeout:

Light → OFF

### Automatic Fan

Temperature ≥ 30°C:

Fan → ON

Temperature ≤ 28°C:

Fan → OFF

### Security

Security enabled + motion detected:

- Buzzer → ON
- Red LED → ON
- Green LED → OFF
- Alarm → INTRUDER ALERT