cmake_minimum_required(VERSION 3.16)
project(BitOps VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Shared warning set for the library, the app, and the tests.
if(MSVC)
    add_compile_options(/W4)
else()
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()

add_library(bitops_core bit_ops.cpp)
target_include_directories(bitops_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

add_executable(bit_manipulation main.cpp)
target_link_libraries(bit_manipulation PRIVATE bitops_core)

include(CTest)
if(BUILD_TESTING)
    add_executable(bitops_tests tests/test_bit_ops.cpp)
    target_link_libraries(bitops_tests PRIVATE bitops_core)
    add_test(NAME bitops_tests COMMAND bitops_tests)
endif()
