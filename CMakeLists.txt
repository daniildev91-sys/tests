cmake_minimum_required(VERSION 3.14)
project(gtest_containers_demo CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)
FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

add_library(containers STATIC
    src/binary_tree.cpp
)
target_include_directories(containers PUBLIC include)

enable_testing()

add_executable(test_queue       tests/test_queue.cpp)
add_executable(test_heap        tests/test_heap.cpp)
add_executable(test_binary_tree tests/test_binary_tree.cpp)

target_link_libraries(test_queue       PRIVATE GTest::gtest_main containers)
target_link_libraries(test_heap        PRIVATE GTest::gtest_main containers)
target_link_libraries(test_binary_tree PRIVATE GTest::gtest_main containers)

include(GoogleTest)
gtest_discover_tests(test_queue)
gtest_discover_tests(test_heap)
gtest_discover_tests(test_binary_tree)