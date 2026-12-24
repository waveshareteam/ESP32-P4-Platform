# The following lines of boilerplate have to be in your project's CMakeLists
# in this exact order for cmake to work correctly
cmake_minimum_required(VERSION 3.16)

include($ENV{IDF_PATH}/tools/cmake/project.cmake)

set(COMPONENTS main gen_bmgr_codes)

set(P4_FEATURES sd)
include(${CMAKE_CURRENT_LIST_DIR}/../../../config/esp32p4_local_defaults.cmake)
project(sd_card)
