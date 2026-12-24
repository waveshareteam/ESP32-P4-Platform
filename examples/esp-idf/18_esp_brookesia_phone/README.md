# ESP-Brookesia Phone

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Run the ESP-Brookesia phone UI and registered apps on the selected DSI display.

## Hardware Required

An ESP32-P4 board with PSRAM, a compatible DSI touch display and a USB data cable.

## How to Run

In the [ESP-IDF environment](../../../README.md), run these commands here for NANO or substitute your [board name](../../../docs/ESP32P4_REVISION_CONFIG.md). Select the connected LCD and review the ESP-Brookesia options in menuconfig.

```bash
python -m pip install esp-bmgr-assist==0.8.4
idf.py bmgr -b esp32_p4_nano
idf.py set-target esp32p4
idf.py menuconfig
idf.py build flash monitor
```

## Expected Result

The backlight turns on and the phone UI appears with a periodically updated status-bar clock.

## Troubleshooting

The default panel is 7-DSI-TOUCH-A. Select your panel under **ESP32-P4 DSI accessory** and retain three frame buffers.
