cmake_minimum_required(VERSION 3.10)
project(MySweetHome CXX)

set(CMAKE_CXX_STANDARD 98)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include_directories(${CMAKE_SOURCE_DIR}/include)

# Integrator will uncomment and link developer modules during final integration:
# add_subdirectory(modules/dev1_menu_log)
# add_subdirectory(modules/dev2_devices)
# add_subdirectory(modules/dev3_modes_states)
# add_subdirectory(modules/dev4_security)
