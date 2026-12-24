# 摄像头画面显示

[English](README.md) | [简体中文](README_ZH.md)

## 功能

采集 MIPI-CSI 图像，经 PPA 处理后显示到所选的 DSI 屏幕。

## 硬件需求

带 PSRAM 的 ESP32-P4 开发板、兼容 DSI 显示屏、受支持的 MIPI-CSI 摄像头和 USB 数据线。

## 怎么运行

在[指定的 ESP-IDF 环境](../../../README_ZH.md)中运行以下命令，其他型号请将 NANO 替换为[对应板名](../../../docs/ESP32P4_REVISION_CONFIG_ZH.md)。在 menuconfig 中选择 LCD、摄像头传感器和输出格式。

```bash
python -m pip install esp-bmgr-assist==0.8.4
idf.py bmgr -b esp32_p4_nano
idf.py set-target esp32p4
idf.py menuconfig
idf.py build flash monitor
```

## 预期现象

LCD 显示实时摄像头画面，串口输出所选视频格式。

## 常见问题

摄像头缓冲区需要 PSRAM；默认选择 OV5647 RAW8 800 x 1280，使用其他传感器时须匹配配置。
