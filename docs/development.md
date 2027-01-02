# Development

## Tool versions

| Tool | Version | Used for |
|---|---|---|
| Python | 3.10+ (tested with 3.14) | Scripts, license checks |
| ESP-IDF | 6.0.2 | Firmware |
| KiCad | 10 | Schematics and PCB |
| FreeCAD | TBD | Casing (3D design) |

Use the same major version of KiCad and FreeCAD. Files saved by newer versions may not open in older ones.

## Python tools

Used for license checks and helper scripts.

```bash
python3 -m venv .venv
source .venv/bin/activate        # Windows: py -m venv .venv, then .venv\Scripts\activate
pip install -r tools/requirements-dev.txt
```

### License check

```bash
reuse lint
```

Checks that every file has license and copyright information (see [REUSE](https://reuse.software)).
Until source files get SPDX headers, this command reports missing information. This is expected for now.

## Firmware

Build, flash and debug commands: see [firmware_esp_idf.md](firmware_esp_idf.md).
