cmake_minimum_required(VERSION 3.10)

# ---------------------------------------------------------------------------
# Developer 3 - Modes (Strategy) & States (State + Memento)
# Standalone:   cmake -S modules/dev3_modes_states -B build_dev3
# Integration:  add_subdirectory(modules/dev3_modes_states)
#               target_link_libraries(msh PRIVATE dev3_modes_states)
# ---------------------------------------------------------------------------
project(dev3_modes_states CXX)

set(CMAKE_CXX_STANDARD 98)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)          # -std=c++98 (not gnu++98)

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    add_compile_options(-Wall -Wextra -pedantic)
endif()

# Shared contract headers (include/common/*.h) live at the repo root.
set(MSH_COMMON_INCLUDE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../../include"
    CACHE PATH "Directory that contains common/Types.h, common/IDevice.h, common/ILogger.h")

add_library(dev3_modes_states STATIC
    src/ModeStrategies.cpp
    src/ModeManager.cpp
    src/StateHistory.cpp
    src/StateManager.cpp
)

target_include_directories(dev3_modes_states PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}/include"
    "${MSH_COMMON_INCLUDE_DIR}"
)

# Tests are built by default only when this module is the top-level project.
if(CMAKE_SOURCE_DIR STREQUAL CMAKE_CURRENT_SOURCE_DIR)
    set(DEV3_TESTS_DEFAULT ON)
else()
    set(DEV3_TESTS_DEFAULT OFF)
endif()
option(DEV3_BUILD_TESTS "Build Developer 3 standalone test" ${DEV3_TESTS_DEFAULT})

if(DEV3_BUILD_TESTS)
    enable_testing()
    add_executable(dev3_test test/test_main.cpp)
    target_link_libraries(dev3_test PRIVATE dev3_modes_states)
    add_test(NAME dev3_test COMMAND dev3_test)
endif()
