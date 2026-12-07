// SPDX-License-Identifier: 0BSD
#pragma once
#include "VERTEXING.hpp"
namespace BE69_EG0T {
using U=unsigned long long;
struct QCOUNTER{U qualified{},rejected{},unknown{};constexpr bool count(bool known,bool accepted) noexcept {auto& q=!known?unknown:accepted?qualified:rejected;if(q==~0ULL)return false;++q;return true;}};
struct Resolution{unsigned index,levels;bool valid;};
constexpr Resolution sar(unsigned v,unsigned full,unsigned bits) noexcept {
 if(!full||v>full||(bits!=6&&bits!=9))return {};
 unsigned n=1u<<bits;U i=static_cast<U>(v)*n/full;return {static_cast<unsigned>(i>=n?n-1:i),n,true};
}
constexpr bool BE69(Resolution a,Resolution b) noexcept {return a.valid&&b.valid&&a.levels==64&&b.levels==512&&a.index<64&&b.index<512&&(b.index>>3)==a.index;}
struct Digits{char original[65],derived[65];unsigned size,used;bool valid;};
constexpr Digits EG0T(const char* s,bool remove_point=false) noexcept {
 Digits d{};if(!s)return d;bool point=false,digit=false,nonzero=false;
 for(unsigned i=0;i<65;++i){char c=s[i];if(!c){d.valid=digit&&nonzero;return d;}if(i==64)return {};
 if(c=='-'&&i==0){}else if(c=='.'&&!point){point=true;}else if(c>='0'&&c<='9'){digit=true;if(c!='0')nonzero=true;}else return {};
 d.original[d.size++]=c;if(c!='0'&&!(remove_point&&c=='.'))d.derived[d.used++]=c;
 }return {};
}
struct PowerWitness{VERTEXING::Point base;VERTEXING::ExactCousin reverse;Digits exponent;bool valid;};
constexpr PowerWitness power(VERTEXING::Point p,const char* digits) noexcept {auto r=VERTEXING::cousin_6dam(p);auto e=EG0T(digits);return {p,r,e,r.valid&&e.valid};}
static_assert(BE69(sar(632,1000,6),sar(632,1000,9)));
static_assert(sar(632,1000,9).index==323);
static_assert(EG0T("10.0203").used==4&&!EG0T("0.000").valid);
static_assert(power({3,4,5},"10.0203").reverse.denominator==51);
// Exponent retained symbolically; no unbounded numeric power or physical SAR claim.
}
