/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "YEAGERFWA.hpp"
#include "toolong_ratio.hpp"
namespace TOOLONGFRACTIONS {
using U64=unsigned long long;
using NUMBER=swe::toolong_ratio;
inline constexpr unsigned LIMIT=12;
struct CATALOG { unsigned keys[LIMIT]{}; unsigned size{}; };
constexpr CATALOG BUILD_SOURCE() noexcept {
    CATALOG c{};
    const auto s=YEAGERFWA::OPM::SCAN(false);
    for(unsigned k=0;k<256;++k)
        if(s.visible[k/64]&(1ULL<<(k%64))) {
            if(c.size<LIMIT)c.keys[c.size++]=k;
        }
    return c;
}
inline constexpr CATALOG SOURCE_CATALOG=BUILD_SOURCE();
constexpr CATALOG SOURCE() noexcept {return SOURCE_CATALOG;}
constexpr U64 ORDERS(unsigned n) noexcept {
    if(!n||n>LIMIT)return 0;
    U64 count=1;
    for(unsigned i=0;i<n;++i)count*=LIMIT-i;
    return count;
}
constexpr U64 SHAPES(unsigned n) noexcept {
    if(!n||n>LIMIT)return 0;
    U64 c[LIMIT+1]{};c[1]=1;
    for(unsigned i=2;i<=n;++i)
        for(unsigned j=1;j<i;++j)c[i]+=c[j]*c[i-j];
    return c[n];
}
constexpr U64 COUNT(unsigned n) noexcept {return ORDERS(n)*SHAPES(n);}
struct TOWER {
    unsigned size{}, keys[LIMIT]{};
    U64 order_rank{}, shape_rank{};
    bool valid{};
};
// Lazy random access: no materialization of the factorial-sized ledger.
constexpr TOWER OBSERVE(unsigned n,U64 rank) noexcept {
    TOWER t{};
    const U64 shapes=SHAPES(n);
    if(!shapes||rank>=COUNT(n))return t;
    t.size=n;t.order_rank=rank/shapes;t.shape_rank=rank%shapes;
    auto pool=SOURCE();
    U64 r=t.order_rank;
    for(unsigned i=0;i<n;++i) {
        U64 block=1;
        for(unsigned j=i+1;j<n;++j)block*=LIMIT-j;
        const unsigned pick=static_cast<unsigned>(r/block);
        r%=block;
        if(pick>=pool.size)return TOWER{};
        t.keys[i]=pool.keys[pick];
        for(unsigned j=pick+1;j<pool.size;++j)pool.keys[j-1]=pool.keys[j];
        --pool.size;
    }
    t.valid=true;return t;
}
struct SPLIT { unsigned left{}; U64 lhs{},rhs{}; bool valid{}; };
constexpr SPLIT FRACTIONIZER(unsigned n,U64 rank) noexcept {
    if(n<2||rank>=SHAPES(n))return {};
    for(unsigned k=1;k<n;++k) {
        const U64 right=SHAPES(n-k), block=SHAPES(k)*right;
        if(rank<block)return {k,rank/right,rank%right,true};
        rank-=block;
    }
    return {};
}
enum class STATUS { HOLD, EXACT, ZERO_DIVISOR };
struct RESULT { NUMBER value{}; STATUS status=STATUS::HOLD; };
// Values are explicitly supplied by the caller, not inferred from glyphs.
struct BINDINGS { NUMBER values[LIMIT]; bool known[LIMIT]{}; };
inline RESULT EVAL(const TOWER& t,const BINDINGS& b,unsigned start,unsigned n,U64 shape) {
    if(!n||start>t.size||n>t.size-start||shape>=SHAPES(n))return {};
    if(n==1) {
        const auto c=SOURCE();
        for(unsigned i=0;i<c.size;++i)
            if(c.keys[i]==t.keys[start]&&b.known[i])return {b.values[i],STATUS::EXACT};
        return {};
    }
    const auto s=FRACTIONIZER(n,shape);
    if(!s.valid)return {};
    const auto l=EVAL(t,b,start,s.left,s.lhs);
    const auto r=EVAL(t,b,start+s.left,n-s.left,s.rhs);
    if(l.status!=STATUS::EXACT)return l;
    if(r.status!=STATUS::EXACT)return r;
    if(r.value.numerator().is_zero())return {{},STATUS::ZERO_DIVISOR};
    return {l.value/r.value,STATUS::EXACT};
}
inline RESULT REALIZATION(unsigned n,U64 rank,const BINDINGS& b) {
    const auto t=OBSERVE(n,rank);
    if(!t.valid)return {};
    return EVAL(t,b,0,n,t.shape_rank);
}
static_assert(SOURCE().size==12);
static_assert(ORDERS(12)==479001600ULL);
static_assert(SHAPES(12)==58786ULL);
static_assert(COUNT(4)==59400ULL);
static_assert(OBSERVE(12,COUNT(12)-1).valid);
static_assert(!OBSERVE(12,COUNT(12)).valid);
}
