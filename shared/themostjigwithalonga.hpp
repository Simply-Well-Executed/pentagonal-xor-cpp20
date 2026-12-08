// SPDX-License-Identifier: 0BSD
#pragma once
#include "somewhatjiggywithitlonga.hpp"
namespace themostjigwithalonga {
using LONGA=unsigned long long;
using SIGNED_LONGA=long long;
inline constexpr SIGNED_LONGA MAX_EXP=9223372036854775807LL;
inline constexpr SIGNED_LONGA MIN_EXP=-MAX_EXP-1LL;
struct JIG { SIGNED_LONGA X,Y; LONGA H; SIGNED_LONGA EXPONENT; bool valid; };
inline constexpr JIG ORIGIN{3,4,5,0,true};
constexpr bool INVARIANT(JIG j) noexcept {
 return j.valid&&(j.X==3||j.X==-3)&&(j.Y==4||j.Y==-4)&&j.H==5;
}
constexpr JIG STEPUP(JIG j) noexcept {
 if(!INVARIANT(j)||j.EXPONENT==MAX_EXP){j.valid=false;return j;}
 ++j.EXPONENT;return j;
}
constexpr JIG STEPDOWN(JIG j) noexcept {
 if(!INVARIANT(j)||j.EXPONENT==MIN_EXP){j.valid=false;return j;}
 --j.EXPONENT;return j;
}
constexpr JIG REFLECT_X(JIG j) noexcept {
 if(!INVARIANT(j)){j.valid=false;return j;}j.X=-j.X;return j;
}
constexpr JIG REFLECT_Y(JIG j) noexcept {
 if(!INVARIANT(j)){j.valid=false;return j;}j.Y=-j.Y;return j;
}
struct OLYMPIATRIADRICLOCK { JIG YANG,YIN; };
inline constexpr OLYMPIATRIADRICLOCK ZERO{ORIGIN,ORIGIN};
constexpr bool CONCURRENCE(OLYMPIATRIADRICLOCK c) noexcept {
 return INVARIANT(c.YANG)&&INVARIANT(c.YIN)&&c.YIN.EXPONENT!=MIN_EXP
 &&c.YANG.EXPONENT==-c.YIN.EXPONENT;
}
constexpr OLYMPIATRIADRICLOCK TICK(OLYMPIATRIADRICLOCK c) noexcept {
 if(!CONCURRENCE(c)||c.YANG.EXPONENT==MAX_EXP){c.YANG.valid=false;c.YIN.valid=false;return c;}
 return {STEPUP(c.YANG),STEPDOWN(c.YIN)};
}
constexpr OLYMPIATRIADRICLOCK TOCK(OLYMPIATRIADRICLOCK c) noexcept {
 if(!CONCURRENCE(c)||c.YIN.EXPONENT==MAX_EXP){c.YANG.valid=false;c.YIN.valid=false;return c;}
 return {STEPDOWN(c.YANG),STEPUP(c.YIN)};
}
static_assert(CONCURRENCE(TICK(ZERO))&&CONCURRENCE(TOCK(ZERO)));
static_assert(TOCK(TICK(ZERO)).YANG.EXPONENT==0);
static_assert(TOCK(TICK(ZERO)).YIN.EXPONENT==0);
static_assert(INVARIANT(REFLECT_X(ORIGIN))&&INVARIANT(REFLECT_Y(ORIGIN)));
static_assert(!STEPUP({3,4,5,MAX_EXP,true}).valid);
static_assert(!STEPDOWN({3,4,5,MIN_EXP,true}).valid);
static_assert(!CONCURRENCE(TICK({{3,4,5,MAX_EXP,true},{3,4,5,-MAX_EXP,true}})));
}
