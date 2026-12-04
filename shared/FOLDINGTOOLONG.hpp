/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "TOOLONGFRACTIONS.hpp"
namespace FOLDINGTOOLONG {
namespace T=TOOLONGFRACTIONS;
using NUMBER=T::NUMBER;
struct MASKS { unsigned numerator{}, denominator{}, nonzero{}; bool valid{}; };
// A denominator subtree must be defined and nonzero BEFORE cancellation.
// Its nonzero condition requires every leaf in that subtree to be nonzero.
constexpr MASKS FOLD(const T::TOWER& t,unsigned start,unsigned n,T::U64 shape) noexcept {
    if(!t.valid||t.size>T::LIMIT||!n||start>t.size||n>t.size-start||shape>=T::SHAPES(n))return {};
    if(n==1) {
        const auto c=T::SOURCE();
        for(unsigned i=0;i<c.size;++i)
            if(c.keys[i]==t.keys[start])return {1u<<i,0,0,true};
        return {};
    }
    const auto s=T::FRACTIONIZER(n,shape);
    if(!s.valid)return {};
    const auto l=FOLD(t,start,s.left,s.lhs);
    const auto r=FOLD(t,start+s.left,n-s.left,s.rhs);
    if(!l.valid||!r.valid||((l.numerator|l.denominator)&(r.numerator|r.denominator)))return {};
    return {l.numerator|r.denominator,l.denominator|r.numerator,
            l.nonzero|r.nonzero|r.numerator|r.denominator,true};
}
struct RECEIPT { T::TOWER source; T::U64 rank; MASKS folded; };
constexpr RECEIPT FOLDTOOLONGFRACTIONS(unsigned n,T::U64 rank) noexcept {
    const auto t=T::OBSERVE(n,rank);
    return {t,rank,FOLD(t,0,n,t.shape_rank)};
}
constexpr bool EQUIVALENT(const RECEIPT& a,const RECEIPT& b) noexcept {
    return a.folded.valid&&b.folded.valid&&
        a.folded.numerator==b.folded.numerator&&
        a.folded.denominator==b.folded.denominator&&
        a.folded.nonzero==b.folded.nonzero;
}
inline T::RESULT REALIZATION(unsigned n,T::U64 rank,const T::BINDINGS& b) {
    const auto w=FOLDTOOLONGFRACTIONS(n,rank);
    if(!w.folded.valid)return {};
    const auto used=w.folded.numerator|w.folded.denominator;
    for(unsigned i=0;i<T::LIMIT;++i)if((used&(1u<<i))&&!b.known[i])return {};
    for(unsigned i=0;i<T::LIMIT;++i)
        if((w.folded.nonzero&(1u<<i))&&b.values[i].numerator().is_zero())
            return {{},T::STATUS::ZERO_DIVISOR};
    NUMBER top{swe::toolong{1}},bottom{swe::toolong{1}};
    for(unsigned i=0;i<T::LIMIT;++i) {
        if(w.folded.numerator&(1u<<i))top=top*b.values[i];
        if(w.folded.denominator&(1u<<i))bottom=bottom*b.values[i];
    }
    if(bottom.numerator().is_zero())return {{},T::STATUS::ZERO_DIVISOR};
    return {top/bottom,T::STATUS::EXACT};
}
constexpr auto right=FOLDTOOLONGFRACTIONS(3,0);
constexpr auto left=FOLDTOOLONGFRACTIONS(3,1);
static_assert(right.folded.numerator==5&&right.folded.denominator==2&&right.folded.nonzero==6);
static_assert(left.folded.numerator==1&&left.folded.denominator==6&&left.folded.nonzero==6);
static_assert(!EQUIVALENT(right,left));
static_assert(!FOLDTOOLONGFRACTIONS(13,0).folded.valid);
}
