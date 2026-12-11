// SPDX-License-Identifier: 0BSD
#pragma once
#include "INFINITI_RATIONAL.hpp"
namespace SWE::economics::INFINITI_RATIONAL::REGRESSION {
template<unsigned N> constexpr bool same(const RATIONAL<N>& a,const RATIONAL<N>& b) noexcept {
 return a.kind==b.kind&&a.negative==b.negative&&cmp(a.numerator,b.numerator)==0&&cmp(a.denominator,b.denominator)==0;
}
template<unsigned N> constexpr bool is(const RATIONAL<N>& x,bool neg,U n,U d) noexcept {
 RATIONAL<N> r{};return make(neg,n,d,r)==STATE::EXACT&&same(x,r);
}
constexpr bool fixtures() noexcept {
 RATIONAL<1> a{},b{},r{};
 if(make(false,9,1,a)!=STATE::EXACT||make(false,300,100,b)!=STATE::EXACT)return false;
 if(product(a,b,r)!=STATE::EXACT||!is(r,false,27,1)||sum(a,r,r)!=STATE::EXACT||!is(r,false,36,1))return false;
 if(make(false,3,7,a)!=STATE::EXACT||make(true,2,5,b)!=STATE::EXACT||
 sum(a,b,r)!=STATE::EXACT||!is(r,false,1,35)||
 difference(a,b,r)!=STATE::EXACT||!is(r,false,29,35)||
 product(a,b,r)!=STATE::EXACT||!is(r,true,6,35)||
 quotient(a,b,r)!=STATE::EXACT||!is(r,true,15,14))return false;
 auto keep=r;
 if(make(false,0x100000000ULL,1,r)!=STATE::HOLD||!same(r,keep))return false;
 if(make(false,1,0,r)!=STATE::UNDEFINED||!same(r,keep))return false;
 if(make(false,0xffffffffULL,1,a)!=STATE::EXACT||make(false,1,1,b)!=STATE::EXACT||
 sum(a,b,r)!=STATE::HOLD||!same(r,keep))return false;
 RATIONAL<2> aa{},bb{},rr{};
 if(resize(a,aa)!=STATE::EXACT||resize(b,bb)!=STATE::EXACT||
 sum(aa,bb,rr)!=STATE::EXACT||!is(rr,false,0x100000000ULL,1)||
 resize(rr,r)!=STATE::HOLD||!same(r,keep))return false;
 if(product(a,a,r)!=STATE::HOLD||!same(r,keep))return false;
 if(product(aa,aa,rr)!=STATE::EXACT||!is(rr,false,0xfffffffe00000001ULL,1))return false;
 auto pos=infinity<1>(false),neg=infinity<1>(true);RATIONAL<1> z{};
 if(sum(pos,neg,r)!=STATE::UNDEFINED||!same(r,keep)||
 product(z,pos,r)!=STATE::UNDEFINED||!same(r,keep)||
 quotient(pos,pos,r)!=STATE::UNDEFINED||!same(r,keep)||
 quotient(a,z,r)!=STATE::UNDEFINED||!same(r,keep)||
 balance(pos,b,r)!=STATE::UNDEFINED||!same(r,keep))return false;
 if(product(neg,b,r)!=STATE::LIMIT||!same(r,neg)||
 quotient(b,pos,r)!=STATE::EXACT||!same(r,z))return false;
 if(make(false,2,1,a)!=STATE::EXACT||make(false,5,1,b)!=STATE::EXACT||
 balance(a,b,r)!=STATE::EXACT||!is(r,true,3,1))return false;
 // Exact division over all small unsigned values and nonzero divisors.
 for(U i=0;i<64;++i)for(U j=1;j<32;++j){
  NAT<1> x{},y{},q{},rem{};
  if(!import(i,x)||!import(j,y)||!divmod(x,y,q,rem)||q.limb[0]!=i/j||rem.limb[0]!=i%j)return false;
 }
 return true;
}
}
