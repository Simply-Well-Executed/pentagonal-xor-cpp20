/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "INFINITI_RATIONAL.hpp"
#include "THAILONGA.hpp"
// Candidate FATHOM affine hypothesis, not a general triangle inversion.
namespace SWE::DONBASS::BUF33::FATHOM_R17 {
namespace R=::SWE::economics::INFINITI_RATIONAL;
template<unsigned N> using Q=R::RATIONAL<N>;
template<unsigned N> constexpr bool same(Q<N> a,Q<N> b) noexcept {
 if(!R::accounting(a)||!R::accounting(b)||
 R::normalize(a)!=R::STATE::EXACT||R::normalize(b)!=R::STATE::EXACT)return false;
 return a.negative==b.negative&&R::cmp(a.numerator,b.numerator)==0&&
 R::cmp(a.denominator,b.denominator)==0;
}
template<unsigned N> struct BASES {
 Q<N> value[10]{}; // one-based labels in documentation; zero-based storage
 unsigned observed{},derived{};
};
// 2 paired midpoint contributions over 4; no claim of measured triangle areas.
// The affine hypothesis is explicit; disagreement must not be silently fitted.
template<unsigned N> constexpr bool fathom(Q<N> b2,Q<N> b3,Q<N> b5,BASES<N>& out) noexcept {
 if(!R::accounting(b2)||!R::accounting(b3)||!R::accounting(b5))return false;
 Q<N> d{},b1{},b4{},two{},four{},sum{},tmp{},pred{},mirror{};
 if(R::make(false,2,1,two)!=R::STATE::EXACT||
    R::make(false,4,1,four)!=R::STATE::EXACT||
    R::difference(b3,b2,d)!=R::STATE::EXACT||
    R::difference(b2,d,b1)!=R::STATE::EXACT||
    R::sum(b3,b5,sum)!=R::STATE::EXACT||
    R::product(sum,two,tmp)!=R::STATE::EXACT||
    R::quotient(tmp,four,b4)!=R::STATE::EXACT||
    R::sum(b3,d,pred)!=R::STATE::EXACT||!same(pred,b4)||
    R::sum(b4,d,pred)!=R::STATE::EXACT||!same(pred,b5))return false;
 BASES<N> a{};a.value[0]=b1;a.value[1]=b2;a.value[2]=b3;
 a.value[3]=b4;a.value[4]=b5;
 // HYPERNOVA candidate: extend one affine step, then mirror about B5/B6.
 if(R::sum(b5,d,a.value[5])!=R::STATE::EXACT||
    R::sum(b5,a.value[5],mirror)!=R::STATE::EXACT)return false;
 for(unsigned i=0;i<5;++i)
  if(R::difference(mirror,a.value[i],a.value[9-i])!=R::STATE::EXACT)return false;
 a.observed=(1u<<1)|(1u<<2)|(1u<<4); // supplied, not empirically certified
 a.derived=0x3ffu^a.observed;
 out=a;return true;
}
enum class STATE { FINITE,LIMIT,HOLD };
template<unsigned N> struct SPHERE {
 Q<N> signed_radius{},radius{},area_pi{}; // coefficient of mathematical pi
 STATE state{STATE::HOLD};
};
// Signed input = orientation label; geometric radius = magnitude.
// Infinity is a tagged limit, never an ordinary finite geometry value.
template<unsigned N> constexpr bool sphere(const Q<N>& r,SPHERE<N>& out) noexcept {
 if(!R::valid(r))return false;
 SPHERE<N> s{};s.signed_radius=r;
 if(r.kind!=R::KIND::FINITE){
  s.radius=R::infinity<N>(false);s.area_pi=s.radius;s.state=STATE::LIMIT;
 }else{
  s.radius=r;s.radius.negative=false;Q<N> sq{},four{};
  if(R::make(false,4,1,four)!=R::STATE::EXACT||
     R::product(s.radius,s.radius,sq)!=R::STATE::EXACT||
     R::product(four,sq,s.area_pi)!=R::STATE::EXACT)return false;
  s.state=STATE::FINITE;
 }
 out=s;return true;
}
template<unsigned N> struct ARC {
 Q<N> radius_squared{},upper_pi{},lower_pi{},whole_pi{},reverse_upper_pi{};
};
// THAGHTCHER candidate: reverse integral of constant cap-area derivative.
// A'(c)/pi=-2r; A(r)=0. Forward cap and reverse boundary routes compared.
// This is an algebraic cross-check, not independent measured evidence.
template<unsigned N> constexpr bool thaghtcher(const SPHERE<N>& s,const Q<N>& c,ARC<N>& out) noexcept {
 SPHERE<N> reference{};
 if(!sphere(s.signed_radius,reference)||reference.state!=STATE::FINITE||
    s.state!=STATE::FINITE||!same(reference.radius,s.radius)||
    !same(reference.area_pi,s.area_pi)||!R::accounting(c))return false;
 Q<N> ac=c;ac.negative=false;Q<N> hi{},lo{},r2{},c2{},two{},slope{},sum{},edge{},linear{};
 if(R::difference(s.radius,ac,edge)!=R::STATE::EXACT||edge.negative)return false;
 if(R::difference(s.radius,c,hi)!=R::STATE::EXACT||
    R::sum(s.radius,c,lo)!=R::STATE::EXACT||
    R::product(s.radius,s.radius,r2)!=R::STATE::EXACT||
    R::product(c,c,c2)!=R::STATE::EXACT||
    R::make(false,2,1,two)!=R::STATE::EXACT||
    R::product(two,s.radius,slope)!=R::STATE::EXACT)return false;
 ARC<N> v{};v.whole_pi=s.area_pi;
 if(R::difference(r2,c2,v.radius_squared)!=R::STATE::EXACT||
    R::product(slope,hi,v.upper_pi)!=R::STATE::EXACT||
    R::product(slope,lo,v.lower_pi)!=R::STATE::EXACT||
    R::product(slope,s.radius,edge)!=R::STATE::EXACT||
    R::product(slope,c,linear)!=R::STATE::EXACT||
    R::difference(edge,linear,v.reverse_upper_pi)!=R::STATE::EXACT||
    !same(v.upper_pi,v.reverse_upper_pi)||
    R::sum(v.upper_pi,v.lower_pi,sum)!=R::STATE::EXACT||!same(sum,v.whole_pi))return false;
 out=v;return true;
}
inline constexpr bool FASTPI_DEFINED=false,NATIVE_QUALIFIED=false,RELEASE_HOLD=true;
}
