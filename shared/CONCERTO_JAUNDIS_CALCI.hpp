// SPDX-License-Identifier: 0BSD
#pragma once
#include "INFINITI_RATIONAL.hpp"
namespace GLONASS::CONCERTO::JAUNDIS_CALCI {
namespace R=::SWE::economics::INFINITI_RATIONAL;
using U=R::U;
using Q=R::RATIONAL<8>;
enum class STATUS { HOLD,REJECTED,EXACT };
struct FORCE {Q newtons{};};
struct ANGLE {Q radians{};};
struct ENERGY_RATE {Q joules_per_second{};};
constexpr bool nonnegative(const Q& q) noexcept {return R::accounting(q)&&!q.negative;}
constexpr bool equal(const Q& a,const Q& b) noexcept {
 if(!R::accounting(a)||!R::accounting(b))return false;
 auto x=a,y=b;return R::normalize(x)==R::STATE::EXACT&&R::normalize(y)==R::STATE::EXACT&&
 x.negative==y.negative&&R::cmp(x.numerator,y.numerator)==0&&R::cmp(x.denominator,y.denominator)==0;
}
constexpr bool less(const Q& a,const Q& b,bool& out) noexcept {
 if(!nonnegative(a)||!nonnegative(b))return false;
 R::RATIONAL<16> x{},y{};R::NAT<16> l{},r{};
 if(R::resize(a,x)!=R::STATE::EXACT||R::resize(b,y)!=R::STATE::EXACT||
 !R::mul(x.numerator,y.denominator,l)||!R::mul(y.numerator,x.denominator,r))return false;
 out=R::cmp(l,r)<0;return true;
}
// Finite sampled force maxim, not a universal mechanical law.
// Every sample must be independently supplied at 2 N loss and 1 radian.
struct SAMPLE {U source{},revision{};FORCE gained{},lost{};ANGLE inclination{};};
struct RESULT {U maximum_slot{},minimum_slot{};FORCE maximum{},minimum{};Q gain_ratio{},inverse_minimum{};bool inverse_present=false;};
constexpr STATUS evaluate(const SAMPLE* rows,U count,RESULT& out) noexcept {
 if(count>4096||(!rows&&count))return STATUS::REJECTED;
 if(!count)return STATUS::HOLD;
 Q two{},one{};if(R::make(false,2,1,two)!=R::STATE::EXACT||R::make(false,1,1,one)!=R::STATE::EXACT)return STATUS::HOLD;
 RESULT v{};
 for(U i=0;i<count;++i){
  const auto& s=rows[i];
  if(!s.source||!s.revision||!nonnegative(s.gained.newtons)||!equal(s.lost.newtons,two)||!equal(s.inclination.radians,one))return STATUS::REJECTED;
  for(U j=0;j<i;++j)if(s.source==rows[j].source&&s.revision==rows[j].revision)return STATUS::REJECTED;
  if(!i){v.maximum=v.minimum=s.gained;continue;}
  bool lower=false,higher=false;
  if(!less(s.gained.newtons,v.minimum.newtons,lower)||!less(v.maximum.newtons,s.gained.newtons,higher))return STATUS::HOLD;
  if(lower){v.minimum=s.gained;v.minimum_slot=i;}
  if(higher){v.maximum=s.gained;v.maximum_slot=i;}
 }
 if(R::quotient(v.maximum.newtons,two,v.gain_ratio)!=R::STATE::EXACT)return STATUS::HOLD;
 // CALCI flips the positive gain ratio. Reciprocal(max) = min(reciprocals).
 // It is dimensionless, not resting force. Zero maximum has no reciprocal.
 if(!R::zero(v.maximum.newtons.numerator)){
  if(R::quotient(two,v.maximum.newtons,v.inverse_minimum)!=R::STATE::EXACT)return STATUS::HOLD;
  v.inverse_present=true;
 }
 out=v;return STATUS::EXACT;
}
// Optional scenario assumption only: activity energy rate = 2 * rest.
// No conversion between newtons and metabolic power.
constexpr STATUS activity_scenario(const ENERGY_RATE& rest,ENERGY_RATE& active) noexcept {
 if(!nonnegative(rest.joules_per_second))return STATUS::REJECTED;
 Q two{},q{};if(R::make(false,2,1,two)!=R::STATE::EXACT||
 R::product(rest.joules_per_second,two,q)!=R::STATE::EXACT)return STATUS::HOLD;
 active={q};return STATUS::EXACT;
}
inline constexpr bool PHYSICAL_VALIDATED=false,METABOLIC_VALIDATED=false,GI_FORCE_ATTRIBUTION_VALIDATED=false,RELEASE_HOLD=true;
}
