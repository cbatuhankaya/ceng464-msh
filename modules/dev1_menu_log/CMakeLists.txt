cmake_minimum_required(VERSION 3.5...3.16)
project(dev1_menu_log CXX)

set(CMAKE_CXX_STANDARD 98)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Shared contract headers (include/common/*.h) live at the repository root.
set(MSH_COMMON_INCLUDE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../../include"
    CACHE PATH "Directory containing common/Types.h, common/IDevice.h, common/ILogger.h")

add_library(dev1_menu_log STATIC
    src/FileLogger.cpp
    src/MSHFacade.cpp
    src/Command.cpp
    src/MenuController.cpp
)

target_include_directories(dev1_menu_log PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}/include"
    "${MSH_COMMON_INCLUDE_DIR}"
)

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(dev1_menu_log PRIVATE -Wall -Wextra -pedantic)
endif()

# Standalone demo and tests are built only when this module is the top-level project.
if(CMAKE_SOURCE_DIR STREQUAL CMAKE_CURRENT_SOURCE_DIR)
    add_executable(dev1_app src/main.cpp)
    target_link_libraries(dev1_app PRIVATE dev1_menu_log)
    if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
        target_compile_options(dev1_app PRIVATE -Wall -Wextra -pedantic)
    endif()

    add_executable(dev1_test test_main.cpp)
    target_link_libraries(dev1_test PRIVATE dev1_menu_log)
    if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
        target_compile_options(dev1_test PRIVATE -Wall -Wextra -pedantic)
    endif()

    enable_testing()
    add_test(NAME dev1_standalone_test COMMAND dev1_test)
endif()
