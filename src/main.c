// SPDX-License-Identifier: 0BSD
// MSDOS16 / OS/2 inspired compatibility filename only.
// This is NOT a C implementation. Compile explicitly with MSVC /TP.
// Alternative translation unit; never link alongside main.cpp.
#if !defined(_MSC_VER) || !defined(_M_X64) || defined(__clang__) || defined(__GNUC__) || !defined(_MSVC_LANG) || _MSVC_LANG < 202002L
#error CHESTER main.c requires native x64 MSVC C++20 with /TP
#endif
#include "main.cpp"
