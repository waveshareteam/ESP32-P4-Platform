# 第三方代码

[English](THIRD_PARTY.md)

本仓库包含或引用第三方代码，以便示例易于构建和评估。每个第三方组件仍受其自身许可证条款约束。

## 随附或示例本地代码

| 路径 | 项目或来源 | 说明 |
| --- | --- | --- |
| `examples/arduino/libraries/lvgl/` | LVGL | 为 Arduino 示例随附；请参阅该库自己的许可证文件。 |
| `examples/arduino/libraries/GFX_Library_for_Arduino/` | Arduino_GFX | 为 Arduino 显示示例随附；请参阅其元数据和许可证。 |
| `examples/arduino/libraries/board_config/gt911.*` 和 `touch.*` | [Espressif LCD 触摸组件](https://github.com/espressif/esp-bsp/tree/442c9b3f21b3fe23dfe2e7470c14b7e74c956048/components/lcd_touch) | 按 Apache-2.0 改编至 Arduino；源码头与同目录 `NOTICE` 保留归属说明。`board_config/` 中其余文件是受仓库许可证约束的 Waveshare 集成代码。 |
| `examples/arduino/examples/Audio_Playback/es8311*` | [Espressif ES8311 组件 `1.0.0~1`](https://github.com/espressif/esp-bsp/tree/4dabefca0599b2249d356cb6a08268dd5e56bbaf/components/es8311) | 按 Apache-2.0 改编至 Arduino-ESP32 I2C HAL；SPDX 文件头保留归属说明。 |
| `examples/esp-idf/18_esp_brookesia_phone/components/brookesia_core/` | ESP-Brookesia 核心相关代码 | 示例本地组件；请参阅随附文档和元数据。 |
| `examples/factory/components/XiaozhiApp/` | [Waveshare 旋钮出厂小智应用](https://github.com/waveshareteam/ESP32-P4-Knob-Touch-AMOLED-1.75/tree/7671170de4f5fe04ae9c9a9273f6b6119eb7fb0b/examples/factory/components/XiaozhiApp) 和 xiaozhi-esp32 | 源码头和 [OGG 解码及提示音许可证](../examples/factory/components/XiaozhiApp/third_party/xiaozhi_esp32/LICENSE) 保留原作者信息。唤醒模型来自 [ESP-SR 2.4.7](https://components.espressif.com/components/espressif/esp-sr/versions/2.4.7/readme)，遵循[乐鑫许可证](licenses/esp-sr.txt)。 |

## 托管组件

多个 ESP-IDF 示例使用 `idf_component.yml` 在构建期间从乐鑫组件注册表获取托管组件。生成的 `managed_components/` 目录和 `dependencies.lock` 文件属于本地构建输出，除非维护者有意固定特定依赖快照，否则不应提交。

板卡定义来自 [waveshare_boards 0.4.1](https://github.com/waveshareteam/waveshare_boards/tree/v0.4.1)。[显示适配](../config/p4_display/)保留了原 [Waveshare ESP32-P4 屏幕实现](https://github.com/waveshareteam/Waveshare-ESP32-components/tree/bfeb6e6d5737178cdde78b630c8118074da0a657/bsp/esp32_p4_platform)中的屏幕选项、时序及 ST7701 初始化表，遵循 Apache-2.0。

## 维护者说明

添加或更新第三方代码时：

- 保留随附代码的上游许可证文件。
- 在本文件或示例 README 中记录项目名称、来源和版本。
- 当这样能让仓库更精简、更易更新时，优先使用 ESP-IDF 托管组件。
