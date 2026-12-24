# ESP32-P4 Revision Configuration

[English](ESP32P4_REVISION_CONFIG.md) | [简体中文](ESP32P4_REVISION_CONFIG_ZH.md)

The default profile targets v3.x silicon. Pre-v3 devices, including v1.3, require an explicit legacy profile.

## Select a board

In the ESP-IDF v6.1.1 environment, install `python -m pip install esp-bmgr-assist==0.8.4` once. In the example or factory project directory, run `idf.py bmgr -b esp32_p4_nano` with the board name from the table. Component Manager fetches [waveshare_boards 0.4.1](https://github.com/waveshareteam/waveshare_boards/blob/v0.4.1/docs/BOARDS_ZH.md).

| Model | Board name | Factory Flash | Onboard network |
| --- | --- | --- | --- |
| ESP32-P4-NANO, ESP32-P4-Module-DEV-KIT, ESP32-P4-WIFI6-DEV-KIT | `esp32_p4_nano` | 16 MB | Wi-Fi + Ethernet |
| ESP32-P4-WIFI6 | `esp32_p4_wifi6` | 32 MB | Wi-Fi |
| ESP32-P4-WIFI6-POE-ETH | `esp32_p4_wifi6_poe_eth` | 32 MB | Wi-Fi + Ethernet |
| ESP32-P4-ETH | `esp32_p4_eth` | 32 MB | Ethernet |
| ESP32-P4-Pico | `esp32_p4_pico` | 32 MB | None |
| ESP32-P4-Core-DEV-KIT | `esp32_p4_core_dev_kit` | 32 MB | None |

The standard WIFI6-POE-ETH uses a C6. The C5 dual-band DB profile is incompatible. Core-DEV-KIT has no onboard audio or microSD, which examples 12 and 09 respectively require. Examples keep their own image settings. The factory project selects the capacity and features listed above.

Each source directory holds one board selection. Run `bmgr` and `set-target` again when changing boards, with a separate build directory and `SDKCONFIG` for each combination. Select the panel under **ESP32-P4 DSI accessory** in menuconfig. Example 18 defaults to 7-A and the other display examples use 10.1-A. The [factory project](../examples/factory/README.md) also provides panel defaults files.

## Profile Mapping

| Profile | ESP-IDF | Arduino Chip Variant |
| --- | --- | --- |
| rev3_x, default | `SELECTS_REV_LESS_V3=n`, `REV_MIN_300=y` | `postv3`, 400 MHz |
| rev1_3, legacy | `SELECTS_REV_LESS_V3=y`, `REV_MIN_100=y` | `prev3`, 360 MHz |

ESP-IDF has no option that identifies only v1.3: `MIN_100` covers the v1.x family. Keep each profile's generated configuration, bootloader and application output separate.

## ESP-IDF Examples

Run the selected example's README commands in its `examples/esp-idf/<example>/` directory for the default rev3_x profile. For pre-v3 silicon, use a separate build directory and configuration:

```bash
idf.py bmgr -b esp32_p4_nano
idf.py -B build-rev1_3 -D SDKCONFIG=build-rev1_3/sdkconfig -D "SDKCONFIG_DEFAULTS=sdkconfig.defaults;../../../config/esp32p4_rev1_3.defaults" set-target esp32p4 build flash monitor
```

## Factory Source

In `examples/factory/`, the default profile is rev3_x. Use the project's own legacy override for pre-v3 silicon:

```bash
idf.py bmgr -b esp32_p4_wifi6
idf.py -B build-rev1_3 -D SDKCONFIG=build-rev1_3/sdkconfig -D "SDKCONFIG_DEFAULTS=sdkconfig.defaults;sdkconfig.rev1_3.defaults" set-target esp32p4 build flash monitor
```

## Build Coverage

The shared workflow builds 20 ESP-IDF examples, nine Arduino sketches and one factory project using the versions in `product.json` and the default silicon profile. Legacy profiles remain available for explicit local builds; the automated matrix does not expand by chip revision.
