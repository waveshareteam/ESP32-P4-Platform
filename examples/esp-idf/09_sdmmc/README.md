# SDMMC

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Mount an SD card, write and rename test files, read them back and unmount the card.

## Hardware Required

An ESP32-P4 board with a connected SDMMC slot, an SD card and a USB data cable.

## How to Run

In the [ESP-IDF environment](../../../README.md), run these commands here for NANO or substitute your [board name](../../../docs/ESP32P4_REVISION_CONFIG.md). Check SD/MMC Example Configuration for bus width, GPIOs, formatting and SD power settings.

```bash
python -m pip install esp-bmgr-assist==0.8.4
idf.py bmgr -b esp32_p4_nano
idf.py set-target esp32p4
idf.py menuconfig
idf.py build flash monitor
```

## Expected Result

The monitor prints card information and file-operation results for hello.txt, foo.txt and nihao.txt.

## Troubleshooting

Formatting options erase card data; verify bus width and the board-specific SD power configuration before enabling them.
