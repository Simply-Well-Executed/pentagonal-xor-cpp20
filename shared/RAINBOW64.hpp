// SPDX-License-Identifier: 0BSD
#pragma once
#include "RAINBOWCHASESTAR.hpp"
// Additive 64-phase successor. Existing modulo-32 routes remain unchanged.
namespace GLONASS::RAINBOW64 {
namespace P=::GLONASS::RAINBOWPHAESTAR;
using U=unsigned long long;
static_assert(sizeof(U)==8);
struct STATE { U phase[5]{}; U bits{}; };
struct FOLD {
 qaeaser::fold axes{}; // permutation/sign only; offsets here must be zero
 U offset[5]{}; // independent 1/64-turn offsets
};
constexpr bool valid(const FOLD& f) noexcept {
 if(!qaeaser::valid(f.axes))return false;
 for(unsigned i=0;i<5;++i)
  if(f.axes.offset[i]||f.offset[i]>=64||(i>=f.axes.dimension&&f.offset[i]))return false;
 return true;
}
constexpr bool valid(const STATE& s,unsigned d) noexcept {
 if(d<1||d>5||s.bits>=(1ULL<<d))return false;
 for(unsigned i=0;i<5;++i)if(s.phase[i]>=64||(i>=d&&s.phase[i]))return false;
 return true;
}
constexpr bool equal(const STATE& a,const STATE& b) noexcept {
 if(a.bits!=b.bits)return false;
 for(unsigned i=0;i<5;++i)if(a.phase[i]!=b.phase[i])return false;
 return true;
}
constexpr U sign(U n,bool neg) noexcept{return neg?(64-n)%64:n;}
constexpr bool lift(const qaeaser::fold& old,FOLD& out) noexcept {
 if(!qaeaser::valid(old))return false;
 FOLD f{};f.axes=old;
 for(unsigned i=0;i<5;++i){f.offset[i]=2ULL*old.offset[i];f.axes.offset[i]=0;}
 out=f;return true;
}
constexpr bool seed(const P::PHAESTAR& p,STATE& out) noexcept {
 if(!P::verify(p))return false;
 STATE s{};s.bits=p.phase.bits;
 for(unsigned i=0;i<5;++i)s.phase[i]=2ULL*p.phase.phase.numerator[i];
 out=s;return true;
}
constexpr bool apply(const FOLD& f,const STATE& s,STATE& out) noexcept {
 if(!valid(f)||!valid(s,f.axes.dimension))return false;
 STATE next{};
 for(unsigned i=0;i<f.axes.dimension;++i){
  const unsigned j=f.axes.source[i];
  next.phase[i]=(sign(s.phase[j],f.axes.negative[i])+f.offset[i])%64;
  next.bits|=(((s.bits>>j)&1ULL)^U(f.axes.negative[i]))<<i;
 }
 out=next;return true;
}
constexpr bool inverse(const FOLD& f,FOLD& out) noexcept {
 if(!valid(f))return false;
 FOLD r{};if(!qaeaser::inverse(f.axes,r.axes))return false;
 for(unsigned i=0;i<f.axes.dimension;++i)
  r.offset[f.axes.source[i]]=sign(f.offset[i],!f.axes.negative[i]);
 out=r;return true;
}
inline constexpr bool RELEASE_HOLD=true;
}
