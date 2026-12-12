// SPDX-License-Identifier: 0BSD
#pragma once
#include "RAINBOWQAEASER.hpp"
namespace GLONASS::RAINBOWCHASESTAR {
namespace Q=::GLONASS::RAINBOWQAEASER;
namespace P=Q::P;
// Bounded deterministic phase chase, not a scheduler or physical animation.
// At most 32 steps; each step preserves source and independent color identity.
struct CHASE {
 Q::ROUTE route{};
 qaeaser::state frames[33]{};
 unsigned steps{};
 bool valid=false;
};
constexpr CHASE make(const Q::ROUTE& r,unsigned steps) noexcept {
 if(!Q::verify(r)||steps>32)return {};
 CHASE c{};c.route=r;c.steps=steps;c.frames[0]=r.source.phase;
 for(unsigned i=0;i<steps;++i)
  if(!qaeaser::apply(r.forward,c.frames[i],c.frames[i+1]))return {};
 c.valid=true;return c;
}
constexpr bool verify(const CHASE& c) noexcept {
 if(!c.valid||c.steps>32||!Q::verify(c.route)||
 !Q::equal(c.frames[0],c.route.source.phase))return false;
 for(unsigned i=0;i<c.steps;++i){
  qaeaser::state f{},b{};
  if(!qaeaser::apply(c.route.forward,c.frames[i],f)||
     !Q::equal(f,c.frames[i+1])||
     !qaeaser::apply(c.route.reverse,c.frames[i+1],b)||
     !Q::equal(b,c.frames[i]))return false;
 }
 return true;
}
constexpr bool rewind(const CHASE& c,unsigned& address) noexcept {
 if(!verify(c))return false;
 auto state=c.frames[c.steps];
 for(unsigned i=0;i<c.steps;++i)
  if(!qaeaser::apply(c.route.reverse,state,state))return false;
 return Q::equal(state,c.route.source.phase)&&P::recover(c.route.source,address);
}
inline constexpr bool RELEASE_HOLD=true;
}
