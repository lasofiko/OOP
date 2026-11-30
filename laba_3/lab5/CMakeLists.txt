cmake_minimum_required(VERSION 3.20)

project(lab5 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_compile_options(-Wall -Wextra -Wpedantic)

option(ENABLE_ASAN "Enable AddressSanitizer" OFF)

if(ENABLE_ASAN)
    add_compile_options(
        -fsanitize=address
        -fno-omit-frame-pointer
    )

    add_link_options(-fsanitize=address)
endif()

add_library(lab5_lib
    src/route.cpp
    src/criterion.cpp
    src/selection.cpp
    src/tree.cpp
)

target_include_directories(lab5_lib PUBLIC include)

add_executable(main src/main.cpp)

target_link_libraries(main PRIVATE lab5_lib)

include(FetchContent)

if(POLICY CMP0135)
    cmake_policy(SET CMP0135 NEW)
endif()

FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.zip
)

set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)

FetchContent_MakeAvailable(googletest)

enable_testing()

add_executable(tests tests/test.cpp)

target_link_libraries(tests PRIVATE
    lab5_lib
    GTest::gtest_main
)

include(GoogleTest)

gtest_discover_tests(tests)