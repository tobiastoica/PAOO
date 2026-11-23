cmake_minimum_required(VERSION 3.2)
project(VehicleLib)

set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(myfiles
    src/Vehicle.cpp
    src/Car.cpp
    src/ElectricScooter.cpp
    inc/IDrivable.h
    inc/Vehicle.h
    inc/Car.h
    inc/ElectricScooter.h
)

add_library(${PROJECT_NAME} STATIC ${myfiles})

target_include_directories(${PROJECT_NAME}
    PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/inc>
    $<INSTALL_INTERFACE:inc>
)
