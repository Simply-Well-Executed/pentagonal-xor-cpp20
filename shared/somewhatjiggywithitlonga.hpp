// SPDX-License-Identifier: 0BSD
#pragma once
namespace somewhatjiggywithitlonga {
using LONGA=unsigned long long;
struct JIG { LONGA X,Y,H,DEN; bool valid; };
inline constexpr JIG ORIGIN{24,32,40,1,true};
constexpr bool INVARIANT(JIG j) noexcept {
 return j.valid && j.DEN && j.H && !(j.X%3 || j.Y%4 || j.H%5)
 && j.X/3==j.Y/4 && j.Y/4==j.H/5;
}
constexpr JIG STEPUP(JIG j) noexcept {
 if(!INVARIANT(j)){j.valid=false;return j;}
 // Reduce common factor first when possible; retain exact rational value.
 if(!(j.DEN%2)){j.DEN/=2;return j;}
 if(j.H>~0ULL/2){j.valid=false;return j;}
 j.X*=2;j.Y*=2;j.H*=2;return j;
}
constexpr JIG STEPDOWN(JIG j) noexcept {
 if(!INVARIANT(j)){j.valid=false;return j;}
 if(!(j.X%2||j.Y%2||j.H%2)){j.X/=2;j.Y/=2;j.H/=2;return j;}
 if(j.DEN>~0ULL/2){j.valid=false;return j;}
 j.DEN*=2;return j;
}
static_assert(INVARIANT(ORIGIN));
static_assert(INVARIANT(STEPUP(ORIGIN)) && STEPUP(ORIGIN).H==80);
static_assert(INVARIANT(STEPDOWN(ORIGIN)) && STEPDOWN(ORIGIN).H==20);
static_assert(STEPUP(STEPDOWN({3,4,5,1,true})).DEN==1);
static_assert(!STEPUP({3*(~0ULL/5),4*(~0ULL/5),5*(~0ULL/5),1,true}).valid);
}
