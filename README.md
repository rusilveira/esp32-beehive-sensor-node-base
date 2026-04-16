# ESP32 Beehive Sensor Node Base

Stable base firmware for an ESP32 beehive sensor node with load cell measurement, dual DHT22 monitoring and OLED display.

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

## Status

This version has been validated on bench tests with:

- stable weight reading
- functional tare and calibration
- valid DHT22 readings
- OLED display operation
- integrated modular firmware execution