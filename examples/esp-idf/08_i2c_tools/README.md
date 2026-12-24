# I2C Tools

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Provide a serial console for I2C scanning and register reads and writes.

## Hardware Required

An ESP32-P4 board, a USB data cable and an optional I2C device with suitable bus pull-ups.

## How to Run

In the [ESP-IDF environment](../../../README.md), run these commands here for NANO or substitute your [board name](../../../docs/ESP32P4_REVISION_CONFIG.md). Configure SDA, SCL and optional command-history storage in Example Configuration.

```bash
python -m pip install esp-bmgr-assist==0.8.4
idf.py bmgr -b esp32_p4_nano
idf.py set-target esp32p4
idf.py menuconfig
idf.py build flash monitor
```

## Expected Result

The i2c-tools> prompt accepts help, i2cdetect, i2cconfig, i2cget and i2cset.

## Troubleshooting

Initial bus setup does not enable internal pull-ups; use board or module pull-ups and match the device register-address width.
