# Joystick Project

An open-source game controller designed from scratch: hardware (KiCad), firmware (ESP32 + FreeRTOS), and a 3D-printable casing. Anyone can build, modify, and create their own version.

## Summary

The project is divided into two stages: the Evaluation Kit (EVK) and the Product Version (PV). The EVK is a development board used to test and validate the hardware features and components of the controller. The PV is the controller itself, in its final form factor.

## Evaluation Kit (EVK)

### Status

The current focus is the EVK hardware.

- **Hardware:** schematic and PCB layout complete (KiCad), boards not ordered or tested yet. Current prototype on breadboard (ESP32 DevKit).
- **Firmware:** status LED driver done, push buttons next.

### Planned features

| Feature | Quantity | Control interface | Notes |
|---|---|---|---|
| Action buttons | 4 | A, B, X, Y | Push buttons |
| Direction pad | 4 | Right, Left, Up, Down | Push buttons |
| Bumpers | 2 | R1, L1 | Side buttons |
| Triggers | 2 | R2, L2 | Rotary potentiometers |
| Analog sticks | 2 | X, Y, L3, R3 | Potentiometer joystick modules with push button |
| Pause / Select | 2 | Pause, Select | Push buttons |
| Power | 1 | On/off, control menu | Push button |
| LED | 1 | Status indication | RGB LED, above the power button |
| Mode switch | 1 | ESP-NOW (via dongle) or BLE | Selects the connection mode |

- **MCU:** ESP32 (Wi-Fi/ESP-NOW and BLE on a single chip). The EVK uses a 30-pin ESP32 DevKit V1. The variant for the PV is still to be defined.
- **Button inputs:** two 74HC165 shift registers read the 14 buttons (action, direction pad, bumpers, L3/R3, Pause/Select) to save GPIOs. The power button has its own GPIO.
- **Firmware:** ESP-IDF with FreeRTOS.

Detailed requirements: [docs/evk/requirements.md](docs/evk/requirements.md)

## Product Version (PV)

### Status

Not started yet.

### Planned features

Planned for the first version, in addition to the EVK features:

- Rumble motors
- Battery level monitoring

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
