# 显示彩条

[English](README.md) | [简体中文](README_ZH.md)

## 功能

通过ESP Board Manager 初始化显示屏，并启用硬件彩条发生器。

## 硬件需求

ESP32-P4 开发板、兼容的 DSI 显示屏和 USB 数据线。

## 怎么运行

在[指定的 ESP-IDF 环境](../../../README_ZH.md)中运行以下命令，其他型号请将 NANO 替换为[对应板名](../../../docs/ESP32P4_REVISION_CONFIG_ZH.md)。在 **ESP32-P4 DSI accessory** 中选择连接的 LCD。

```bash
python -m pip install esp-bmgr-assist==0.8.4
idf.py bmgr -b esp32_p4_nano
idf.py set-target esp32p4
idf.py menuconfig
idf.py build flash monitor
```

## 预期现象

背光点亮，LCD 显示竖向彩条。

## 常见问题

运行彩条测试前，请在 **ESP32-P4 DSI accessory** 中选择实际连接的屏幕。
