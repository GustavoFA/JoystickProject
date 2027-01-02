# Firmware commands

Quick reference for building, flashing and debugging the controller firmware with ESP-IDF.

## 1. Load the ESP-IDF environment

`idf.py` only works in a terminal where the ESP-IDF environment is loaded. Run this once per terminal session:

```bash
. ~/.espressif/v6.0.2/esp-idf/export.sh
```

To make it shorter, add an alias to `~/.bashrc`:

```bash
alias get_idf='. ~/.espressif/v6.0.2/esp-idf/export.sh'
```

Then just run `get_idf` in each new terminal.

> If the project's Python `.venv` is active, run `deactivate` first. The two environments should not be mixed.

## 2. Go to the project folder

`idf.py` must run inside the ESP-IDF project, not in the repository root:

```bash
cd firmware/controller
```

Or run from the repository root with `-C`:

```bash
idf.py -C firmware/controller build
```

## 3. Common commands

| Command | What it does |
|---|---|
| `idf.py set-target esp32` | Select the chip (only needed once, or when changing chips) |
| `idf.py build` | Build the firmware |
| `idf.py -p /dev/ttyUSB0 flash` | Flash the board |
| `idf.py -p /dev/ttyUSB0 monitor` | Open the serial monitor |
| `idf.py -p /dev/ttyUSB0 build flash monitor` | Build, flash and monitor in one command |
| `idf.py menuconfig` | Open the configuration menu |
| `idf.py size` | Show memory usage of the firmware |
| `idf.py fullclean` | Delete the build folder (next build starts from scratch) |

Exit the monitor with **`Ctrl + [`**.

## 4. Finding the serial port

Plug in the board and run:

```bash
ls /dev/ttyUSB* /dev/ttyACM*
```

- `/dev/ttyUSB0`: boards with a USB-to-serial chip (CP2102, CH340), common on ESP32 DevKits
- `/dev/ttyACM0`: boards using native USB (ESP32-S3)

If you omit `-p`, `idf.py` tries to detect the port automatically.

## 5. Troubleshooting

| Problem | Cause and fix |
|---|---|
| `idf.py: command not found` | Environment not loaded. Run `get_idf` (step 1). |
| `CMakeLists.txt not found in project directory` | Wrong folder. Run inside `firmware/controller` or use `-C` (step 2). |
| `Permission denied: '/dev/ttyUSB0'` | Your user is not in the `dialout` group. Run `sudo usermod -aG dialout $USER`, then log out and back in. |
| `No module named 'idf_component_manager'` | ESP-IDF Python environment is incomplete. Run `~/.espressif/v6.0.2/esp-idf/install.sh esp32`, then load the environment again (step 1). |
| Flashing fails with `Failed to connect` | Hold the **BOOT** button on the board while flashing starts, then release it. |
| Build fails after renaming files or components | Run `idf.py fullclean`, then build again. |

## Versions

| Tool | Version |
|---|---|
| ESP-IDF | v6.0.2 |
| Target | esp32 |
