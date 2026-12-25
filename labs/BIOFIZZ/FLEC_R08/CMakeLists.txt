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
project(BIOFIZZ_FLEC_R08_QUAL LANGUAGES CXX)
if(NOT WIN32 OR CMAKE_CROSSCOMPILING OR NOT CMAKE_CXX_COMPILER_ID STREQUAL "MSVC" OR NOT CMAKE_SIZEOF_VOID_P EQUAL 8)
 message(FATAL_ERROR "BIOFIZZ|HOLD|native_x64_MSVC_required")
endif()
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
enable_testing()
foreach(module IN ITEMS REVIEW DISPATCH RESOURCE PHYSICS AUDIT)
 string(TOLOWER "${module}" suffix)
 set(target "biofizz_flec_r08_${suffix}_qual")
 add_executable("${target}" "${module}.cpp")
 target_compile_options("${target}" PRIVATE /W4 /WX /permissive- /O2)
 add_test(NAME "${target}" COMMAND $<TARGET_FILE:${target}>)
 set_tests_properties("${target}" PROPERTIES TIMEOUT 120)
endforeach()
# Native DISPATCH and RESOURCE use Windows SDK/kernel32 only at the platform boundary.
# Test executable startup and link closure are not the qualified CRT-free product.
# Independent native dependency/binary audit, memory and scheduling receipts required.
