# Camera to LCD

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Capture MIPI-CSI frames, process them with PPA and display them on the selected DSI display.

## Hardware Required

An ESP32-P4 board with PSRAM, a compatible DSI display, a supported MIPI-CSI camera and a USB data cable.

## How to Run

In the [ESP-IDF environment](../../../README.md), run these commands here for NANO or substitute your [board name](../../../docs/ESP32P4_REVISION_CONFIG.md). Select the LCD, camera sensor and sensor output format in menuconfig.

```bash
python -m pip install esp-bmgr-assist==0.8.4
idf.py bmgr -b esp32_p4_nano
idf.py set-target esp32p4
idf.py menuconfig
idf.py build flash monitor
```

## Expected Result

The LCD shows live camera frames and the serial log reports the selected video format.

## Troubleshooting

Camera buffers require PSRAM; the supplied defaults select OV5647 RAW8 800 x 1280, so another sensor needs matching configuration.
