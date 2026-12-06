# esp32 led strip example project

The ESP32 drives 35 WS2812 pixels on GPIO 13 using Espressif's `led_strip` component (RMT backend). Pixel 0 starts dim white. Press the active-low button on GPIO 0 to move back one pixel, or GPIO 4 to move forward; both directions wrap around.

## Local environment setup

This project uses ESP-IDF 6.1.1 installed by Espressif in `~/.espressif`. Activate it in each new shell before running ESP-IDF tools:

```bash
source "$HOME/.espressif/tools/activate_idf_v6.1.1.sh"
```

New terminals opened in Zed activate this environment automatically through `.zed/settings.json`.

Verify the active SDK:

```bash
idf.py --version
```

The expected output is `ESP-IDF v6.1.1`.

## Build, flash, and monitor

```bash
idf.py build
idf.py flash
idf.py monitor
```

To flash and immediately open the serial monitor, run:

```bash
idf.py flash monitor
```

Exit the monitor with `Ctrl+]`.
