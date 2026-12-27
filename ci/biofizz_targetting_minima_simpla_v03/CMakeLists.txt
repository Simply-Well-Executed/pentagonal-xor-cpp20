# Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824
# 
# Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.
# 
# THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
# SPDX-License-Identifier: 0BSD
cmake_minimum_required(VERSION 3.30.0)
if(NOT CMAKE_VERSION STREQUAL "3.30.0" OR NOT CMAKE_HOST_WIN32)
 message(FATAL_ERROR "TARGETTING dual-width HOLD: native Windows CMake 3.30.0")
endif()
set(TARGETTING_BITS "" CACHE STRING "Explicit experimental target width: 32 or 64")
if(NOT TARGETTING_BITS STREQUAL "32" AND NOT TARGETTING_BITS STREQUAL "64")
 message(FATAL_ERROR "Specify TARGETTING_BITS=32 or 64")
endif()
project(BiofizzTargettingMinimaSimplaV03 LANGUAGES CXX)
if(NOT WIN32 OR NOT CMAKE_CXX_COMPILER_ID STREQUAL "MSVC")
 message(FATAL_ERROR "Native Windows MSVC required")
endif()
math(EXPR target_bytes "${TARGETTING_BITS}/8")
if(NOT CMAKE_SIZEOF_VOID_P EQUAL target_bytes)
 message(FATAL_ERROR "Compiler target width mismatch")
endif()
enable_testing()
add_executable(biofizz_targetting_dual_width ../../tests/BIOFIZZ_TARGETTING_DUAL_WIDTH_V01_test.cpp)
set_target_properties(biofizz_targetting_dual_width PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
target_compile_definitions(biofizz_targetting_dual_width PRIVATE TARGETTING_BITS=${TARGETTING_BITS})
target_compile_options(biofizz_targetting_dual_width PRIVATE /W4 /WX /permissive- /Zc:__cplusplus /GS /utf-8 /constexpr:steps4000000)
# Code generation request only; no historical CPU or runtime qualification implied.
if(TARGETTING_BITS STREQUAL "32")
 target_compile_options(biofizz_targetting_dual_width PRIVATE /arch:IA32)
endif()
# x64: no explicit enhanced ISA selection. MSVC's implicit SSE2 baseline remains.
# Review effective commands and disassembly before admitting scalar-only claims.
add_test(NAME BIOFIZZ_targetting_minima_simpla_v03_${TARGETTING_BITS} COMMAND biofizz_targetting_dual_width)
