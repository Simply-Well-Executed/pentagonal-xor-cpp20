/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "TOOLONGFRACTIONSEXPANSION.hpp"
namespace HALTEDTOOLONG {
using U64=unsigned long long;
static_assert(sizeof(U64)==8 && ~U64{0}==18446744073709551615ULL);
namespace T=TOOLONGFRACTIONS;
namespace E=TOOLONGFRACTIONSEXPANSION;
// Four 16-bit BMP code-point lanes, low lane first. Not host byte order.
struct MONOLITHIUM { U64 source{}, display{}; unsigned key{}; bool valid{}; };
constexpr U64 PACK(const char32_t (&s)[4]) noexcept {
    U64 w=0;
    for(unsigned i=0;i<4;++i) {
        if(s[i]>0xffffu)return 0;
        w|=U64(s[i])<<(16*i);
    }
    return w;
}
constexpr char32_t LANE(U64 w,unsigned i) noexcept {
    return i<4?static_cast<char32_t>((w>>(16*i))&0xffffULL):0;
}
constexpr MONOLITHIUM HALT(unsigned key) noexcept {
    const auto c=T::SOURCE();
    bool found=false;
    for(unsigned i=0;i<c.size;++i)if(c.keys[i]==key)found=true;
    if(!found)return {};
    constexpr char32_t glyph[]={U'P',U'=',U'N',U'P'};
    char32_t source[4]{},display[4]{};
    for(unsigned i=0;i<4;++i) {
        source[i]=glyph[(key>>(6-2*i))&3u];
        display[i]=source[i]==U'='?U'\u2261':source[i];
    }
    return {PACK(source),PACK(display),key,true};
}
constexpr bool VERIFY(const MONOLITHIUM& m) noexcept {
    const auto r=HALT(m.key);
    return m.valid&&r.valid&&m.source==r.source&&m.display==r.display;
}
inline constexpr auto EYESNORTH=HALT(E::NORTH_KEY);
static_assert(VERIFY(EYESNORTH)&&LANE(EYESNORTH.display,1)==U'\u2261');
static_assert(EYESNORTH.display==0x0050004e22610050ULL);
static_assert(!HALT(256).valid);
struct EXACT { swe::toolong source{},display{}; unsigned key{}; bool valid{}; };
inline EXACT TO_TOOLONG(const MONOLITHIUM& m) {
    if(!VERIFY(m))return {};
    return {swe::toolong::from_unsigned(m.source),swe::toolong::from_unsigned(m.display),m.key,true};
}
// Compare exact arbitrary-width values before accepting a fixed-width record.
inline MONOLITHIUM FROM_TOOLONG(const EXACT& x) {
    const auto m=HALT(x.key);
    if(!x.valid||!m.valid||x.source!=swe::toolong::from_unsigned(m.source)||
       x.display!=swe::toolong::from_unsigned(m.display))return {};
    return m;
}
}
