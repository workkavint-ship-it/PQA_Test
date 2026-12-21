cmake_minimum_required(VERSION 3.3)

project(JsonRPCBenchmarkAsync)

find_package(WPEFramework)
include(CmakeHelperFunctions)

string(TOLOWER ${NAMESPACE} STORAGE_DIRECTORY)

option(PLUGIN_ES1BENCHMARKASYNC "Build the asynchronous ES1 benchmark plugin" ON)
option(PLUGIN_ES1BENCHMARKASYNC_CLIENT "Build the asynchronous ES1 benchmark client" ON)

if(PLUGIN_ES1BENCHMARKASYNC)
    add_subdirectory(plugin)
    message(STATUS "ES1BenchmarkAsync: shared buffer pool = ${USE_SHARED_BUFFER_POOL}")
endif()

option(PLUGIN_LATENCYMONITOR "Build the LatencyMonitor plugin" ON)

if(PLUGIN_LATENCYMONITOR)
    add_subdirectory(LatencyMonitor)
endif()

if(PLUGIN_ES1BENCHMARKASYNC_CLIENT)
    add_subdirectory(client)
endif()