// SPDX-License-Identifier: Apache-2.0
#include "p4_lvgl.h"
#include "esp_check.h"

lv_display_t *p4_lvgl_start(const esp_lv_adapter_config_t *config)
{
    if (esp_lv_adapter_init(config) != ESP_OK || p4_display_init() != ESP_OK) {
        return NULL;
    }
    esp_lv_adapter_display_config_t display = {
        .panel = p4_panel(),
        .panel_io = p4_panel_io(),
        .profile = {
            .interface = ESP_LV_ADAPTER_PANEL_IF_MIPI_DSI,
            .rotation = ESP_LV_ADAPTER_ROTATE_0,
            .hor_res = P4_LCD_WIDTH,
            .ver_res = P4_LCD_HEIGHT,
            .buffer_height = 50,
        },
        .tear_avoid_mode = ESP_LV_ADAPTER_TEAR_AVOID_MODE_TRIPLE_PARTIAL,
    };
    lv_display_t *screen = esp_lv_adapter_register_display(&display);
    esp_lcd_touch_handle_t touch = NULL;
    if (!screen || p4_touch(&touch) != ESP_OK) {
        return NULL;
    }
    const esp_lv_adapter_touch_config_t input = ESP_LV_ADAPTER_TOUCH_DEFAULT_CONFIG(screen, touch);
    if (!esp_lv_adapter_register_touch(&input) || esp_lv_adapter_start() != ESP_OK) {
        return NULL;
    }
    return screen;
}
