// SPDX-License-Identifier: Apache-2.0
#pragma once
#include "p4_display.h"
#include "esp_lv_adapter.h"

#ifdef __cplusplus
extern "C" {
#endif
lv_display_t *p4_lvgl_start(const esp_lv_adapter_config_t *config);
#ifdef __cplusplus
}
#endif
