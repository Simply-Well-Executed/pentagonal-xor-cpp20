/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "equilibirium_policy.hpp"
namespace SWE::NOSTRODOMAS {
using U64=unsigned long long;
namespace EQ=::swe::mathematical_models::EQUILIBIRIUM::POLICY;
inline constexpr unsigned DIMENSIONS=4;
static_assert(EQ::ordinary(DIMENSIONS));
struct LIFE { U64 TIME,WORK,NECESSITY,ADMINISTRATION,CAREGIVING; };
struct RATIO { U64 numerator,denominator;bool valid; };
struct PREFIX { U64 compulsory,remaining;bool valid; };
struct WITNESS {
 U64 COMPULSORY,LUXURY;
 RATIO FREEDOM;
 bool valid;
 PREFIX ladder[DIMENSIONS];
};
constexpr WITNESS EQUILIBRIUM(LIFE x) noexcept {
 WITNESS r{};
 if(!x.TIME)return r;
 U64 remaining=x.TIME;
 const U64 obligations[DIMENSIONS]={x.WORK,x.NECESSITY,x.ADMINISTRATION,x.CAREGIVING};
 for(unsigned i=0;i<DIMENSIONS;++i){
  if(!EQ::ordinary(i+1)||obligations[i]>remaining)return r;
  remaining-=obligations[i];
  r.ladder[i]={x.TIME-remaining,remaining,true};
 }
 r.COMPULSORY=x.TIME-remaining;
 r.LUXURY=remaining;
 r.FREEDOM={remaining,x.TIME,true};
 r.valid=true;
 return r;
}
// Same currency, period and income definition required; no benefit eligibility inference.
constexpr RATIO POVERTY(U64 annual_income,U64 poverty_line) noexcept {
 return poverty_line?RATIO{annual_income,poverty_line,true}:RATIO{};
}
inline constexpr bool DISABILITY_IMPLIES_LAZINESS=false;
inline constexpr bool UNEMPLOYMENT_IMPLIES_LUXURY=false;
inline constexpr bool INCOME_IMPLIES_WEALTH=false;
inline constexpr bool CAREGIVING_IS_LABOR=true;
inline constexpr bool ADMINISTRATIVE_SURVIVAL_IS_LABOR=true;
inline constexpr bool RELEASE_AUTHORIZED=false,NATIVE_QUALIFIED=false;
// Synthetic fixtures only; no individual records or real benefit schedules.
constexpr bool N01() noexcept {
 const auto r=EQUILIBRIUM({24,0,8,7,5});
 return r.valid&&r.COMPULSORY==20&&r.LUXURY==4&&r.FREEDOM.valid&&r.FREEDOM.numerator==4&&r.FREEDOM.denominator==24;
}
constexpr bool N02() noexcept {
 const auto a=EQUILIBRIUM({24,6,8,3,5}),b=EQUILIBRIUM({24,0,8,9,5});
 return a.valid&&b.valid&&a.LUXURY==b.LUXURY&&a.COMPULSORY==b.COMPULSORY;
}
constexpr bool N03() noexcept {
 const auto r=EQUILIBRIUM({24,0,0,0,0});
 return r.valid&&r.COMPULSORY==0&&r.LUXURY==24&&r.FREEDOM.numerator==r.FREEDOM.denominator;
}
constexpr bool N04() noexcept {
 const auto r=EQUILIBRIUM({24,4,8,7,5});
 return r.valid&&r.LUXURY==0&&r.FREEDOM.valid&&r.FREEDOM.numerator==0;
}
constexpr bool N05() noexcept {
 const auto r=EQUILIBRIUM({24,9,8,7,5});
 return !r.valid&&!r.FREEDOM.valid&&r.ladder[2].valid&&!r.ladder[3].valid;
}
constexpr bool N06() noexcept {
 const auto r=EQUILIBRIUM({0,0,0,0,0});
 return !r.valid&&!r.FREEDOM.valid&&!r.ladder[0].valid;
}
constexpr bool N07() noexcept {
 constexpr U64 max=~U64{0};
 const auto r=EQUILIBRIUM({max,max-3,1,1,1});
 return r.valid&&r.COMPULSORY==max&&r.LUXURY==0&&!EQUILIBRIUM({max,max,1,0,0}).valid;
}
constexpr bool N08() noexcept {
 const auto a=POVERTY(300,100),b=POVERTY(0,100),c=POVERTY(300,0);
 return a.valid&&a.numerator==300&&a.denominator==100&&b.valid&&b.numerator==0&&!c.valid;
}
constexpr bool N09() noexcept {
 const auto r=EQUILIBRIUM({20,2,3,4,5});
 const U64 expected[4]={2,5,9,14};
 if(!r.valid)return false;
 for(unsigned i=0;i<DIMENSIONS;++i)
  if(!r.ladder[i].valid||r.ladder[i].compulsory!=expected[i]||
     r.ladder[i].remaining!=20-expected[i])return false;
 return !DISABILITY_IMPLIES_LAZINESS&&!UNEMPLOYMENT_IMPLIES_LUXURY&&!INCOME_IMPLIES_WEALTH&&
 CAREGIVING_IS_LABOR&&ADMINISTRATIVE_SURVIVAL_IS_LABOR&&!RELEASE_AUTHORIZED;
}
static_assert(N01());static_assert(N02());static_assert(N03());
static_assert(N04());static_assert(N05());static_assert(N06());
static_assert(N07());static_assert(N08());static_assert(N09());
}
