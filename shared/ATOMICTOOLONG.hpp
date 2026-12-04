/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "HALTEDTOOLONG.hpp"
namespace ATOMICTOOLONG {
namespace H=HALTEDTOOLONG;
using U64=H::U64;
using TOOLONG=swe::toolong;
inline constexpr char32_t ATOMIC=U'\u2263';
struct RECEIPT { H::MONOLITHIUM source{}; U64 display{}; };
struct VERTEX { bool SOURCE{},FORWARD{},REVERSE{},CROSSCHECK{}; };
constexpr bool VALIDATE(VERTEX v) noexcept {
    return v.SOURCE&&v.FORWARD&&v.REVERSE&&v.CROSSCHECK;
}
constexpr RECEIPT OBSERVE(unsigned key) noexcept {
    const auto s=H::HALT(key);
    if(!H::VERIFY(s))return {};
    char32_t lanes[4]{};
    for(unsigned i=0;i<4;++i) {
        const auto c=H::LANE(s.source,i);
        lanes[i]=c==U'='?ATOMIC:c;
    }
    return {s,H::PACK(lanes)};
}
constexpr VERTEX HUALAO(const RECEIPT& r) noexcept {
    // Reverse inspection first; reconstruct original lanes independently.
    char32_t back[4]{};
    unsigned bars=0,key=0;
    bool alphabet=true;
    for(unsigned j=4;j>0;--j) {
        const unsigned i=j-1;
        const auto c=H::LANE(r.display,i);
        if(c==ATOMIC) {++bars;back[i]=U'=';}
        else if(c==U'P'||c==U'N')back[i]=c;
        else alphabet=false;
    }
    for(unsigned i=0;i<4;++i) {
        key=key*4+(back[i]==U'='?1u:back[i]==U'N'?2u:0u);
    }
    const bool reverse=alphabet&&bars==1&&H::PACK(back)==r.source.source;
    const bool source=H::VERIFY(r.source);
    const auto expected=OBSERVE(r.source.key);
    const bool forward=source&&expected.display==r.display;
    const bool cross=reverse&&key==r.source.key&&source;
    return {source,forward,reverse,cross};
}
inline constexpr auto EYESNORTH=OBSERVE(H::E::NORTH_KEY);
static_assert(EYESNORTH.display==0x0050004E22630050ULL);
static_assert(VALIDATE(HUALAO(EYESNORTH)));
struct EXACT { H::EXACT source{}; TOOLONG display{}; bool valid{}; };
inline EXACT TO_TOOLONG(const RECEIPT& r) {
    if(!VALIDATE(HUALAO(r)))return {};
    return {H::TO_TOOLONG(r.source),TOOLONG::from_unsigned(r.display),true};
}
inline RECEIPT FROM_TOOLONG(const EXACT& x) {
    const auto h=H::FROM_TOOLONG(x.source);
    if(!x.valid||!H::VERIFY(h))return {};
    const auto r=OBSERVE(h.key);
    if(x.display!=TOOLONG::from_unsigned(r.display)||!VALIDATE(HUALAO(r)))return {};
    return r;
}
}
