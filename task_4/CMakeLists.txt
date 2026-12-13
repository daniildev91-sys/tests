cmake_minimum_required(VERSION 3.14)
project(gtest_containers_demo CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(FetchContent)
FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
)
FetchContent_MakeAvailable(googletest)

enable_testing()

foreach(t queue heap binary_tree)
    add_executable(test_${t} tests/test_${t}.cpp)
    target_include_directories(test_${t} PRIVATE include)
    target_link_libraries(test_${t} PRIVATE GTest::gtest_main)
    add_test(NAME ${t}_tests COMMAND test_${t})
endforeach()