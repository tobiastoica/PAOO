cmake_minimum_required(VERSION 3.2)
project(SyncLib)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(Threads REQUIRED)

set(myfiles
    src/ChargingStation.cpp
    inc/SemaphoreGuard.h
    inc/ChargeJob.h
    inc/ChargingStation.h
)

add_library(${PROJECT_NAME} STATIC ${myfiles})

target_include_directories(${PROJECT_NAME}
    PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/inc>
    $<INSTALL_INTERFACE:inc>
)

target_link_libraries(${PROJECT_NAME} PUBLIC Threads::Threads)
