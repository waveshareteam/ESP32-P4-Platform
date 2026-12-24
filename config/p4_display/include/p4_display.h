// SPDX-License-Identifier: Apache-2.0
// Panel-specific data adapted from Waveshare esp32_p4_platform 2.0.1.
#pragma once
#include "p4_board.h"
#include "esp_lcd_mipi_dsi.h"
#include "esp_lcd_touch.h"

#if CONFIG_BSP_LCD_TYPE_800_1280_10_1_INCH_A
#define P4_LCD_WIDTH              (800)
#define P4_LCD_HEIGHT              (1280)
#define P4_LANE_MBPS (1500)
#elif CONFIG_BSP_LCD_TYPE_800_1280_8_INCH_A
#define P4_LCD_WIDTH              (800)
#define P4_LCD_HEIGHT              (1280)
#define P4_LANE_MBPS (1500)
#elif CONFIG_BSP_LCD_TYPE_720_1280_7_INCH_A
#define P4_LCD_WIDTH              (720)
#define P4_LCD_HEIGHT              (1280)
#define P4_LANE_MBPS (1000)
#elif CONFIG_BSP_LCD_TYPE_720_1280_5_INCH_A
#define P4_LCD_WIDTH              (720)
#define P4_LCD_HEIGHT              (1280)
#define P4_LANE_MBPS (700)
#elif CONFIG_BSP_LCD_TYPE_720_1280_10_1_INCH_B
#define P4_LCD_WIDTH              (720)
#define P4_LCD_HEIGHT              (1280)
#define P4_LANE_MBPS (1200)
#elif CONFIG_BSP_LCD_TYPE_720_1280_9_INCH_B
#define P4_LCD_WIDTH              (720)
#define P4_LCD_HEIGHT              (1280)
#define P4_LANE_MBPS (1200)
#elif CONFIG_BSP_LCD_TYPE_1024_600_7_INCH_C
#define P4_LCD_WIDTH              (1024)
#define P4_LCD_HEIGHT              (600)
#define P4_LANE_MBPS (1000)
#elif CONFIG_BSP_LCD_TYPE_480_800_4_INCH_A
#define P4_LCD_WIDTH              (480)
#define P4_LCD_HEIGHT              (800)
#define P4_LANE_MBPS (500)
#elif CONFIG_BSP_LCD_TYPE_480_800_4_3_INCH_A
#define P4_LCD_WIDTH              (480)
#define P4_LCD_HEIGHT              (800)
#define P4_LANE_MBPS (500)
#elif CONFIG_BSP_LCD_TYPE_720_720_4_INCH
#define P4_LCD_WIDTH              (720)
#define P4_LCD_HEIGHT              (720)
#define P4_LANE_MBPS (1200)
#elif CONFIG_BSP_LCD_TYPE_800_800_3_4_INCH
#define P4_LCD_WIDTH              (800)
#define P4_LCD_HEIGHT              (800)
#define P4_LANE_MBPS (1200)
#elif CONFIG_BSP_LCD_TYPE_480_1920_8_8_INCH_A
#define P4_LCD_WIDTH              (480)
#define P4_LCD_HEIGHT              (1920)
#define P4_LANE_MBPS (1300)
#endif

#ifdef __cplusplus
extern "C" {
#endif
esp_err_t p4_display_init(void);
esp_lcd_panel_handle_t p4_panel(void);
esp_lcd_panel_io_handle_t p4_panel_io(void);
esp_err_t p4_touch(esp_lcd_touch_handle_t *touch);
esp_err_t p4_brightness(int percent);
int p4_brightness_read(void);
#ifdef __cplusplus
}
#endif
