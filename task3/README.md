# Task 3 - Ultrasonic Distance Measurement

## Hardware
- ESP32 development board
- HC-SR04 ultrasonic sensor
- 1k ohm resistor
- 2k ohm resistor

## Wiring

| HC-SR04 | ESP32 |
|---|---|
| VCC | 5V / VIN |
| GND | GND |
| TRIG | GPIO 18 |
| ECHO | GPIO 19 through voltage divider |

IMPORTANT: Never connect the 5V ECHO output directly to ESP32.
Use a voltage divider: 1k resistor from ECHO to GPIO19 junction,
and 2k resistor from that junction to GND.

## Build

```powershell
idf.py set-target esp32
idf.py build
```

## Flash and monitor

```powershell
idf.py -p COMx flash monitor
```

Replace COMx with your ESP32 COM port.

## Working

1. Sends a 10 microsecond TRIG pulse.
2. Measures ECHO pulse duration using esp_timer_get_time().
3. Calculates distance in centimetres.
4. Takes five readings and returns the median.
5. Handles echo timeout.

## Hardware testing

Test at 10 cm, 30 cm and 100 cm using a ruler.
Add your actual wiring photos, screenshots and demo video after testing.
Do not claim accuracy results before physical testing.
