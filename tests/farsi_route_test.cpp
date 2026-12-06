/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../shared/SYMBOLS.hpp"
namespace {
using namespace swe::farsi;
constexpr bool SAME(const ROUTE& a,const ROUTE& b) noexcept {
    if(a.length!=b.length) return false;
    for(unsigned i=0;i<16u;++i) if(a.layer[i]!=b.layer[i]) return false;
    return true;
}
constexpr bool ROUNDTRIP(WORD id) noexcept {
    const auto d=UNRANK(id);
    if(!d.valid||!VALID(d.route)) return false;
    const auto s=RANK(d.route);
    const auto f=swe::symbols::PACK(d.route);
    const auto q=swe::symbols::DECODE(f);
    const auto u=swe::symbols::UNPACK(f);
    return s.valid&&s.identity==id&&q.valid&&q.identity==id&&u.valid&&SAME(u.route,d.route);
}
constexpr bool BOUNDARIES() noexcept {
    if(UNRANK(CARDINALITY).valid||UNRANK(~WORD{0}).valid) return false;
    if(RANK({}).valid||RANK({{1,1},2}).valid||RANK({{17},1}).valid||
       RANK({{0},1}).valid||RANK({{1,2},1}).valid||RANK({{1},17}).valid) return false;
    for(unsigned k=1;k<=16u;++k){
        const WORD lo=OFFSET(k),hi=OFFSET(k+1u)-1u;
        if(!ROUNDTRIP(lo)||!ROUNDTRIP(hi)) return false;
        const auto a=UNRANK(lo); const auto b=UNRANK(hi);
        if(a.route.length!=k||b.route.length!=k) return false;
        for(unsigned i=0;i<k;++i)
            if(a.route.layer[i]!=i+1u||b.route.layer[i]!=16u-i) return false;
    }
    constexpr ROUTE baseline{{1,4,3,9,11,13},6};
    if(RANK(baseline).identity!=621953ULL) return false;
    if(swe::symbols::ENCODE({CARDINALITY,true}).valid||
       swe::symbols::ENCODE({0,false}).valid||
       swe::symbols::DECODE({}).valid) return false;
    auto f=swe::symbols::ENCODE({0,true});
    f.bytes[5]=0x40u;
    if(swe::symbols::DECODE(f).valid) return false;
    f.bytes[5]=0x80u;
    if(swe::symbols::DECODE(f).valid) return false;
    f={};f.valid=true;
    for(unsigned i=0;i<6u;++i) f.bytes[i]=static_cast<BYTE>((CARDINALITY>>(8u*i))&255u);
    return !swe::symbols::DECODE(f).valid;
}
static_assert(BOUNDARIES());
static_assert(swe::burnedratebits::WIDTH(1)==0);
static_assert(swe::burnedratebits::WIDTH(2)==1);
static_assert(swe::burnedratebits::WIDTH(3)==2);
static_assert(swe::burnedratebits::WIDTH(~WORD{0})==64);
}
int main(){
    if(!BOUNDARIES()) return 1;
    // Exhaustive length-six rank domain; every rank decoded, re-ranked,
    // packed and unpacked. Other lengths use deterministic strata.
    for(WORD id=OFFSET(6);id<OFFSET(7);++id) if(!ROUNDTRIP(id)) return 2;
    for(unsigned k=1;k<=16u;++k){
        const WORD count=COUNT(16u,k);
        for(WORD i=0;i<1024u;++i){
            const WORD id=OFFSET(k)+(i*(count-1u))/1023u;
            if(!ROUNDTRIP(id)) return 3;
        }
    }
    return 0;
}
