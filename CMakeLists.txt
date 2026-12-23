cmake_minimum_required(VERSION 3.10)
project(MySweetHome CXX)

set(CMAKE_CXX_STANDARD 98)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include_directories(${CMAKE_SOURCE_DIR}/include)

# Disable sub-module test executables during top-level integration build
set(DEV2_BUILD_TESTS OFF CACHE BOOL "Build Dev2 standalone tests" FORCE)
set(DEV3_BUILD_TESTS OFF CACHE BOOL "Build Dev3 standalone tests" FORCE)

add_subdirectory(modules/dev1_menu_log)
add_subdirectory(modules/dev2_devices)
add_subdirectory(modules/dev3_modes_states)
add_subdirectory(modules/dev4_security)

add_executable(msh_app src/main.cpp)

target_link_libraries(msh_app PRIVATE
    dev1_menu_log
    dev2_devices
    dev3_modes_states
    dev4_security
)

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(msh_app PRIVATE -Wall -Wextra -pedantic)
endif()
