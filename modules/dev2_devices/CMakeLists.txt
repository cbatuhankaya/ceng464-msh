cmake_minimum_required(VERSION 3.10)
project(dev2_devices LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 98)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
    add_compile_options(-std=c++98 -Wall -Wextra -pedantic)
endif()

# Standalone veya ana proje icinde derlenebilme destegi
get_filename_component(MSH_ROOT_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../.." ABSOLUTE)

set(DEV2_SOURCES
    Device.cpp
    Light.cpp
    ChinaLight.cpp
    ChinaLightAdapter.cpp
    Camera.cpp
    TV.cpp
    SamsungTV.cpp
    LGTV.cpp
    SoundSystem.cpp
    SmokeDetector.cpp
    GasDetector.cpp
    DetectorFactory.cpp
    DeviceFactory.cpp
    DeviceManager.cpp
)

add_library(dev2_devices STATIC ${DEV2_SOURCES})
target_include_directories(dev2_devices PUBLIC
    "${MSH_ROOT_DIR}/include"
    "${CMAKE_CURRENT_SOURCE_DIR}"
)

# Standalone test binary (yalnizca bagimsiz derlendiginde veya secenek aciksa)
option(DEV2_BUILD_TESTS "Build Developer 2 standalone unit/scenario tests" ON)
if(DEV2_BUILD_TESTS)
    add_executable(test_dev2_devices test_main.cpp)
    target_link_libraries(test_dev2_devices PRIVATE dev2_devices)
    enable_testing()
    add_test(NAME dev2_devices_tests COMMAND test_dev2_devices)
endif()
