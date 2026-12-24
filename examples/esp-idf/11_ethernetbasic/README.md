# Ethernet Basic

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Initialize Ethernet and obtain an IP address through DHCP.

## Hardware Required

An Ethernet-capable ESP32-P4 board, an Ethernet cable, a DHCP network and a USB data cable.

## How to Run

In the [ESP-IDF environment](../../../README.md), run these commands here for NANO or substitute your [board name](../../../docs/ESP32P4_REVISION_CONFIG.md). Match the PHY model, address, clock and GPIO settings to the board in menuconfig.

```bash
python -m pip install esp-bmgr-assist==0.8.4
idf.py bmgr -b esp32_p4_nano
idf.py set-target esp32p4
idf.py menuconfig
idf.py build flash monitor
```

## Expected Result

The log reports Ethernet startup, link-up and the DHCP address.

## Troubleshooting

A configured deinitialization timeout stops Ethernet after the selected interval; leave it at -1 for continuous operation.
