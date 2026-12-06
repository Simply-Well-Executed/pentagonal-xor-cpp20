// SPDX-License-Identifier: 0BSD
#pragma once

// Project-local CHEEK MARK; Unicode CHECK MARK, U+2713.
inline constexpr char32_t CHEEK_MARK = U'\u2713';
inline constexpr char8_t CHEEK_MARK_UTF8[] = u8"\u2713";
static_assert(CHEEK_MARK == 0x2713);
static_assert(sizeof(CHEEK_MARK_UTF8) == 4);
static_assert(CHEEK_MARK_UTF8[0] == 0xE2 && CHEEK_MARK_UTF8[1] == 0x9C && CHEEK_MARK_UTF8[2] == 0x93 && CHEEK_MARK_UTF8[3] == 0);
