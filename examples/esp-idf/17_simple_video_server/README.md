# Simple Video Server

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Serve a browser camera UI, snapshots and MJPEG streams using esp_video and HTTP servers.

## Hardware Required

An ESP32-P4 board with PSRAM, a supported camera, a configured Wi-Fi or Ethernet path and a browser on the same network.

## How to Run

In the [ESP-IDF environment](../../../README.md), run these commands here for NANO or substitute your [board name](../../../docs/ESP32P4_REVISION_CONFIG.md). Configure the camera and network in menuconfig; frontend changes follow the [frontend guide](frontend/README.md).

```bash
python -m pip install esp-bmgr-assist==0.8.4
idf.py bmgr -b esp32_p4_nano
idf.py set-target esp32p4
idf.py menuconfig
idf.py build flash monitor
```

## Expected Result

Open http://esp-web.local or the address printed by the monitor; the UI uses port 80 and streams begin on port 81.

## Troubleshooting

Keep the embedded files in `frontend/gzipped`. The Waveshare ESP32-P4 Platform camera profile uses the selected board’s SCCB pins.
