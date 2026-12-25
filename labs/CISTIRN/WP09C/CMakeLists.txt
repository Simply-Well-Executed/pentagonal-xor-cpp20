# SPDX-License-Identifier: 0BSD
cmake_minimum_required(VERSION 3.30.0)
if(NOT CMAKE_VERSION STREQUAL "3.30.0")
 message(FATAL_ERROR "WP09C|HOLD|CMake_3.30.0_required")
endif()
if(NOT CMAKE_HOST_WIN32)
 message(FATAL_ERROR "WP09C|HOLD|Windows_host_required")
endif()
project(CISTIRN_WP09C_QUAL LANGUAGES CXX)
if(NOT WIN32 OR CMAKE_CROSSCOMPILING OR NOT CMAKE_CXX_COMPILER_ID STREQUAL "MSVC")
 message(FATAL_ERROR "WP09C|HOLD|native_MSVC_required")
endif()
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
enable_testing()
add_executable(cistirn_diffiq_r01_qual DIFFIQ_R01_QUAL.cpp)
target_compile_options(cistirn_diffiq_r01_qual PRIVATE /W4 /WX /permissive- /O2)
add_test(NAME cistirn_diffiq_r01_qual COMMAND $<TARGET_FILE:cistirn_diffiq_r01_qual>)
set_tests_properties(cistirn_diffiq_r01_qual PROPERTIES TIMEOUT 120)
# Standalone qualification, no modification of existing CISTIRN registration.
# Test main uses normal host startup; no CRT-free binary claim.
# Approved host, pinned compiler/PS/CTest, aggregate memory admission,
# import audit and actual evidence remain external qualification gates.
