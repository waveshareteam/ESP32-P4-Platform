# I2S 音频编解码器

[English](README.md) | [简体中文](README_ZH.md)

## 功能

通过音频编解码器播放内嵌的 canon.pcm，或运行配置的麦克风回放通路。

## 硬件需求

带兼容编解码器的 ESP32-P4 开发板、扬声器或耳机；回放模式还需麦克风。

## 怎么运行

在[指定的 ESP-IDF 环境](../../../README_ZH.md)中运行以下命令，其他型号请将 NANO 替换为[对应板名](../../../docs/ESP32P4_REVISION_CONFIG_ZH.md)。在 menuconfig 中选择音乐或回放模式，并配置音量和麦克风增益。

```bash
python -m pip install esp-bmgr-assist==0.8.4
idf.py bmgr -b esp32_p4_nano
idf.py set-target esp32p4
idf.py menuconfig
idf.py build flash monitor
```

## 预期现象

日志显示 I2S 和 ES8311 初始化成功，随后开始播放或麦克风回放。

## 常见问题

如需麦克风回放，请关闭 **Use the standard board audio buses** 以切换到 I2C0 和 I2S0，再选择 **echo**。请保留工程中的 `canon.pcm`。
