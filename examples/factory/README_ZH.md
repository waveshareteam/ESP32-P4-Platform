# 出厂演示源码

[English](README.md) | [简体中文](README_ZH.md)

## 功能

在直角竖屏运行 Brookesia 桌面，按板卡提供音频、Wi-Fi 和 Ethernet 应用。带音频且支持联网的板卡还提供小智语音助手。

## 硬件需求

带 PSRAM 的 ESP32-P4 开发板，以及所选应用需要的显示屏、编解码器、摄像头和存储设备。

## 怎么运行

在工程目录中按[板名表](../../docs/ESP32P4_REVISION_CONFIG_ZH.md)选板，工程自动加载对应的网络、音频、SD 和 Flash 参数。下例为搭配 7-DSI-TOUCH-A 的 Module-DEV-KIT，其他屏幕请参考[屏幕配置](../../firmware/README_ZH.md#从源码构建)。

```bash
python -m pip install esp-bmgr-assist==0.8.4
idf.py bmgr -b esp32_p4_nano
idf.py -B build-module-7 \
  -D 'SDKCONFIG=build-module-7/sdkconfig' \
  -D 'SDKCONFIG_DEFAULTS=sdkconfig.defaults;sdkconfig.rev3_x.defaults;config/lcd-7-a.defaults' \
  set-target esp32p4 build
```

## 预期现象

从屏幕底边上划可返回桌面。Ethernet 应用显示网线链路、协商速率、DHCP IPv4 和网关。通过 Wi-Fi 或 ETH 联网后打开小智，到 [xiaozhi.me](https://xiaozhi.me/) 输入屏幕上的激活码，即可开始语音对话。

| 启动器预览 | 亮度调节预览 |
| --- | --- |
| ![800×1280 出厂主页](../../docs/images/factory-home-800x1280.png) | ![720×1280 亮度调节](../../docs/images/factory-display-720x1280.png) |

## 常见问题

请保留 `spiffs/music/`：CMake 会将其中的音频打包到 storage 分区。Wi-Fi 需要与主机组件匹配的 C6 从机固件，参见 [P4 + C6 说明](../../docs/P4_C6_HOSTED_WIFI_ZH.md)。
