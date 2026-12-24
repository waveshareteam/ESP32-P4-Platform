# The following lines of boilerplate have to be in your project's
# CMakeLists in this exact order for cmake to work correctly
cmake_minimum_required(VERSION 3.16)

add_compile_options(-Wno-maybe-uninitialized)
include($ENV{IDF_PATH}/tools/cmake/project.cmake)
set(P4_FEATURES lvgl display camera)
include(${CMAKE_CURRENT_LIST_DIR}/../../../config/esp32p4_local_defaults.cmake)
project(video_lcd_display)
