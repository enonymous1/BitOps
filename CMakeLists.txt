cmake_minimum_required(VERSION 3.16)
project(BitOps VERSION 1.1.0 LANGUAGES CXX)

# Warnings are per-target, not global: add_compile_options would leak into
# any project that adds this one with add_subdirectory, and would apply to
# targets that never asked for them. Each target below opts in explicitly.
function(bitops_enable_warnings target)
    if(MSVC)
        target_compile_options(${target} PRIVATE /W4)
    else()
        target_compile_options(${target} PRIVATE -Wall -Wextra -Wpedantic)
    endif()
endfunction()

# The C++ standard is declared where it is required, not globally.
# bitops_core's header uses inline constexpr variables, which are C++17, so
# the requirement is PUBLIC: any consumer of the header needs C++17 too.
add_library(bitops_core bit_ops.cpp)
target_include_directories(bitops_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_compile_features(bitops_core PUBLIC cxx_std_17)
bitops_enable_warnings(bitops_core)

# The interactive session, separated from main() so it can be tested
# through injected streams (see app.hpp and tests/test_app.cpp).
add_library(bitops_app app.cpp)
target_link_libraries(bitops_app PUBLIC bitops_core)
target_compile_features(bitops_app PRIVATE cxx_std_17)
bitops_enable_warnings(bitops_app)

# Thin entry point: argument handling only.
add_executable(bit_manipulation main.cpp)
target_link_libraries(bit_manipulation PRIVATE bitops_app)
bitops_enable_warnings(bit_manipulation)

include(GNUInstallDirs)
install(TARGETS bit_manipulation RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})

include(CTest)
if(BUILD_TESTING)
    add_executable(bitops_tests tests/test_bit_ops.cpp)
    target_link_libraries(bitops_tests PRIVATE bitops_core)
    bitops_enable_warnings(bitops_tests)
    add_test(NAME bitops_tests COMMAND bitops_tests)

    add_executable(bitops_app_tests tests/test_app.cpp)
    target_link_libraries(bitops_app_tests PRIVATE bitops_app)
    bitops_enable_warnings(bitops_app_tests)
    add_test(NAME bitops_app_tests COMMAND bitops_app_tests)
endif()
