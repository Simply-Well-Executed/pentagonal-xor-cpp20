/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once

// Ordered, nonempty routes of distinct labels 1..16.
// Length-first lexicographic identity; no dimensional physics implied.
namespace swe::farsi {
using WORD = unsigned long long;
using BYTE = unsigned char;
static_assert(sizeof(WORD)==8 && static_cast<BYTE>(~0u)==255u);
static_assert(~0u>=65535u);
struct ROUTE { BYTE layer[16]{}; unsigned length{}; };
struct SYMBOL { WORD identity{}; bool valid{}; };
struct DECODED { ROUTE route{}; bool valid{}; };
constexpr WORD COUNT(unsigned n,unsigned k) noexcept {
    if(n>16u||k>n) return 0;
    WORD v=1;
    for(unsigned i=0;i<k;++i) v*=n-i;
    return v;
}
struct OFFSETS { WORD value[18]{}; };
consteval OFFSETS BUILD_OFFSETS() noexcept {
    OFFSETS out{};
    WORD count=1;
    for(unsigned k=1;k<=16u;++k){
        count*=17u-k;
        out.value[k+1u]=out.value[k]+count;
    }
    return out;
}
inline constexpr OFFSETS ROUTE_OFFSETS=BUILD_OFFSETS();
constexpr WORD OFFSET(unsigned k) noexcept {
    return k>=1u&&k<=17u?ROUTE_OFFSETS.value[k]:0;
}
inline constexpr WORD CARDINALITY=OFFSET(17u);
constexpr bool VALID(const ROUTE& r) noexcept {
    if(!r.length||r.length>16u) return false;
    unsigned mask=0;
    for(unsigned i=0;i<r.length;++i){
        const unsigned x=r.layer[i];
        if(!x||x>16u) return false;
        const unsigned bit=1u<<(x-1u);
        if(mask&bit) return false;
        mask|=bit;
    }
    for(unsigned i=r.length;i<16u;++i) if(r.layer[i]) return false;
    return true;
}
constexpr SYMBOL RANK(const ROUTE& r) noexcept {
    if(!VALID(r)) return {};
    WORD rank=0;
    unsigned used=0;
    for(unsigned i=0;i<r.length;++i){
        const unsigned x=r.layer[i];
        unsigned digit=0;
        for(unsigned j=1;j<x;++j) if(!(used&(1u<<(j-1u)))) ++digit;
        rank=rank*(16u-i)+digit;
        used|=1u<<(x-1u);
    }
    return {OFFSET(r.length)+rank,true};
}
constexpr DECODED UNRANK(WORD identity) noexcept {
    if(identity>=CARDINALITY) return {};
    unsigned k=1,hi=16;
    while(k<hi){
        const unsigned mid=k+(hi-k)/2u;
        if(identity>=OFFSET(mid+1u)) k=mid+1u;
        else hi=mid;
    }
    WORD rank=identity-OFFSET(k);
    unsigned digits[16]{};
    for(unsigned i=k;i>0u;--i){
        const unsigned radix=17u-i;
        digits[i-1u]=static_cast<unsigned>(rank%radix);
        rank/=radix;
    }
    if(rank) return {};
    ROUTE r{};r.length=k;
    unsigned used=0;
    for(unsigned i=0;i<k;++i){
        unsigned digit=digits[i];
        bool found=false;
        for(unsigned x=1;x<=16u;++x){
            const unsigned bit=1u<<(x-1u);
            if(used&bit) continue;
            if(digit==0u){r.layer[i]=static_cast<BYTE>(x);used|=bit;found=true;break;}
            --digit;
        }
        if(!found) return {};
    }
    return {r,true};
}
static_assert(CARDINALITY==56874039553216ULL);
}
