/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "FOLDINGTOOLONG.hpp"
namespace TOOLONGFRACTIONSEXPANSION {
namespace T=TOOLONGFRACTIONS;
namespace F=FOLDINGTOOLONG;
inline constexpr unsigned NORTH_KEY=24; // P, equals, N, P = base-4 0120.
enum class VIEW { X, XXX, XXX_COLON_XXX };
struct TOOLONGFRACTIONSEYESNORTH {
    F::RECEIPT source{};
    char text[7*T::LIMIT]{};
    unsigned length{};
    bool valid{}, contains_north{};
};
constexpr bool APPEND(TOOLONGFRACTIONSEYESNORTH& e,char c) noexcept {
    if(e.length+1>=sizeof(e.text))return false;
    e.text[e.length++]=c; e.text[e.length]=0; return true;
}
constexpr bool EXPAND(TOOLONGFRACTIONSEYESNORTH& e,unsigned start,unsigned n,T::U64 shape) noexcept {
    if(!n||start>e.source.source.size||n>e.source.source.size-start||shape>=T::SHAPES(n))return false;
    if(n==1) {
        const unsigned key=e.source.source.keys[start];
        constexpr char glyph[]={'P','=','N','P'};
        for(unsigned i=0;i<4;++i)if(!APPEND(e,glyph[(key>>(6-2*i))&3u]))return false;
        e.contains_north=e.contains_north||key==NORTH_KEY;
        return true;
    }
    const auto s=T::FRACTIONIZER(n,shape);
    return s.valid&&APPEND(e,'(')&&EXPAND(e,start,s.left,s.lhs)&&APPEND(e,'/')&&
        EXPAND(e,start+s.left,n-s.left,s.rhs)&&APPEND(e,')');
}
constexpr TOOLONGFRACTIONSEYESNORTH TOOLONGFRACTIONSEXPANDED(const F::RECEIPT& source) noexcept {
    TOOLONGFRACTIONSEYESNORTH e{};
    const auto r=F::FOLDTOOLONGFRACTIONS(source.source.size,source.rank);
    if(!source.source.valid||!r.source.valid||!F::EQUIVALENT(source,r)||
       source.source.order_rank!=r.source.order_rank||source.source.shape_rank!=r.source.shape_rank)return e;
    for(unsigned i=0;i<T::LIMIT;++i)if(source.source.keys[i]!=r.source.keys[i])return e;
    e.source=source;
    e.valid=EXPAND(e,0,r.source.size,r.source.shape_rank);
    return e;
}
constexpr TOOLONGFRACTIONSEYESNORTH EYESNORTH() noexcept {
    const auto c=T::SOURCE();
    for(unsigned i=0;i<c.size;++i)
        if(c.keys[i]==NORTH_KEY)return TOOLONGFRACTIONSEXPANDED(F::FOLDTOOLONGFRACTIONS(1,i));
    return {};
}
constexpr const char* FORMAT(VIEW v) noexcept {
    switch(v){case VIEW::X:return "X";case VIEW::XXX:return "XXX";case VIEW::XXX_COLON_XXX:return "XXX:XXX";}
    return "";
}
static_assert(EYESNORTH().valid&&EYESNORTH().contains_north&&EYESNORTH().length==4);
static_assert(EYESNORTH().text[0]=='P'&&EYESNORTH().text[1]=='='&&EYESNORTH().text[2]=='N'&&EYESNORTH().text[3]=='P');
}
