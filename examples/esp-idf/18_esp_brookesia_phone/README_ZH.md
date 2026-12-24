# ESP-Brookesia Phone

[English](README.md) | [简体中文](README_ZH.md)

## 功能

在所选 DSI 屏幕上运行 ESP-Brookesia 手机界面和已注册应用。

## 硬件需求

带 PSRAM 的 ESP32-P4 开发板、兼容的 DSI 触摸屏和 USB 数据线。

## 怎么运行

在[指定的 ESP-IDF 环境](../../../README_ZH.md)中运行以下命令，其他型号请将 NANO 替换为[对应板名](../../../docs/ESP32P4_REVISION_CONFIG_ZH.md)。在 menuconfig 中选择连接的 LCD 并核对 ESP-Brookesia 选项。

```bash
python -m pip install esp-bmgr-assist==0.8.4
idf.py bmgr -b esp32_p4_nano
idf.py set-target esp32p4
idf.py menuconfig
idf.py build flash monitor
```

## 预期现象

背光点亮，显示手机界面，状态栏时钟周期性更新。

## 常见问题

默认屏幕为 7-DSI-TOUCH-A。请在 **ESP32-P4 DSI accessory** 中选择实际 LCD，并保持显示缓冲配置一致。
