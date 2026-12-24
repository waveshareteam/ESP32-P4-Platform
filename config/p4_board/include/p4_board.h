// SPDX-License-Identifier: Apache-2.0
#pragma once
#include "sdkconfig.h"
#include "driver/i2c_master.h"
#include "esp_board_manager.h"
#if CONFIG_ESP_BOARD_DEV_AUDIO_CODEC_SUPPORT
#include "esp_codec_dev.h"
#endif

#ifdef __cplusplus
extern "C" {
#endif

esp_err_t p4_i2c_acquire(i2c_master_bus_handle_t *bus);
#if CONFIG_ESP_BOARD_DEV_AUDIO_CODEC_SUPPORT
esp_err_t p4_audio_open(esp_codec_dev_handle_t *speaker, esp_codec_dev_handle_t *mic);
#endif

#ifdef __cplusplus
}
#endif
