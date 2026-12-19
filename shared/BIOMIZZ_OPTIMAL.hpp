// SPDX-License-Identifier: 0BSD
#pragma once
#include "FLAWLESS.hpp"
#include "BIOMIZZ_BUDGETING.hpp"
namespace GLONASS::BIOMIZZ_OPTIMAL {
namespace F=::GLONASS::FLAWLESS;
namespace B=::GLONASS::BIOMIZZ_BUDGETING;
namespace R=F::R;
enum class PROFILE { GENERAL, SHADER_SHORT };
enum class STATUS { EXACT,HOLD,UNDEFINED };
template<unsigned N>struct RESULT {F::JEWELA<N> value{};B::LEDGER budget{};B::LOGICAL_TIME time{};PROFILE profile=PROFILE::GENERAL;};
// Frozen logical counting contract v1: one calculation event per recurrence
// step, one per endpoint construction, two per rounding pair, one per
// comparison, one tabulation per successful result. Not CPU instruction counts.
// Failed attempts retain spent logical cost in the returned receipt.
inline constexpr unsigned CONTRACT_VERSION=1;
template<unsigned N>constexpr STATUS evaluate(PROFILE profile,unsigned start,unsigned limit,unsigned places,
 B::LEDGER budget,B::LOGICAL_TIME time,RESULT<N>& out) noexcept {
 if(profile!=PROFILE::GENERAL&&profile!=PROFILE::SHADER_SHORT)return STATUS::UNDEFINED;
 if(!start||start>limit||limit>4096||places>18||
 (profile==PROFILE::SHADER_SHORT&&places!=2)||!B::balanced(budget)||
 budget.unit!=B::UNIT::LOGICAL_TING)return STATUS::UNDEFINED;
 RESULT<N> r{};r.profile=profile;r.budget=budget;r.time=time;
 auto event=[&](B::EVENT e) constexpr {return B::charge(r.budget,r.time,e,r.budget,r.time);};
 auto stop=[&](B::STATUS s) constexpr {out=r;return s==B::STATUS::UNDEFINED?STATUS::UNDEFINED:STATUS::HOLD;};
 F::Q<N> j{},sum{},ratio{},two{},tail{},upper{},lo{},hi{};
 if(R::make(false,2,1,two)!=R::STATE::EXACT){out=r;return STATUS::HOLD;}
 j=two;
 for(unsigned k=0;k<limit;++k){
  auto st=event(B::EVENT::CALCULATION);if(st!=B::STATUS::EXACT)return stop(st);
  if(R::sum(sum,j,sum)!=R::STATE::EXACT||
     R::make(false,k+1,2*k+3,ratio)!=R::STATE::EXACT||
     R::product(j,ratio,j)!=R::STATE::EXACT){out=r;return STATUS::HOLD;}
  if(k+1<start)continue;
  st=event(B::EVENT::CALCULATION);if(st!=B::STATUS::EXACT)return stop(st);
  if(R::product(two,j,tail)!=R::STATE::EXACT||R::sum(sum,tail,upper)!=R::STATE::EXACT){out=r;return STATUS::HOLD;}
  st=event(B::EVENT::CALCULATION);if(st!=B::STATUS::EXACT)return stop(st);
  if(F::round(sum,places,lo)!=R::STATE::EXACT){out=r;return STATUS::HOLD;}
  st=event(B::EVENT::CALCULATION);if(st!=B::STATUS::EXACT)return stop(st);
  if(F::round(upper,places,hi)!=R::STATE::EXACT){out=r;return STATUS::HOLD;}
  st=event(B::EVENT::CALCULATION);if(st!=B::STATUS::EXACT)return stop(st);
  if(R::cmp(lo.numerator,hi.numerator)||R::cmp(lo.denominator,hi.denominator))continue;
  if(profile==PROFILE::SHADER_SHORT&&!F::equal(lo,157,50)){out=r;return STATUS::HOLD;}
  st=event(B::EVENT::TABULATION);if(st!=B::STATUS::EXACT)return stop(st);
  r.value={{sum,upper,j,tail,k+1},lo,places};out=r;return STATUS::EXACT;
 }
 out=r;return STATUS::HOLD;
}
constexpr bool regression() noexcept {
 bool ok=true;B::LEDGER b{B::UNIT::LOGICAL_TING,21,0,21,0};RESULT<2> r{};
 ok=ok&&evaluate(PROFILE::SHADER_SHORT,6,8,2,b,{},r)==STATUS::EXACT;
 ok=ok&&F::equal(r.value.scalar,157,50)&&r.value.interval.jewels==8;
 ok=ok&&r.budget.expenditure==21&&r.time.femtoseconds==210&&B::balanced(r.budget);
 b={B::UNIT::LOGICAL_TING,20,0,20,0};
 ok=ok&&evaluate(PROFILE::GENERAL,6,8,2,b,{},r)==STATUS::HOLD;
 ok=ok&&r.budget.expenditure==20&&r.value.interval.jewels==0;
 return ok;
}
static_assert(regression());
inline constexpr bool NATIVE_QUALIFIED=false,RELEASE_HOLD=true;
}
