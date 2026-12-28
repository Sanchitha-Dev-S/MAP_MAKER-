# MAP_MAKER


Starter project: ESP32-S2 sensor data → Socket server→ future 2D map.

## Project structure

- `firmware/Sketch` — ESP32-S2 firmware
- `python/server.py` — receives sensor readings



## 1. Configure the ESP32-S2

Open the `.ino` file and set `SERVER_HOST` to an address that the Wokwi simulation can reach.

**Important:** `localhost` inside Wokwi is not your laptop. The Wokwi browser simulation needs a supported gateway/bridge route to reach a server running on your computer. A laptop LAN IP alone may not be reachable from the public Wokwi simulation.

## 3. Hardware pins in this starter

- HC-SR04: TRIG GPIO 2, ECHO GPIO 10
- MPU6050: SDA GPIO 8, SCL GPIO 9

Check these pins against your exact ESP32-S2 board. For a physical HC-SR04, protect the ESP32-S2's 3.3 V echo input with a suitable voltage divider.

## Current status

- [x] Wi-Fi connection code
- [x] Ultrasonic distance reading
- [x] MPU6050 gyroscope Z reading
- [x] TCP POST sender
- [ ] Configure Wokwi-to-laptop gateway/bridge
- [ ] Validate sensor readings
- [ ] Estimate device pose/position
- [ ] Build 2D map

**Mapping note:** Gyroscope data estimates rotation, not absolute position. A reliable map needs an additional position-estimation method and sensor calibration.
