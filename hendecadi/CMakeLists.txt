# SPDX-License-Identifier: 0BSD
cmake_minimum_required(VERSION 3.30.0)
if(NOT CMAKE_VERSION VERSION_EQUAL "3.30.0")
  message(FATAL_ERROR "HENDECADI HOLD: pinned CMake 3.30.0 required")
endif()
project(HenDecaDiNative LANGUAGES CXX)
if(NOT WIN32 OR NOT CMAKE_CXX_COMPILER_ID STREQUAL "MSVC")
  message(FATAL_ERROR "HENDECADI HOLD: native Windows MSVC required")
endif()
enable_testing()
add_executable(hendecadi_native_test ../tests/HENDECADI_NATIVE_test.cpp)
set_target_properties(hendecadi_native_test PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
target_compile_options(hendecadi_native_test PRIVATE /O2 /W4 /permissive- /constexpr:steps10000000)
add_test(NAME HENDECADI_NATIVE COMMAND hendecadi_native_test)

add_executable(dekatongue_tsv_test ../tests/DEKATONGUE_TSV_test.cpp)
set_target_properties(dekatongue_tsv_test PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
target_compile_options(dekatongue_tsv_test PRIVATE /O2 /W4 /permissive- /constexpr:steps10000000)
add_test(NAME DEKATONGUE_TSV COMMAND dekatongue_tsv_test)

add_executable(dekatongue_custody_test ../tests/DEKATONGUE_CUSTODY_test.cpp)
set_target_properties(dekatongue_custody_test PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
target_compile_options(dekatongue_custody_test PRIVATE /O2 /W4 /permissive- /constexpr:steps10000000)
add_test(NAME DEKATONGUE_CUSTODY COMMAND dekatongue_custody_test)

# Explicit opt-in: operator supplies a fresh external evidence directory.
# No automatic cleanup; interrupted and complete artifacts remain retained.
set(DEKATONGUE_FILESYSTEM_EVIDENCE "" CACHE PATH "Fresh external native filesystem fixture directory")
add_executable(dekatongue_windows_test ../tests/DEKATONGUE_WINDOWS_test.cpp)
set_target_properties(dekatongue_windows_test PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
target_compile_options(dekatongue_windows_test PRIVATE /O2 /W4 /permissive- /constexpr:steps10000000)
if(NOT DEKATONGUE_FILESYSTEM_EVIDENCE STREQUAL "")
  add_test(NAME DEKATONGUE_WINDOWS COMMAND dekatongue_windows_test "${DEKATONGUE_FILESYSTEM_EVIDENCE}")
endif()
