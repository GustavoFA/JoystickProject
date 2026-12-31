# Joystick Project

An open-source game controller designed from scratch: hardware (KiCad), firmware (ESP32 + FreeRTOS), and a 3D-printable casing. Anyone can build, modify, and create their own version.

## Summary

The project is divided into two stages: the Evaluation Kit (EVK) and the Product Version (PV). The EVK is a development board used to test and validate the hardware features and components of the controller. The PV is the controller itself, in its final form factor.

## Evaluation Kit (EVK)

### Status

Firmware in progress: status LED driver done, push buttons next. Hardware on breadboard (ESP32 DevKit).

### Planned features

| Feature | Quantity | Notes |
|---|---|---|
| Action buttons | 4 | Push buttons |
| D-pad | 4 | Push buttons |
| Shoulder triggers | 4 | Side buttons |
| Analog sticks | 2 | Potentiometer joystick modules |
| Pause / Select | 2 | Push buttons |
| Power | 1 | On/off push button |
| LED | 1 | RGB LED for status indication |
| Connection mode switch | 1 | ESP-NOW (via dongle) or BLE |

- **MCU:** ESP32 (Wi-Fi/ESP-NOW and BLE on a single chip). The exact variant is still to be defined.
- **Firmware:** ESP-IDF with FreeRTOS.

Detailed requirements: [docs/evk/requirements.md](docs/evk/requirements.md)

## Product Version (PV)

### Status

Not started yet.

## Repository Structure

- `docs/` – documentation (development setup, design decisions)
- `firmware/` – ESP32 firmware
- `hardware/` – KiCad projects (schematics, PCB, libraries)
- `tools/` – scripts and utilities
- `LICENSES/` – full license texts

## Getting started

Development environment setup: see [docs/development.md](docs/development.md).

Build instructions will be added once the first firmware and hardware versions are ready.

## License

Each part of the project has its own license:

- Firmware and tools: MIT License
- Hardware and mechanical designs: CERN-OHL-S-2.0
- Documentation and images: CC-BY-SA-4.0

See [LICENSE](LICENSE) and the [`LICENSES/`](LICENSES/) folder for the full texts.

## Author

[Gustavo Freitas](https://github.com/GustavoFA)
