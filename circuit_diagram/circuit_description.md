# Circuit Diagram

## Smart Home Controller

The Smart Home Controller uses an ESP32 as the main microcontroller.

The system integrates:

- PIR motion sensor
- DHT22 temperature sensor
- LDR light sensor
- Room Light LED
- Fan LED
- Security buzzer
- Red alert LED
- Green status LED
- Manual light switch
- Manual fan switch
- Security switch

## ESP32 Pin Configuration

| Component | ESP32 GPIO | Function |
|---|---:|---|
| PIR Sensor | GPIO 13 | Motion detection |
| DHT22 | GPIO 14 | Temperature |
| LDR | GPIO 34 | Analog light sensing |
| Room Light | GPIO 26 | Automatic light |
| Fan | GPIO 25 | Temperature-based fan |
| Buzzer | GPIO 27 | Security alarm |
| Red LED | GPIO 32 | Intruder alert |
| Green LED | GPIO 2 | System status |
| Manual Light | GPIO 18 | Manual light control |
| Manual Fan | GPIO 19 | Manual fan control |
| Security Switch | GPIO 23 | Security mode |

## Safety

The Wokwi implementation uses LEDs as simulated appliances. Mains-voltage appliances should not be connected directly to ESP32 GPIO pins.