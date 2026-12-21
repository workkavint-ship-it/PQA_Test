set(PLUGIN_NAME LatencyMonitor)
set(MODULE_NAME ${NAMESPACE}${PLUGIN_NAME})

set(PLUGIN_LATENCYMONITOR_AUTOSTART "true" CACHE STRING "Automatically start LatencyMonitor")
set(PLUGIN_LATENCYMONITOR_THRESHOLD 5000 CACHE STRING "Latency in microseconds above which a sample counts as slow")

find_package(${NAMESPACE}Plugins REQUIRED)
find_package(CompileSettingsDebug CONFIG REQUIRED)

add_library(${MODULE_NAME} SHARED
    Module.cpp
    LatencyMonitor.cpp
)

set_target_properties(${MODULE_NAME} PROPERTIES
    CXX_STANDARD 14
    CXX_STANDARD_REQUIRED YES
)

target_link_libraries(${MODULE_NAME}
    PRIVATE
        CompileSettingsDebug::CompileSettingsDebug
        ${NAMESPACE}Plugins::${NAMESPACE}Plugins
)

install(TARGETS ${MODULE_NAME}
    DESTINATION ${CMAKE_INSTALL_PREFIX}/lib/${STORAGE_DIRECTORY}/plugins
)

write_config(${PLUGIN_NAME})
