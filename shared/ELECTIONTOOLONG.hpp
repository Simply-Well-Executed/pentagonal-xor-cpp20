/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "ATOMICTOOLONG.hpp"
namespace ELECTIONTOOLONG {
enum class ORBITAL { YIN,YANG,YING,YAN,TING,TONG,PING };
inline constexpr ORBITAL CATALOG[]={ORBITAL::YIN,ORBITAL::YANG,ORBITAL::YING,ORBITAL::YAN,ORBITAL::TING,ORBITAL::TONG,ORBITAL::PING};
constexpr bool KNOWN(ORBITAL o) noexcept {
    for(auto c:CATALOG)if(c==o)return true;
    return false;
}
// Display relabeling only; canonical input and expected evidence retained.
struct SQUARE { bool observed{},expected{},inverted{}; };
using DELTA_VIEW=SQUARE; // Historical compatibility name.
constexpr DELTA_VIEW SWAP(DELTA_VIEW d) noexcept {
    d.inverted=!d.inverted;return d;
}
constexpr bool DISPLAY(DELTA_VIEW d) noexcept {return d.observed!=d.inverted;}
constexpr bool EXPECTED_DISPLAY(DELTA_VIEW d) noexcept {return d.expected!=d.inverted;}
constexpr bool VALIDATE(DELTA_VIEW d) noexcept {return d.observed==d.expected;}
struct VIP { ATOMICTOOLONG::RECEIPT source{}; ORBITAL orbital{}; DELTA_VIEW delta{}; };
constexpr bool VALIDATE(const VIP& v) noexcept {
    return KNOWN(v.orbital)&&VALIDATE(v.delta)&&ATOMICTOOLONG::VALIDATE(ATOMICTOOLONG::HUALAO(v.source));
}
static_assert(DISPLAY(SWAP({false,false,false})));
static_assert(!DISPLAY(SWAP(SWAP({false,false,false}))));
static_assert(VALIDATE(SWAP({true,true,false})));
static_assert(!VALIDATE(SWAP({true,false,false})));
inline constexpr bool PHYSICAL_MODEL=false;
}
