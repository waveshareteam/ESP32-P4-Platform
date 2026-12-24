# LVGL v9 Demo

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Run the LVGL widgets demo using ESP Board Manager and the local LVGL support component.

## Hardware Required

An ESP32-P4 board with PSRAM, a compatible DSI display and GT911 touch input.

## How to Run

In the [ESP-IDF environment](../../../README.md), run these commands here for NANO or substitute your [board name](../../../docs/ESP32P4_REVISION_CONFIG.md). Select the connected panel under **ESP32-P4 DSI accessory** and keep the LVGL v9 configuration supplied by this project.

```bash
python -m pip install esp-bmgr-assist==0.8.4
idf.py bmgr -b esp32_p4_nano
idf.py set-target esp32p4
idf.py menuconfig
idf.py build flash monitor
```

## Expected Result

The display shows the LVGL widgets UI and performance monitor.

## Troubleshooting

The application uses triple partial anti-tearing mode; select the actual panel under **ESP32-P4 DSI accessory** and keep its buffer settings consistent.
