cmake_minimum_required(VERSION 3.20)
project(lab_04 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Debug)
endif()

option(ENABLE_SANITIZERS "Enable AddressSanitizer and UndefinedBehaviorSanitizer" OFF)

add_library(transport
    src/Transport.cpp
    src/Car.cpp
    src/Train.cpp
    src/Plane.cpp
    src/TransportCollection.cpp
)
target_include_directories(transport PUBLIC include)

if(MSVC)
    target_compile_options(transport PRIVATE /W4)
else()
    target_compile_options(transport PUBLIC -Wall -Wextra -Wpedantic)
endif()

if(ENABLE_SANITIZERS AND NOT MSVC)
    target_compile_options(transport PUBLIC -fsanitize=address,undefined -fno-omit-frame-pointer)
    target_link_options(transport PUBLIC -fsanitize=address,undefined)
endif()

add_executable(lab_04 src/main.cpp)
target_link_libraries(lab_04 PRIVATE transport)

find_package(GTest QUIET)
if(NOT GTest_FOUND)
    include(FetchContent)
    FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.zip
        DOWNLOAD_EXTRACT_TIMESTAMP TRUE
    )
    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
    set(BUILD_GMOCK OFF CACHE BOOL "" FORCE)
    FetchContent_MakeAvailable(googletest)
    if(TARGET gtest AND NOT MSVC)
        target_compile_options(gtest PRIVATE -w)
    endif()
endif()

enable_testing()
add_executable(lab_04_tests tests/tests.cpp)
target_link_libraries(lab_04_tests PRIVATE transport GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(lab_04_tests)
