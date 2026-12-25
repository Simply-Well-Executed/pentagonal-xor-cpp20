# Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824
# 
# Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.
# 
# THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
# SPDX-License-Identifier: 0BSD
cmake_minimum_required(VERSION 3.30.0)
if(NOT CMAKE_VERSION STREQUAL "3.30.0" OR NOT CMAKE_HOST_WIN32)
 message(FATAL_ERROR "BIOFIZZ|HOLD|native_Windows_CMake_3.30.0_required")
endif()
project(BIOFIZZ_FLEC_R06_INTEGRATION_QUAL LANGUAGES CXX)
if(NOT WIN32 OR CMAKE_CROSSCOMPILING OR NOT CMAKE_CXX_COMPILER_ID STREQUAL "MSVC")
 message(FATAL_ERROR "BIOFIZZ|HOLD|native_MSVC_required")
endif()
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
enable_testing()
add_executable(biofizz_flec_r06_integration_qual QUAL.cpp)
target_compile_options(biofizz_flec_r06_integration_qual PRIVATE /W4 /WX /permissive- /O2)
add_test(NAME biofizz_flec_r06_integration_qual COMMAND $<TARGET_FILE:biofizz_flec_r06_integration_qual>)
set_tests_properties(biofizz_flec_r06_integration_qual PROPERTIES TIMEOUT 120)
# Normal test main startup; binary imports, aggregate memory, toolchain
# provenance and actual execution are separate gates.
