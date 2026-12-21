set(PLUGIN_NAME ES1BenchmarkAsync)
set(MODULE_NAME ${NAMESPACE}${PLUGIN_NAME})
set(PLUGIN_IMPLEMENTATION ${MODULE_NAME}Implementation)

set(PLUGIN_ES1BENCHMARKASYNC_AUTOSTART "true" CACHE STRING "Automatically start ES1BenchmarkAsync")
set(PLUGIN_ES1BENCHMARKASYNC_MODE "Local" CACHE STRING "Plugin execution mode")

# -----------------------------------------------------------------
# USE_SHARED_BUFFER_POOL: serve the Get*/Measure* payloads from a
# reusable buffer pool instead of allocating a new vector per call.
# Enable at configure time: cmake -DUSE_SHARED_BUFFER_POOL=ON
# -----------------------------------------------------------------
option(USE_SHARED_BUFFER_POOL
    "Serve ES1BenchmarkAsync payloads from a shared buffer pool" OFF)

if (USE_SHARED_BUFFER_POOL)
    add_definitions(-DUSE_SHARED_BUFFERS_POOL)
    message(STATUS "ES1BenchmarkAsync: USE_SHARED_BUFFER_POOL=ON (pooled payload buffers)")
endif()

find_package(${NAMESPACE}Plugins REQUIRED)
find_package(${NAMESPACE}Definitions REQUIRED)
find_package(CompileSettingsDebug CONFIG REQUIRED)

if(BUILD_REFERENCE)
    add_definitions(-DBUILD_REFERENCE=${BUILD_REFERENCE})
endif()

add_library(${MODULE_NAME} SHARED
    Module.cpp
    ES1BenchmarkAsync.cpp
)

if (USE_SHARED_BUFFER_POOL)
    set(IMPL_DIR Pooled)
    set(IMPL_EXTRA_SOURCES ${IMPL_DIR}/BufferPool.cpp)
else()
    set(IMPL_DIR Default)
    set(IMPL_EXTRA_SOURCES)
endif()

add_library(${PLUGIN_IMPLEMENTATION} SHARED
    Module.cpp
    ${IMPL_DIR}/ES1BenchmarkAsyncImplementation.cpp
    ${IMPL_EXTRA_SOURCES}
)

target_include_directories(${PLUGIN_IMPLEMENTATION} PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/${IMPL_DIR})

set_target_properties(${MODULE_NAME} PROPERTIES
    CXX_STANDARD 14
    CXX_STANDARD_REQUIRED YES
)
set_target_properties(${PLUGIN_IMPLEMENTATION} PROPERTIES
    CXX_STANDARD 14
    CXX_STANDARD_REQUIRED YES
)
target_link_libraries(${MODULE_NAME}
    PRIVATE
        CompileSettingsDebug::CompileSettingsDebug
        ${NAMESPACE}Plugins::${NAMESPACE}Plugins
        ${NAMESPACE}Definitions::${NAMESPACE}Definitions
)
target_link_libraries(${PLUGIN_IMPLEMENTATION}
    PRIVATE
        CompileSettingsDebug::CompileSettingsDebug
        ${NAMESPACE}Plugins::${NAMESPACE}Plugins
        ${NAMESPACE}Definitions::${NAMESPACE}Definitions
)
install(TARGETS ${MODULE_NAME}
    DESTINATION ${CMAKE_INSTALL_PREFIX}/lib/${STORAGE_DIRECTORY}/plugins
)
install(TARGETS ${PLUGIN_IMPLEMENTATION}
    DESTINATION ${CMAKE_INSTALL_PREFIX}/lib/${STORAGE_DIRECTORY}/plugins
)

write_config(${PLUGIN_NAME})