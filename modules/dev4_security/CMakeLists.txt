cmake_minimum_required(VERSION 3.10)
project(MSH_Dev4_Security CXX)

set(CMAKE_CXX_STANDARD 98)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Shared common headers from repository root
set(MSH_COMMON_INCLUDE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../../include")

add_library(dev4_security STATIC
    Alarm.cpp
    InterruptibleTimer.cpp
    NotificationStrategies.cpp
    FailureMonitor.cpp
    SecurityHandlers.cpp
    DetectionHandlers.cpp
    SecurityManager.cpp
)

target_include_directories(dev4_security PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${MSH_COMMON_INCLUDE_DIR}
)

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(dev4_security PRIVATE -Wall -Wextra -pedantic)
endif()

# Standalone test executable when built individually
if(CMAKE_SOURCE_DIR STREQUAL CMAKE_CURRENT_SOURCE_DIR)
    add_executable(dev4_security_test test_main.cpp)
    target_link_libraries(dev4_security_test PRIVATE dev4_security)
endif()
