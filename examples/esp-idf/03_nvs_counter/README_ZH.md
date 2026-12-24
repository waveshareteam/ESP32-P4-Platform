# NVS 计数器

[English](README.md) | [简体中文](README_ZH.md)

## 功能

在 NVS 中保存可跨重启保留的启动计数。

## 硬件需求

ESP32-P4 开发板和 USB 数据线。

## 怎么运行

在[指定的 ESP-IDF 环境](../../../README_ZH.md)中运行以下命令，其他型号请将 NANO 替换为[对应板名](../../../docs/ESP32P4_REVISION_CONFIG_ZH.md)。

```bash
python -m pip install esp-bmgr-assist==0.8.4
idf.py bmgr -b esp32_p4_nano
idf.py set-target esp32p4
idf.py build flash monitor
```

## 预期现象

每次复位后，串口显示的 Saved boot count 都会增加。

## 常见问题

运行 idf.py erase-flash 会清除计数器及其他 Flash 数据。
