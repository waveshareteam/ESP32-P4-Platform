// SPDX-License-Identifier: Apache-2.0
#include "p4_board.h"
#include "esp_board_periph.h"
#include "esp_check.h"

esp_err_t p4_i2c_acquire(i2c_master_bus_handle_t *bus)
{
    return esp_board_periph_ref_handle("i2c_master", (void **)bus);
}

#if CONFIG_ESP_BOARD_DEV_AUDIO_CODEC_SUPPORT
#include "dev_audio_codec.h"
#include "periph_i2s.h"

#if (defined(CONFIG_EXAMPLE_MODE_MUSIC) || defined(CONFIG_EXAMPLE_MODE_ECHO)) && !CONFIG_EXAMPLE_BSP
// Example 12's alternate path preserves the original bus numbers and clocks.
static esp_err_t select_alternate_buses(void)
{
    i2c_master_bus_config_t *defaults;
    ESP_RETURN_ON_ERROR(esp_board_periph_get_config("i2c_master", (void **)&defaults), "audio", "I2C");
    i2c_master_bus_config_t i2c = *defaults;
    i2c.i2c_port = I2C_NUM_0;
    i2c.flags.enable_internal_pullup = true;
    ESP_RETURN_ON_ERROR(esp_board_periph_override_config("i2c_master", &i2c, sizeof(i2c)), "audio", "I2C0");

    const char *streams[] = {"i2s_audio_out", "i2s_audio_in"};
    for (int i = 0; i < 2; ++i) {
        periph_i2s_config_t *original;
        ESP_RETURN_ON_ERROR(esp_board_periph_get_config(streams[i], (void **)&original), "audio", "I2S");
        periph_i2s_config_t stream = *original;
        stream.port = I2S_NUM_0;
        stream.i2s_cfg.std.clk_cfg.mclk_multiple = I2S_MCLK_MULTIPLE_384;
        ESP_RETURN_ON_ERROR(esp_board_periph_override_config(streams[i], &stream, sizeof(stream)), "audio", "I2S0");
    }
    return ESP_OK;
}
#define P4_AUDIO_ALTERNATE 1
#endif

static esp_err_t open_codec(const char *name, esp_codec_dev_handle_t *codec)
{
    dev_audio_codec_handles_t *handles = NULL;
    dev_audio_codec_config_t *defaults;
    ESP_RETURN_ON_ERROR(esp_board_manager_get_device_config(name, (void **)&defaults), "audio", "Codec config");
    dev_audio_codec_config_t cfg = *defaults;
#ifdef P4_AUDIO_ALTERNATE
    cfg.i2c_cfg.port = I2C_NUM_0;
    cfg.i2s_cfg.port = I2S_NUM_0;
#endif
    cfg.codec_pa_cfg.hw_gain.pa_voltage = 5.0f;
    cfg.codec_pa_cfg.hw_gain.codec_dac_voltage = 3.3f;
    ESP_RETURN_ON_ERROR(esp_board_device_override_config(name, &cfg, sizeof(cfg)), "audio", "Codec gain");
    ESP_RETURN_ON_ERROR(esp_board_manager_init_device_by_name(name), "audio", "Start %s", name);
    ESP_RETURN_ON_ERROR(esp_board_manager_get_device_handle(name, (void **)&handles), "audio", "Get %s", name);
    ESP_RETURN_ON_FALSE(handles && handles->codec_dev, ESP_ERR_INVALID_STATE, "audio", "No %s", name);
    *codec = handles->codec_dev;
    return ESP_OK;
}

esp_err_t p4_audio_open(esp_codec_dev_handle_t *speaker, esp_codec_dev_handle_t *mic)
{
#ifdef P4_AUDIO_ALTERNATE
    ESP_RETURN_ON_ERROR(select_alternate_buses(), "audio", "Alternate audio buses");
#endif
    i2c_master_bus_handle_t bus;
    ESP_RETURN_ON_ERROR(p4_i2c_acquire(&bus), "audio", "Start I2C");
    // TX supplies the clock for the full duplex ES8311 stream.
    ESP_RETURN_ON_ERROR(open_codec("audio_dac", speaker), "audio", "Open speaker");
    return open_codec("audio_adc", mic);
}
#endif
