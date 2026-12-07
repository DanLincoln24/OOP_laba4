cmake_minimum_required(VERSION 3.20)
project(Bodies3DLab4 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(${CMAKE_CURRENT_SOURCE_DIR})

add_compile_options(-Wall -Wextra -Wpedantic)

include(FetchContent)
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

enable_testing()

add_executable(test_bodies3d
    test_bodies3d.cpp
)

target_link_libraries(test_bodies3d
    GTest::gtest_main
)

include(GoogleTest)
gtest_discover_tests(test_bodies3d)