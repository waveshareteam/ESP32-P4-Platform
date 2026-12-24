# UART Loopback

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Transmit text on the configured UART and read it back on RX.

## Hardware Required

An ESP32-P4 board, a USB data cable and a jumper between the configured TX and RX GPIOs.

## How to Run

In the [ESP-IDF environment](../../../README.md), run these commands here for NANO or substitute your [board name](../../../docs/ESP32P4_REVISION_CONFIG.md). Check the UART port, baud rate and TX/RX GPIOs in Example Configuration.

```bash
python -m pip install esp-bmgr-assist==0.8.4
idf.py bmgr -b esp32_p4_nano
idf.py set-target esp32p4
idf.py menuconfig
idf.py build flash monitor
```

## Expected Result

The monitor prints the received text when TX and RX are connected.

## Troubleshooting

The loopback UART is separate from the log console; a missing jumper produces a receive-timeout warning.
