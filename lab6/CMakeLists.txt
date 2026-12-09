cmake_minimum_required(VERSION 3.20)
project(lab6 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(lab6_lib src/order.cpp src/criterion.cpp src/shop.cpp)
target_include_directories(lab6_lib PUBLIC include)
target_compile_options(lab6_lib PRIVATE -Wall -Wextra -Wpedantic)

add_executable(main src/main.cpp)
target_link_libraries(main PRIVATE lab6_lib)
target_compile_options(main PRIVATE -Wall -Wextra -Wpedantic)

include(CTest)

if(BUILD_TESTING)
    find_package(GTest QUIET)

    if(NOT GTest_FOUND)
        include(FetchContent)
        if(POLICY CMP0135)
            cmake_policy(SET CMP0135 NEW)
        endif()
        FetchContent_Declare(
            googletest
            URL https://codeload.github.com/google/googletest/zip/refs/tags/v1.15.2
            URL_HASH SHA256=f179ec217f9b3b3f3c6e8b02d3e7eda997b49e4ce26d6b235c9053bec9c0bf9f
        )
        FetchContent_MakeAvailable(googletest)

        if(CMAKE_CXX_COMPILER_ID STREQUAL "AppleClang")
            # Google Test widens char8_t to char32_t in its character printer.
            target_compile_options(gtest PRIVATE -Wno-character-conversion)
        endif()
    endif()

    add_executable(tests tests/test.cpp)
    target_link_libraries(tests PRIVATE lab6_lib GTest::gtest_main)
    target_compile_options(tests PRIVATE -Wall -Wextra -Wpedantic)

    include(GoogleTest)
    gtest_discover_tests(tests)
endif()
