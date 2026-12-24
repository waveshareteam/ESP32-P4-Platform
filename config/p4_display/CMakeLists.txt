idf_component_register(SRCS "p4_display.c" INCLUDE_DIRS "include"
                       REQUIRES p4_board esp_lcd esp_lcd_touch gen_bmgr_codes
                       WHOLE_ARCHIVE)
