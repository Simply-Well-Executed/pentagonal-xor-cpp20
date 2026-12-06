/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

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
struct ROUTE { BYTE layer[16]{}; unsigned length{}; };
struct SYMBOL { WORD identity{}; bool valid{}; };
struct DECODED { ROUTE route{}; bool valid{}; };
constexpr WORD COUNT(unsigned n,unsigned k) noexcept {
    if(n>16u||k>n) return 0;
    WORD v=1;
    for(unsigned i=0;i<k;++i) v*=n-i;
    return v;
}
constexpr WORD OFFSET(unsigned k) noexcept {
    if(k<1u||k>17u) return 0;
    WORD v=0;
    for(unsigned j=1;j<k;++j) v+=COUNT(16u,j);
    return v;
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
    unsigned k=1;
    while(k<16u&&identity>=OFFSET(k+1u)) ++k;
    WORD rank=identity-OFFSET(k);
    unsigned digits[16]{};
    for(unsigned i=k;i>0u;--i){
        const unsigned radix=17u-i;
        digits[i-1u]=static_cast<unsigned>(rank%radix);
        rank/=radix;
    }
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
