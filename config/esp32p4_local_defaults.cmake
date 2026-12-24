# Include after project.cmake and before project(). The template first runs
# idf.py bmgr. Keep its selection, but scope the generated drivers to this app.
set(selection "${CMAKE_SOURCE_DIR}/components/gen_bmgr_codes")
set(metadata "${selection}/gen_board_metadata.yaml")
if(NOT EXISTS "${metadata}")
    message(FATAL_ERROR "Select a board first with idf.py bmgr -b <board> (see the project README)")
endif()

# bmgr appends its full board defaults to both the environment and -D options.
# In particular, the NANO partition offset would overlap our factory partition.
if(NOT SDKCONFIG_DEFAULTS)
    set(SDKCONFIG_DEFAULTS "$ENV{SDKCONFIG_DEFAULTS}")
endif()
list(FILTER SDKCONFIG_DEFAULTS EXCLUDE REGEX "(^|/)board_manager[.]defaults$")
if(NOT SDKCONFIG_DEFAULTS OR SDKCONFIG_DEFAULTS STREQUAL "sdkconfig.defaults" OR
   SDKCONFIG_DEFAULTS STREQUAL "${CMAKE_SOURCE_DIR}/sdkconfig.defaults")
    set(SDKCONFIG_DEFAULTS "sdkconfig.defaults;${CMAKE_CURRENT_LIST_DIR}/esp32p4_rev3_x.defaults")
    if(P4_FACTORY)
        set(SDKCONFIG_DEFAULTS "sdkconfig.defaults;sdkconfig.rev3_x.defaults")
    endif()
endif()

set(profile "${CMAKE_BINARY_DIR}/p4")
set(generator "${CMAKE_CURRENT_LIST_DIR}/select_board.py")
set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${metadata}" "${generator}")
execute_process(
    COMMAND "${PYTHON}" "${generator}" "${CMAKE_SOURCE_DIR}" "${profile}" ${P4_FEATURES}
    RESULT_VARIABLE board_result
)
if(NOT board_result EQUAL 0)
    message(FATAL_ERROR "Cannot generate the ESP32-P4 application board")
endif()

# Use the application-specific output of the official generator. Leave the
# original selection intact so switching build directories is independent.
idf_build_set_property(EXTRA_COMPONENT_EXCLUDE_DIRS "${selection}" APPEND)
set(generated "${profile}/components/gen_bmgr_codes")
list(APPEND EXTRA_COMPONENT_DIRS "${generated}")
list(APPEND SDKCONFIG_DEFAULTS "${generated}/board_manager.defaults")
if(P4_FACTORY)
    include("${profile}/factory.cmake")
endif()
if("audio" IN_LIST P4_FEATURES)
    list(APPEND SDKCONFIG_DEFAULTS "${CMAKE_CURRENT_LIST_DIR}/p4_board/es8311.defaults")
endif()
if("display" IN_LIST P4_FEATURES OR "audio" IN_LIST P4_FEATURES)
    list(APPEND EXTRA_COMPONENT_DIRS "${CMAKE_CURRENT_LIST_DIR}/p4_board")
endif()
if("display" IN_LIST P4_FEATURES)
    list(APPEND EXTRA_COMPONENT_DIRS "${CMAKE_CURRENT_LIST_DIR}/p4_display")
endif()
if("lvgl" IN_LIST P4_FEATURES)
    list(APPEND EXTRA_COMPONENT_DIRS "${CMAKE_CURRENT_LIST_DIR}/p4_lvgl")
endif()
