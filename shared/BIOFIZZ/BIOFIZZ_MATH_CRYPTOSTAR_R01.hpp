/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "BIOFIZZ_MATH_SOUND_R01.hpp"
namespace SWE::BIOFIZZ::MATH_CRYPTOSTAR_R01 {
namespace D=MATH_SOUND_R01;
using U=D::U;
inline constexpr U LIMBS=64ULL,MAX=D::MAX;
template<U L> struct Words {
 static_assert(L>=1ULL&&L<=128ULL);
 U word[L]{};
};
using RSA4096=Words<LIMBS>;using Product8192=Words<2ULL*LIMBS>;
static_assert(sizeof(RSA4096)==512&&sizeof(Product8192)==1024);
template<U L> constexpr bool equal(const Words<L>& a,const Words<L>& b) noexcept {
 for(U i=0ULL;i<L;++i)if(a.word[i]!=b.word[i])return false;
 return true;
}
template<U L> constexpr bool less(const Words<L>& a,const Words<L>& b) noexcept {
 for(U i=L;i>0ULL;--i)if(a.word[i-1ULL]!=b.word[i-1ULL])return a.word[i-1ULL]<b.word[i-1ULL];
 return false;
}
template<U L> constexpr bool modulus_ok(const Words<L>& n) noexcept {
 static_assert(L<=LIMBS);
 Words<L> one{};one.word[0]=1ULL;
 return less(one,n);
}
// Exact low word and carry; no implicit wrap. Carry is always 0 or 1.
struct Sum {U low{},carry{};};
constexpr Sum add(U a,U b) noexcept {
 return b>MAX-a?Sum{b-(MAX-a)-1ULL,1ULL}:Sum{a+b,0ULL};
}
template<U L> constexpr Words<2ULL*L> product(const Words<L>& a,const Words<L>& b) noexcept {
 static_assert(L<=LIMBS);
 Words<2ULL*L> out{};
 for(U i=0ULL;i<L;++i){
  U carry=0ULL;
  for(U j=0ULL;j<L;++j){
   const auto p=D::product(a.word[i],b.word[j]);
   const auto s=add(p.low,out.word[i+j]);
   const auto t=add(s.low,carry);
   out.word[i+j]=t.low;
   // p+old word+carry <= (2^64-1)^2+2*(2^64-1)=2^128-1.
   carry=p.high+s.carry+t.carry;
  }
  out.word[i+L]=carry;
 }
 return out;
}
// Subtract one word and incoming borrow with explicit carry/borrow semantics.
struct Difference {U low{},borrow{};};
constexpr Difference subtract(U a,U b,U borrow) noexcept {
 const bool first=a<b;
 const U x=first?(MAX-b)+a+1ULL:a-b;
 const bool second=x<borrow;
 return {second?MAX:x-borrow,U(first||second)};
}
// Binary long reduction: r < n before each bit. 2r+bit < 2n.
// Retain the extra high bit until ordered subtraction; never discard carry.
template<U L> constexpr bool reduce(const Words<2ULL*L>& p,const Words<L>& n,Words<L>& out) noexcept {
 static_assert(L<=LIMBS);
 if(!modulus_ok(n))return false;
 Words<L> r{};
 for(U i=2ULL*L;i>0ULL;--i){
  for(U j=64ULL;j>0ULL;--j){
   U carry=(p.word[i-1ULL]>>(j-1ULL))&1ULL;
   for(U k=0ULL;k<L;++k){
    const U next=r.word[k]>>63ULL;
    r.word[k]=((r.word[k]&0x7fffffffffffffffULL)<<1ULL)|carry;
    carry=next;
   }
   if(carry||!less(r,n)){
    U borrow=0ULL;
    for(U k=0ULL;k<L;++k){
     const auto d=subtract(r.word[k],n.word[k],borrow);
     r.word[k]=d.low;borrow=d.borrow;
    }
    if(carry!=borrow)return false;
   }
  }
 }
 out=r;return true;
}
template<U L> constexpr bool mulmod(const Words<L>& x,const Words<L>& y,const Words<L>& n,Words<L>& out) noexcept {
 if(!modulus_ok(n)||!less(x,n)||!less(y,n))return false;
 return reduce<L>(product(x,y),n,out);
}
template<U L> struct Pair {Words<L> x{},y{};};
template<U L> struct Quadratic {
 Pair<L> before{},after{};Words<L> modulus{},a{},b{},c{};U bit{};
};
// 3D-BOOL is a new project-local three-candidate selection, not the existing
// three-bit BOOBOOBLING type. One logical exponent bit, not one CPU instruction.
// PUBLIC arithmetic research only: comparison/reduction is data-dependent.
template<U L> constexpr bool one_step(const Pair<L>& in,const Words<L>& n,U bit,Quadratic<L>& out) noexcept {
 if(bit>1ULL||!modulus_ok(n)||!less(in.x,n)||!less(in.y,n))return false;
 Quadratic<L> w{};w.before=in;w.modulus=n;w.bit=bit;
 if(!mulmod(in.x,in.x,n,w.a)||!mulmod(in.x,in.y,n,w.b)||!mulmod(in.y,in.y,n,w.c))return false;
 w.after=bit?Pair<L>{w.b,w.c}:Pair<L>{w.a,w.b};
 out=w;return true;
}
// Only public exponent 65537; full-width odd modulus, canonical base.
// This is raw arithmetic, NOT a signature verifier, encryption API or key generator.
constexpr bool public65537(const RSA4096& base,const RSA4096& n,RSA4096& out) noexcept {
 if(!(n.word[LIMBS-1ULL]>>63ULL)||!(n.word[0]&1ULL)||!less(base,n))return false;
 Pair<LIMBS> p{};p.x.word[0]=1ULL;p.y=base;
 Quadratic<LIMBS> w{};
 for(U i=17ULL;i>0ULL;--i){
  if(!one_step(p,n,(65537ULL>>(i-1ULL))&1ULL,w))return false;
  p=w.after;
 }
 out=p.x;return true;
}
inline constexpr bool CONSTANT_TIME=false,PRIVATE_KEY_RECOVERY=false,
 NATIVE_QUALIFIED=false,RELEASE_HOLD=true;
}
