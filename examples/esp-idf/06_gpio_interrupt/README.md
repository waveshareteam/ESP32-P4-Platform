# GPIO Interrupt

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Pass GPIO edge events from an interrupt handler to a task, with software debounce.

## Hardware Required

An ESP32-P4 board, a USB data cable and a button or jumper on the configured input.

## How to Run

In the [ESP-IDF environment](../../../README.md), run these commands here for NANO or substitute your [board name](../../../docs/ESP32P4_REVISION_CONFIG.md). Select the input GPIO and debounce time in Example Configuration.

```bash
python -m pip install esp-bmgr-assist==0.8.4
idf.py bmgr -b esp32_p4_nano
idf.py set-target esp32p4
idf.py menuconfig
idf.py build flash monitor
```

## Expected Result

Pressing and releasing the input produces level and timestamp messages.

## Troubleshooting

The input uses a pull-up and detects both edges; configure the debounce interval for your switch.
