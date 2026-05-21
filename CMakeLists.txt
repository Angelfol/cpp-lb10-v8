cmake_minimum_required(VERSION 3.19)
project(cpp-lb10-v8 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(tuple_lib INTERFACE)
target_include_directories(tuple_lib INTERFACE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)
target_compile_features(tuple_lib INTERFACE cxx_std_17)

add_executable(demo
    demo/main.cpp
)
target_link_libraries(demo PRIVATE tuple_lib)

include(FetchContent)
FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
)

set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

enable_testing()

add_executable(tests
    tests/tuple_tests.cpp
)
target_link_libraries(tests PRIVATE tuple_lib GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(tests)
