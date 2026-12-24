# ESP32-P4 修订版本配置

[English](ESP32P4_REVISION_CONFIG.md) | [简体中文](ESP32P4_REVISION_CONFIG_ZH.md)

默认配置面向 v3.x 芯片；pre-v3（包括 v1.3）必须显式选择 legacy 配置。

## 选择开发板

在 ESP-IDF v6.1.1 环境中安装一次 `python -m pip install esp-bmgr-assist==0.8.4`。在所选示例或出厂工程目录中执行 `idf.py bmgr -b esp32_p4_nano`，按下表替换板名。工程通过组件管理器获取 [waveshare_boards 0.4.1](https://github.com/waveshareteam/waveshare_boards/blob/v0.4.1/docs/BOARDS_ZH.md)。

| 型号 | 板名 | 出厂 Flash | 板载网络 |
| --- | --- | --- | --- |
| ESP32-P4-NANO, ESP32-P4-Module-DEV-KIT, ESP32-P4-WIFI6-DEV-KIT | `esp32_p4_nano` | 16 MB | Wi-Fi + Ethernet |
| ESP32-P4-WIFI6 | `esp32_p4_wifi6` | 32 MB | Wi-Fi |
| ESP32-P4-WIFI6-POE-ETH | `esp32_p4_wifi6_poe_eth` | 32 MB | Wi-Fi + Ethernet |
| ESP32-P4-ETH | `esp32_p4_eth` | 32 MB | Ethernet |
| ESP32-P4-Pico | `esp32_p4_pico` | 32 MB | 无 |
| ESP32-P4-Core-DEV-KIT | `esp32_p4_core_dev_kit` | 32 MB | 无 |

普通 WIFI6-POE-ETH 使用 C6，请勿选用 C5 双频 DB 版。Core-DEV-KIT 无板载音频或 microSD，示例 09 和 12 需要相应硬件。各示例沿用原工程的 Flash 镜像设置，出厂工程自动选择表中对应的容量和功能。

同一源码目录一次只选一块板。切换型号后重新运行 `bmgr` 和 `set-target`，每组配置使用单独的构建目录与 `SDKCONFIG`。屏幕在 menuconfig 的 **ESP32-P4 DSI accessory** 中选择，示例 18 默认使用 7-A，其余显示示例默认使用 10.1-A。[出厂工程](../examples/factory/README_ZH.md)还提供独立屏幕配置文件。

## 配置对应关系

| 配置 | ESP-IDF | Arduino Chip Variant |
| --- | --- | --- |
| rev3_x，默认 | `SELECTS_REV_LESS_V3=n`，`REV_MIN_300=y` | `postv3`，400 MHz |
| rev1_3，legacy | `SELECTS_REV_LESS_V3=y`，`REV_MIN_100=y` | `prev3`，360 MHz |

ESP-IDF 没有仅识别 v1.3 的专用选项；`MIN_100` 覆盖 v1.x 系列。不同配置的 `sdkconfig`、引导程序和应用固件须分别构建和保存。

## ESP-IDF 示例

在所选 `examples/esp-idf/<示例>/` 目录中，默认运行该示例 README 的命令即使用 rev3_x。pre-v3 芯片使用独立构建目录和配置：

```bash
idf.py bmgr -b esp32_p4_nano
idf.py -B build-rev1_3 -D SDKCONFIG=build-rev1_3/sdkconfig -D "SDKCONFIG_DEFAULTS=sdkconfig.defaults;../../../config/esp32p4_rev1_3.defaults" set-target esp32p4 build flash monitor
```

## 出厂源码

在 `examples/factory/` 目录中，默认配置选择 rev3_x；需要 pre-v3 时使用工程自带的覆盖文件：

```bash
idf.py bmgr -b esp32_p4_wifi6
idf.py -B build-rev1_3 -D SDKCONFIG=build-rev1_3/sdkconfig -D "SDKCONFIG_DEFAULTS=sdkconfig.defaults;sdkconfig.rev1_3.defaults" set-target esp32p4 build flash monitor
```

## 构建覆盖

统一工作流按 `product.json` 构建 20 个 ESP-IDF 示例、9 个 Arduino 草图和一个出厂工程，均使用默认芯片配置。legacy 配置仍可在本地显式选择；自动构建不会按芯片版本扩展矩阵。
