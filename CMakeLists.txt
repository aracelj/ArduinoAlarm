cmake_minimum_required(VERSION 3.16)

project(ArduinoAlarm LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(host_tests
    tests/host_tests.cpp
    src/AlarmController.cpp
    src/Reading.cpp
)

target_include_directories(host_tests PRIVATE src)