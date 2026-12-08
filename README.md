# weather-station

Firmware for a small solar-powered weather station on an ESP32. Every five minutes it reads a BME280 (temperature,
humidity, pressure), an anemometer and a tipping-bucket rain gauge, and sends the reading over Wi-Fi to the
[dashboard](../weather-dashboard).

## Hardware

- ESP32 DevKitC, 6 V solar panel, 18650 cell with a TP4056 charger
- BME280 on I²C (SDA 21, SCL 22)
- Anemometer on GPIO 26, rain gauge on GPIO 27 (both reed switches to ground)

Wiring details: [docs/wiring.md](docs/wiring.md).

## Building

```sh
cd firmware
pio run -t upload
```
