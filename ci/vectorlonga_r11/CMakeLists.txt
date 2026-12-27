# Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824
# 
# Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.
# 
# THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
# */
# SPDX-License-Identifier: 0BSD
cmake_minimum_required(VERSION 3.30.0)
if(NOT CMAKE_VERSION STREQUAL "3.30.0" OR NOT CMAKE_HOST_WIN32)
 message(FATAL_ERROR "BIOFIZZ R11 HOLD: native Windows CMake 3.30.0")
endif()
project(BIOFIZZVectorLongaR11 LANGUAGES CXX)
if(NOT WIN32 OR NOT CMAKE_CXX_COMPILER_ID STREQUAL "MSVC" OR NOT CMAKE_SIZEOF_VOID_P EQUAL 8)
 message(FATAL_ERROR "BIOFIZZ R11 HOLD: native AMD64 MSVC")
endif()
enable_testing()
add_executable(vectorlonga_r11 ../../tests/VECTORLONGA_R11_test.cpp)
set_target_properties(vectorlonga_r11 PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
target_compile_options(vectorlonga_r11 PRIVATE /W4 /WX /permissive- /Zc:__cplusplus /GS /utf-8 /constexpr:steps4000000)
add_test(NAME VECTORLONGA_r11 COMMAND vectorlonga_r11)
# Compatibility testing only; this does not admit legacy STD allocation
# into the native fixed-storage kernel or establish aggregate admission.
option(VECTORLONGA_LEGACY_COMPAT "Build inherited TOOLONG compatibility fixture" OFF)
if(VECTORLONGA_LEGACY_COMPAT)
 add_executable(vectorlonga_legacy_r11 ../../tests/VECTORLONGA_LEGACY_R11_test.cpp)
 set_target_properties(vectorlonga_legacy_r11 PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
 target_compile_options(vectorlonga_legacy_r11 PRIVATE /W4 /WX /permissive- /Zc:__cplusplus /GS /utf-8 /EHsc /constexpr:steps4000000)
 add_test(NAME VECTORLONGA_legacy_r11 COMMAND vectorlonga_legacy_r11)
endif()
