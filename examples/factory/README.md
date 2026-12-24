# Factory Demo Source

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Run the Brookesia launcher on a portrait LCD with board-specific apps for audio, Wi-Fi, and Ethernet. Network-capable boards with audio also get the Xiaozhi voice assistant.

## Hardware Required

An ESP32-P4 board with PSRAM and the display, codec, camera and storage required by the selected apps.

## How to Run

Use the [board table](../../docs/ESP32P4_REVISION_CONFIG.md) to select your board. The project loads its network, audio, SD and Flash settings automatically. This example pairs the Module-DEV-KIT with 7-DSI-TOUCH-A. See [panel options](../../firmware/README.md#build-from-source) for other displays.

```bash
python -m pip install esp-bmgr-assist==0.8.4
idf.py bmgr -b esp32_p4_nano
idf.py -B build-module-7 \
  -D 'SDKCONFIG=build-module-7/sdkconfig' \
  -D 'SDKCONFIG_DEFAULTS=sdkconfig.defaults;sdkconfig.rev3_x.defaults;config/lcd-7-a.defaults' \
  set-target esp32p4 build
```

## Expected Result

Swipe up from the bottom edge to return to the launcher. The Ethernet app shows link speed, DHCP IPv4 and gateway. After connecting to Wi-Fi or Ethernet, open Xiaozhi and enter its activation code at [xiaozhi.me](https://xiaozhi.me/) to start a voice conversation.

| Launcher preview | Brightness control preview |
| --- | --- |
| ![800 x 1280 factory home](../../docs/images/factory-home-800x1280.png) | ![720 x 1280 brightness control](../../docs/images/factory-display-720x1280.png) |

## Troubleshooting

Keep `spiffs/music/` with the project: CMake packs these audio files into the storage partition. Wi-Fi needs C6 slave firmware compatible with the host components; see the [P4 + C6 guide](../../docs/P4_C6_HOSTED_WIFI.md).
