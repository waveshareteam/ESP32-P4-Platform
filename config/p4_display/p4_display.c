// SPDX-License-Identifier: Apache-2.0
// DSI accessory timings and initialization adapted from Waveshare esp32_p4_platform 2.0.1.
#include "p4_display.h"
#include "esp_board_manager_includes.h"
#include "esp_board_entry.h"
#include "gen_board_device_custom.h"
#include "esp_check.h"
#include "esp_lcd_panel_ops.h"
#include "esp_lcd_touch_gt911.h"
#include "esp_lcd_jd9365.h"
#include "esp_lcd_hx8394.h"
#include "esp_lcd_ili9881c.h"
#include "esp_lcd_ota7290b.h"
#include "esp_lcd_ek79007.h"
#include "esp_lcd_st7701.h"
#include "st7701_init.h"

static const char *TAG = "p4_display";
static dev_display_lcd_handles_t *lcd;
static esp_lcd_touch_handle_t touch;
static i2c_master_bus_handle_t bus;
static const dev_custom_lcd_brightness_config_t *backlight;

static esp_err_t brightness_device(i2c_master_dev_handle_t *device)
{
    const i2c_device_config_t cfg = {
        .device_address = backlight->i2c_address,
        .scl_speed_hz = backlight->scl_speed_hz,
    };
    return i2c_master_bus_add_device(bus, &cfg, device);
}

esp_err_t p4_brightness(int percent)
{
    i2c_master_dev_handle_t device;
    ESP_RETURN_ON_ERROR(brightness_device(&device), TAG, "Backlight");
    uint8_t cmd[] = {backlight->brightness_register, percent <= 0 ? 0 : percent >= 100 ? 255 : 255 * percent / 100};
    esp_err_t ret = i2c_master_transmit(device, cmd, sizeof(cmd), 50);
    i2c_master_bus_rm_device(device);
    return ret;
}

int p4_brightness_read(void)
{
    uint8_t raw = 0;
    i2c_master_dev_handle_t device;
    if (brightness_device(&device) != ESP_OK) {
        return backlight->default_percent;
    }
    esp_err_t err = i2c_master_transmit_receive(device, &backlight->brightness_register, 1, &raw, 1, 50);
    i2c_master_bus_rm_device(device);
    return err == ESP_OK ? (raw * 100 + 127) / 255 : backlight->default_percent;
}

#if CONFIG_P4_LCD_COLOR_FORMAT_RGB888
#define PIXEL_FORMAT LCD_COLOR_PIXEL_FORMAT_RGB888
#define COLOR_FORMAT LCD_COLOR_FMT_RGB888
#define BITS 24
#else
#define PIXEL_FORMAT LCD_COLOR_PIXEL_FORMAT_RGB565
#define COLOR_FORMAT LCD_COLOR_FMT_RGB565
#define BITS 16
#endif

// Board Manager owns the bus and DBI handle. The accessory determines the
// vendor command table and DPI timings, including the two different 800x1280 panels.
esp_err_t lcd_dsi_panel_factory_entry_t(esp_lcd_dsi_bus_handle_t dsi,
                                      dev_display_lcd_config_t *cfg,
                                      dev_display_lcd_handles_t *handles)
{
#if CONFIG_BSP_LCD_TYPE_1024_600_7_INCH_C || CONFIG_BSP_LCD_TYPE_480_800_4_INCH_A || CONFIG_BSP_LCD_TYPE_480_800_4_3_INCH_A
    i2c_master_dev_handle_t power;
    if (brightness_device(&power) == ESP_OK) {
        const uint8_t sequence[][2] = {{0x95, 0x11}, {0x95, 0x17}, {0x96, 0}, {0x96, 0xff}};
        for (int i = 0; i < 4; i++) {
            i2c_master_transmit(power, sequence[i], 2, 50);
        }
        i2c_master_bus_rm_device(power);
    }
#endif
#if CONFIG_BSP_LCD_TYPE_720_1280_7_INCH_A
    esp_lcd_dpi_panel_config_t dpi = ILI9881C_720_1280_PANEL_60HZ_DPI_CONFIG(PIXEL_FORMAT);
    ili9881c_vendor_config_t vendor = {.mipi_config.lane_num = 2};
    #define CREATE_PANEL esp_lcd_new_panel_ili9881c
#elif CONFIG_BSP_LCD_TYPE_720_1280_5_INCH_A
    esp_lcd_dpi_panel_config_t dpi = HX8394_720_1280_PANEL_30HZ_DPI_CONFIG(PIXEL_FORMAT);
    hx8394_vendor_config_t vendor = {.mipi_config.lane_num = 2};
    #define CREATE_PANEL esp_lcd_new_panel_hx8394
#elif CONFIG_BSP_LCD_TYPE_480_1920_8_8_INCH_A
    esp_lcd_dpi_panel_config_t dpi = OTA7290B_480_1920_PANEL_60HZ_DPI_CONFIG(PIXEL_FORMAT);
    ota7290b_vendor_config_t vendor = {0};
    #define CREATE_PANEL esp_lcd_new_panel_ota7290b
#elif CONFIG_BSP_LCD_TYPE_1024_600_7_INCH_C
    esp_lcd_dpi_panel_config_t dpi = EK79007_1024_600_PANEL_60HZ_CONFIG_CF(COLOR_FORMAT);
    ek79007_vendor_config_t vendor = {0};
    #define CREATE_PANEL esp_lcd_new_panel_ek79007
#elif CONFIG_BSP_LCD_TYPE_480_800_4_INCH_A || CONFIG_BSP_LCD_TYPE_480_800_4_3_INCH_A
    esp_lcd_dpi_panel_config_t dpi = {
        .dpi_clk_src = MIPI_DSI_DPI_CLK_SRC_DEFAULT, .dpi_clock_freq_mhz = 30,
        .in_color_format = COLOR_FORMAT,
        .video_timing = {.h_size = 480, .v_size = 800,
            .hsync_back_porch = 42, .hsync_pulse_width = 12, .hsync_front_porch = 42,
            .vsync_back_porch = 2, .vsync_pulse_width = 8, .vsync_front_porch = 60},
    };
    st7701_vendor_config_t vendor = {
        .init_cmds = vendor_specific_init_default,
        .init_cmds_size = sizeof(vendor_specific_init_default) / sizeof(st7701_lcd_init_cmd_t),
        .flags.use_mipi_interface = 1,
    };
    #define CREATE_PANEL esp_lcd_new_panel_st7701
#else
    #if CONFIG_BSP_LCD_TYPE_720_1280_9_INCH_B || CONFIG_BSP_LCD_TYPE_720_1280_10_1_INCH_B
    esp_lcd_dpi_panel_config_t dpi = JD9365_720_1280_PANEL_60HZ_DPI_CONFIG(PIXEL_FORMAT);
    #elif CONFIG_BSP_LCD_TYPE_720_720_4_INCH
    esp_lcd_dpi_panel_config_t dpi = JD9365_720_720_PANEL_60HZ_DPI_CONFIG(PIXEL_FORMAT);
    #elif CONFIG_BSP_LCD_TYPE_800_800_3_4_INCH
    esp_lcd_dpi_panel_config_t dpi = JD9365_800_800_PANEL_60HZ_DPI_CONFIG(PIXEL_FORMAT);
    #else
    esp_lcd_dpi_panel_config_t dpi = JD9365_800_1280_PANEL_60HZ_DPI_CONFIG(PIXEL_FORMAT);
    #endif
    jd9365_vendor_config_t vendor = {.mipi_config.lane_num = 2};
    #define CREATE_PANEL esp_lcd_new_panel_jd9365
#endif
    dpi.num_fbs = CONFIG_P4_LCD_BUFFERS;
    vendor.mipi_config.dsi_bus = dsi;
    vendor.mipi_config.dpi_config = &dpi;
    const esp_lcd_panel_dev_config_t panel = {
        .bits_per_pixel = BITS, .rgb_ele_order = cfg->rgb_ele_order,
        .reset_gpio_num = cfg->sub_cfg.dsi.reset_gpio_num,
        .vendor_config = &vendor,
    };
    return CREATE_PANEL(handles->io_handle, &panel, &handles->panel_handle);
}

// Retain the platform's panel-specific reset/on sequence. The generic LCD
// initializer also calls mirror/swap and always sends display-on.
static int start_panel(void *config, int size, void **handle)
{
    const esp_board_entry_desc_t *dsi = esp_board_entry_find_subtype_desc("display_lcd", "dsi");
    ESP_RETURN_ON_FALSE(dsi && dsi->init_func, ESP_ERR_NOT_SUPPORTED, TAG, "DSI unavailable");
    ESP_RETURN_ON_ERROR(dsi->init_func(config, size, handle), TAG, "Start DSI");
    esp_lcd_panel_handle_t panel = ((dev_display_lcd_handles_t *)*handle)->panel_handle;
    esp_err_t ret = ESP_OK;
#if !CONFIG_BSP_LCD_TYPE_480_1920_8_8_INCH_A
    ESP_GOTO_ON_ERROR(esp_lcd_panel_reset(panel), fail, TAG, "Reset");
#endif
    ESP_GOTO_ON_ERROR(esp_lcd_panel_init(panel), fail, TAG, "Initialize");
#if CONFIG_BSP_LCD_TYPE_720_1280_7_INCH_A || CONFIG_BSP_LCD_TYPE_720_1280_5_INCH_A || CONFIG_BSP_LCD_TYPE_480_800_4_INCH_A || CONFIG_BSP_LCD_TYPE_480_800_4_3_INCH_A
    ESP_GOTO_ON_ERROR(esp_lcd_panel_disp_on_off(panel, true), fail, TAG, "Display on");
#endif
    return ESP_OK;
fail:
    dev_display_lcd_deinit(*handle);
    *handle = NULL;
    return ret;
}

esp_err_t p4_display_init(void)
{
    esp_lcd_dsi_bus_config_t *defaults;
    ESP_RETURN_ON_ERROR(esp_board_manager_get_device_config("lcd_brightness", (void **)&backlight), TAG, "Backlight");
    ESP_RETURN_ON_ERROR(p4_i2c_acquire(&bus), TAG, "I2C");
    ESP_RETURN_ON_ERROR(esp_board_periph_get_config("dsi_display", (void **)&defaults), TAG, "DSI config");
    esp_lcd_dsi_bus_config_t dsi = *defaults;
    dsi.lane_bit_rate_mbps = P4_LANE_MBPS;
    ESP_RETURN_ON_ERROR(esp_board_periph_override_config("dsi_display", &dsi, sizeof(dsi)), TAG, "Lane rate");
    ESP_RETURN_ON_ERROR(esp_board_device_set_ops("display_lcd", start_panel, dev_display_lcd_deinit), TAG, "Panel ops");
    ESP_RETURN_ON_ERROR(esp_board_manager_init_device_by_name("display_lcd"), TAG, "Display");
    return esp_board_manager_get_device_handle("display_lcd", (void **)&lcd);
}

esp_lcd_panel_handle_t p4_panel(void) { return lcd->panel_handle; }
esp_lcd_panel_io_handle_t p4_panel_io(void) { return lcd->io_handle; }

esp_err_t lcd_touch_factory_entry_t(esp_lcd_panel_io_handle_t io, const esp_lcd_touch_config_t *cfg,
                                    esp_lcd_touch_handle_t *out)
{
    return esp_lcd_touch_new_i2c_gt911(io, cfg, out);
}

esp_err_t p4_touch(esp_lcd_touch_handle_t *out)
{
    if (!touch) {
        dev_lcd_touch_config_t *defaults;
        ESP_RETURN_ON_ERROR(esp_board_manager_get_device_config("lcd_touch", (void **)&defaults), TAG, "Touch config");
        dev_lcd_touch_config_t cfg = *defaults;
        cfg.touch_config.x_max = P4_LCD_WIDTH;
        cfg.touch_config.y_max = P4_LCD_HEIGHT;
        ESP_RETURN_ON_ERROR(esp_board_device_override_config("lcd_touch", &cfg, sizeof(cfg)), TAG, "Touch size");
        ESP_RETURN_ON_ERROR(esp_board_manager_init_device_by_name("lcd_touch"), TAG, "Touch");
        dev_lcd_touch_handles_t *handles;
        ESP_RETURN_ON_ERROR(esp_board_manager_get_device_handle("lcd_touch", (void **)&handles), TAG, "GT911");
        touch = handles->touch_handle;
    }
    *out = touch;
    return ESP_OK;
}
