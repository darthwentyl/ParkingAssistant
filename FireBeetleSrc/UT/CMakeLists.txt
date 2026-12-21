cmake_minimum_required(VERSION 3.28.3)
project(parking_assistant_tests LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(INCLUDE_DIR "${CMAKE_CURRENT_LIST_DIR}/../ParkingAssistantFireBeetle2/main")
set(SOURCE_DIR "${CMAKE_CURRENT_LIST_DIR}/../ParkingAssistantFireBeetle2/main/src")
set(TEST_DIR "${CMAKE_CURRENT_LIST_DIR}")

file(GLOB SOURCES
    ${SOURCE_DIR}/*.cpp
    ${SOURCE_DIR}/components/*.cpp
    ${SOURCE_DIR}/externals/*.cpp
    ${SOURCE_DIR}/helpers/*.cpp
    ${SOURCE_DIR}/messages/*.cpp
    ${SOURCE_DIR}/tasks/*.cpp
    ${SOURCE_DIR}/tasks/screen/*.cpp
    ${SOURCE_DIR}/tasks/camera/*.cpp
)
file(GLOB SOURCES_UT
    "${TEST_DIR}/tasks/*.cpp"
    "${TEST_DIR}/tasks/screen/*.cpp"
    "${TEST_DIR}/tasks/camera/*.cpp"
    "${TEST_DIR}/helpers/*.cpp"
    "${TEST_DIR}/stub/*.cpp"
    "${TEST_DIR}/stub/lwip/*.cpp"
    "${TEST_DIR}/stub/freertos/*.cpp"
    "${TEST_DIR}/mocks/*.cpp"
    "${TEST_DIR}/components/*.cpp"
)

message(STATUS "SOURCE_DIR: ${SOURCE_DIR}")
message(STATUS "SOURCES: ${SOURCES}")

message(STATUS "TEST_DIR: ${TEST_DIR}")
message(STATUS "SOURCES_UT: ${SOURCES_UT}")

add_executable(parking_assistant_tests ${SOURCES} ${SOURCES_UT})

if(CMAKE_BUILD_TYPE STREQUAL coverage)
    target_compile_options(parking_assistant_tests PRIVATE -Wall -Wextra -Wpedantic --coverage)
    target_link_options(parking_assistant_tests PRIVATE --coverage)
else()
    target_compile_options(parking_assistant_tests PRIVATE -Wall -Wextra -Wpedantic -g)
endif()

include_directories(
    PRIVATE
        ${INCLUDE_DIR}
        ${TEST_DIR}
        ${TEST_DIR}/stub
        ${TEST_DIR}/stub/freertos
        ${TEST_DIR}/mocks
)

find_package(GTest REQUIRED)

target_link_libraries(parking_assistant_tests
    PRIVATE
        gtest
        gmock
        gtest_main
)