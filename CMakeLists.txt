cmake_minimum_required(VERSION 3.16)
project(mc-lib VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# MSVC 下源码含中文注释，显式 UTF-8 消除 C4819
if(MSVC)
    add_compile_options(/utf-8)
endif()

option(MC_BUILD_TESTS "Build unit tests" ON)
option(MC_BUILD_EXAMPLES "Build examples" ON)

add_library(mc
    src/controller.cpp
    src/driver.cpp
)
target_include_directories(mc PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
)

if(MC_BUILD_EXAMPLES)
    add_executable(example_ptp examples/basic_ptp.cpp)
    target_link_libraries(example_ptp PRIVATE mc)
endif()

if(MC_BUILD_TESTS)
    include(FetchContent)
    FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
    )
    # MSVC 静态库运行时与 /MD 保持一致，避免链接冲突
    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
    FetchContent_MakeAvailable(googletest)

    enable_testing()
    add_executable(mc_tests
        tests/test_controller.cpp
        tests/test_spsc_queue.cpp
    )
    target_link_libraries(mc_tests PRIVATE mc GTest::gtest_main)
    include(GoogleTest)
    gtest_discover_tests(mc_tests)
endif()
