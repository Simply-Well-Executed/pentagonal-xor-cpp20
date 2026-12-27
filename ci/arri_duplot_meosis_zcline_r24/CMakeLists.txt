# Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824
# 
# Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.
# 
# THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
# */
# SPDX-License-Identifier: 0BSD
cmake_minimum_required(VERSION 3.30.0)
if(NOT CMAKE_VERSION STREQUAL "3.30.0" OR NOT CMAKE_HOST_WIN32)
 message(FATAL_ERROR "BIOFIZZ R24 HOLD: native Windows CMake 3.30.0")
endif()
project(BIOFIZZArriDuplotMeosisZclineR24 LANGUAGES CXX)
if(NOT WIN32 OR NOT CMAKE_CXX_COMPILER_ID STREQUAL "MSVC" OR NOT CMAKE_SIZEOF_VOID_P EQUAL 8)
 message(FATAL_ERROR "BIOFIZZ R24 HOLD: native AMD64 MSVC")
endif()
enable_testing()
add_executable(arri_duplot_meosis_zcline_r24 ../../tests/ARRI_DUPLOT_MEOSIS_ZCLINE_R24_test.cpp)
set_target_properties(arri_duplot_meosis_zcline_r24 PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
target_compile_options(arri_duplot_meosis_zcline_r24 PRIVATE /W4 /WX /permissive- /Zc:__cplusplus /GS /utf-8 /constexpr:steps4000000)
add_test(NAME ARRI_duplot_meosis_zcline_r24 COMMAND arri_duplot_meosis_zcline_r24)
