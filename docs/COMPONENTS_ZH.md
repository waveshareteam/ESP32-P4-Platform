# 托管组件与本地组件策略

[English Version](COMPONENTS.md)

本仓库使用 ESP-IDF Component Manager 管理可复用的上游依赖，并把板级或示例
专属 glue 保留在拥有它的示例旁。生成的 `managed_components/` 目录和
`dependencies.lock` 文件不提交到仓库。

## 托管版本策略

第一方 ESP32-P4 示例使用以下约束：

| 组件 | 约束 | 范围和原因 |
| --- | --- | --- |
| `waveshare/waveshare_boards` | `0.4.1` | 20 个 ESP-IDF 示例和出厂源码共用的板卡定义，按[板名表](ESP32P4_REVISION_CONFIG_ZH.md)选择 |
| `espressif/esp_lvgl_adapter` | `0.6.4` | 负责 LVGL 显示、触摸和任务锁 |
| `lvgl/lvgl` | `>=9.3,<9.6` | 示例 14、16 和 Brookesia 工程。示例 18 和出厂界面进一步限定为 `9.4.*`。适配器仍依赖 9.6 之前的头文件 |
| `espressif/esp_codec_dev` | `^2.0.0-beta4` | 与 Board Manager 的音频接口匹配，只启用 ES8311，示例 12 保留原 PCM 和 1 MiB 应用分区 |
| `espressif/esp_audio_codec` / `espressif/esp_audio_effects` | `^2.4.1` / `^1.3.0` | 出厂工程仅在 pre-v3 芯片上分别限定为 `<2.6.0` 和 `<1.4.0`。更新版本的 P4 汇编要求芯片修订版至少为 3.0 |
| `esp_new_jpeg` | `1.0.2` | 示例 17 使用的精确 JPEG helper 版本，避免无边界 major 升级 |
| `esp_video` | `>=2.2,<3.0` | 示例 16、17 和出厂摄像头使用的兼容 2.x API |
| `chmorgan/esp-audio-player` | `^1.1.0` | 出厂音频与 LVGL 示例：该版本系列声明了 IDF 6 所需的独立 I2S 驱动依赖 |
| `chmorgan/esp-file-iterator` | `1.0.0` | 出厂曲目列表；该版本只声明删除函数而未实现，产品辅助组件负责释放迭代器拥有的内存 |
| `espressif/esp_wifi_remote` | `>=1.6,<2.0` | 让生成的 `esp_wifi` 接口与所选 ESP-IDF 系列保持匹配 |
| `espressif/esp_hosted` | `>=2.12,<3.0` | 示例 10、15 的直接依赖；host/slave 兼容性还须在硬件上检查 |

不要把这些约束替换为 `"*"`。变更版本时同步更新本文，并在合并前让完整
ESP-IDF Actions 矩阵用 ESP-IDF `v6.1.1` 解析并构建每个工程。
Hosted 运行时相关变更还须完成
[P4 + C6 Hosted Wi-Fi](P4_C6_HOSTED_WIFI_ZH.md) 中的硬件检查。

## 示例本地组件

以下目录是有意维护的本地组件，不是陈旧生成物：

| 路径 | 分类 |
| --- | --- |
| `examples/esp-idf/09_sdmmc/components/sd_card` | 示例 09 自有的 SD-card helper 和测试 I/O glue |
| `examples/esp-idf/11_ethernetbasic/components/ethernet_init` | 本地 Ethernet 初始化 helper；示例 15 通过 `override_path` 复用 |
| `config/p4_board`, `config/p4_display`, `config/p4_lvgl` | 板级音频、DSI 屏幕和 LVGL 适配，示例 12、13 无需链接 LVGL |
| `examples/esp-idf/14_lvgl_demo_v9/components/lvgl_demo_support` | LVGL demo 的产品 glue，适用时包含显示行为和本地 helper |
| `examples/esp-idf/17_simple_video_server/components/example_video_common` | 带 target 条件源文件的共享视频初始化/JPEG helper |
| `examples/esp-idf/18_esp_brookesia_phone/components` | Phone demo 使用的 Brookesia 应用栈，包含本地 override path |
| `examples/factory/components/factory_ui` | 720×1280 和 800×1280 竖屏的 LVGL 公共界面；沿用 [Knob 出厂 UI](https://github.com/waveshareteam/ESP32-P4-Knob-Touch-AMOLED-1.75/tree/7671170de4f5fe04ae9c9a9273f6b6119eb7fb0b/examples/factory) 的深色卡片与蓝色控件风格，按矩形重新排版 |
| `examples/factory/components/json` | 为 Brookesia 的 json 依赖接入 IDF 6 托管 cJSON 组件 |

`idf.py bmgr` 把板名写入 `components/gen_bmgr_codes/`。构建时，[选板脚本](../config/select_board.py)读取正式板包中的对应定义，按工程所需的设备调用 ESP Board Manager 生成器。实际编译的配置位于构建目录的 `p4/components/gen_bmgr_codes/`。

原工程控制芯片修订版、分区、存储时钟及屏幕。通用板包的完整默认值和应用配置可能不同。切换板型时重新选板，并使用独立的构建目录和 sdkconfig。模板 v1 以 NANO 启动选板，出厂任务按原有默认值生成 WIFI6 的 32 MB 配置。

## CI 覆盖边界

默认 ESP-IDF matrix 发现 `examples/esp-idf/` 下 20 个直属工程，并以
`esp32p4` 为 target 构建。示例 10 的 ESP32-C2 配置和示例 12 的 ESP32-S3
BSP 配置等 target 专属文件会保留，但不会由本 P4 产品 matrix 编译。因此绿色
matrix 只证明 P4 编译，不能证明这些附加 target 或硬件运行时行为。

`examples/factory/` 中的出厂源码不属于示例矩阵，使用 `product.json` 中的
`factory_firmware.esp_idf` 单独构建。

出厂工程沿用参考工程对 Boost 的 C++23 编译设置，其余组件保持 ESP-IDF 6.1 的默认语言标准；这避免旧 Boost 头文件触发 C++26 弃用错误，未关闭编译警告检查。
