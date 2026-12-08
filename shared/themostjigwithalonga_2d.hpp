// SPDX-License-Identifier: 0BSD
#pragma once
#include "themostjigwithalonga.hpp"
namespace themostjigwithalonga::D2 {
// Two independent scale parameters, not two spatial dimensions newly added.
// Each coordinate is coefficient * 2^exponent. No materialized huge powers.
struct JIG { SIGNED_LONGA X,Y,EX,EY; bool valid; };
inline constexpr JIG ORIGIN{3,4,0,0,true};
constexpr bool INVARIANT(JIG j) noexcept {
 return j.valid&&(j.X==3||j.X==-3)&&(j.Y==4||j.Y==-4);
}
// Exact squared norm as two symbolic terms: 9*2^(2EX)+16*2^(2EY).
// Store exponent and multiplicity separately: doubling signed EX can overflow.
struct TERM { LONGA coefficient; SIGNED_LONGA exponent; unsigned multiplicity; };
struct NORM2 { TERM x,y; bool valid; };
constexpr NORM2 SQUARED_NORM(JIG j) noexcept {
 return {{9,j.EX,2},{16,j.EY,2},INVARIANT(j)};
}
enum class AXIS { X,Y };
constexpr JIG STEP(JIG j,AXIS axis,bool up) noexcept {
 if(!INVARIANT(j)||(axis!=AXIS::X&&axis!=AXIS::Y)){j.valid=false;return j;}
 auto& e=axis==AXIS::X?j.EX:j.EY;
 if((up&&e==MAX_EXP)||(!up&&e==MIN_EXP)){j.valid=false;return j;}
 if(up)++e;else --e;
 return j;
}
constexpr JIG REFLECT(JIG j,AXIS axis) noexcept {
 if(!INVARIANT(j)||(axis!=AXIS::X&&axis!=AXIS::Y)){j.valid=false;return j;}
 if(axis==AXIS::X)j.X=-j.X;else j.Y=-j.Y;return j;
}
constexpr bool SAME(JIG a,JIG b) noexcept {
 return a.X==b.X&&a.Y==b.Y&&a.EX==b.EX&&a.EY==b.EY&&a.valid==b.valid;
}
struct CLOCK { JIG YANG,YIN; };
inline constexpr CLOCK ZERO{ORIGIN,ORIGIN};
constexpr bool CONCURRENCE(CLOCK c) noexcept {
 return INVARIANT(c.YANG)&&INVARIANT(c.YIN)
 &&c.YIN.EX!=MIN_EXP&&c.YIN.EY!=MIN_EXP
 &&c.YANG.EX==-c.YIN.EX&&c.YANG.EY==-c.YIN.EY;
}
constexpr CLOCK STEP(CLOCK c,AXIS axis,bool up) noexcept {
 if(CONCURRENCE(c)){
  CLOCK next{STEP(c.YANG,axis,up),STEP(c.YIN,axis,!up)};
  if(CONCURRENCE(next))return next;
 }
 c.YANG.valid=false;c.YIN.valid=false;return c;
}
constexpr themostjigwithalonga::JIG DIAGONAL(JIG j) noexcept {
 return {j.X,j.Y,5,j.EX,INVARIANT(j)&&j.EX==j.EY};
}
static_assert(CONCURRENCE(ZERO));
static_assert(CONCURRENCE(STEP(ZERO,AXIS::X,true)));
static_assert(CONCURRENCE(STEP(STEP(ZERO,AXIS::X,true),AXIS::Y,false)));
static_assert(SAME(STEP(STEP(ORIGIN,AXIS::X,true),AXIS::X,false),ORIGIN));
static_assert(SAME(STEP(STEP(ORIGIN,AXIS::X,true),AXIS::Y,false),
                   STEP(STEP(ORIGIN,AXIS::Y,false),AXIS::X,true)));
static_assert(SAME(REFLECT(REFLECT(ORIGIN,AXIS::Y),AXIS::Y),ORIGIN));
static_assert(DIAGONAL({3,4,3,3,true}).valid);
static_assert(!DIAGONAL({3,4,3,2,true}).valid);
static_assert(SQUARED_NORM({3,4,MAX_EXP,MIN_EXP,true}).x.exponent==MAX_EXP);
static_assert(!STEP({3,4,MAX_EXP,0,true},AXIS::X,true).valid);
static_assert(!STEP({3,4,0,MIN_EXP,true},AXIS::Y,false).valid);
}
