# ESP32 Beehive Sensor Node Base

Stable base firmware for an ESP32 beehive sensor node with load cell measurement, dual DHT22 monitoring and OLED display.

> Part of the **[Smart Beehive Monitoring System](https://github.com/rusilveira/rusilveira#smart-beehive-monitoring-system)**: [sensor node](https://github.com/rusilveira/esp32-beehive-sensor-node-lora) · [LoRa link](https://github.com/rusilveira/esp32-lora-reliable-link) · [gateway](https://github.com/rusilveira/esp32-beehive-lora-gateway) · [API](https://github.com/rusilveira/mms-backend) · [dashboard](https://github.com/rusilveira/mms-frontend)
>
> **Development stage 1 of 3.** Kept as a reference. The final firmware, with LoRa transmission, is [esp32-beehive-sensor-node-lora](https://github.com/rusilveira/esp32-beehive-sensor-node-lora).

> **TCC field campaign:** the complete system that ran in the field campaign (30/05 to 06/06/2026) is consolidated in [stingless-bee-iot](https://github.com/rusilveira/stingless-bee-iot), tag `v1.0-campanha`. This stage is kept as a development record.

## Overview

This repository contains the validated base firmware for a smart beehive sensor node built with ESP32.

It includes:

- weight measurement using HX711 and 4 load cells
- dual DHT22 temperature and humidity monitoring
- OLED SSD1306 local display
- serial-based tare and assisted calibration
- modular firmware architecture

This repository is intended to remain as a stable base version.

## Scope

Included in this repository:

- HX711 weight acquisition
- adaptive filtering
- tare and calibration flow
- dual DHT22 acquisition
- OLED display output
- modular code structure with separate managers

Not included in this repository:

- LoRa communication
- gateway node
- Wi-Fi/backend transmission
- deep sleep logic
- final field deployment version

These features are intended for future repositories.

## Hardware

- ESP32
- HX711
- 4 load cells
- 2x DHT22
- OLED SSD1306

## Pinout

| Component       | ESP32 Pin |
|----------------|-----------|
| HX711 DT       | 27        |
| HX711 SCK      | 14        |
| DHT Internal   | 13        |
| DHT External   | 17        |
| OLED SDA       | 21        |
| OLED SCL       | 22        |
| OLED RST       | 16        |

## Serial Commands

- `t` = tare
- `c` = calibration
- `s` = status
- `p` = pause

## Calibration Flow

1. Send `c` through Serial Monitor
2. Remove any load from the scale base
3. Wait for automatic tare
4. Place a known weight on the base
5. Type the known weight value in kg
6. The calibration factor is calculated and stored

## Project Structure

```text
include/
  config.h
  dht_manager.h
  display_manager.h
  loadcell_manager.h

src/
  dht_manager.cpp
  display_manager.cpp
  loadcell_manager.cpp
  main.cpp 
```

## Build and flash

Requires [PlatformIO](https://platformio.org/) (VS Code extension or CLI).

```bash
git clone https://github.com/rusilveira/esp32-beehive-sensor-node-base.git
cd esp32-beehive-sensor-node-base
pio run --target upload
pio device monitor
```

---

## Status

This version has been validated on bench tests with:

- stable weight reading
- functional tare and calibration
- valid DHT22 readings
- OLED display operation
- integrated modular firmware execution

---

## Author

**Ruan Silveira** · Industrial instrumentation technician and Electrical Engineering student  
[GitHub](https://github.com/rusilveira) · [LinkedIn](https://www.linkedin.com/in/ruan-silveira-494110257)

## License

MIT. See [LICENSE](LICENSE).
