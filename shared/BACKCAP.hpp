// SPDX-License-Identifier: 0BSD
#pragma once
#include "BANKED.hpp"
namespace GLONASS::ORTICULA::BACKCAP {
using U=BANKED::U;
inline constexpr U ARCHIVE_HEADER=48;
struct BYTES {U value{};};
struct DAM {U numerator{},denominator{};};
struct SOURCE {DAM value{};U record{},revision{};};
enum class STATUS { HOLD,READY,CONTRADICTED };
// SI decametre = 10^1 metre. No implicit conversion, rounding,
// reduction, or rewriting of the original rational observation.
constexpr bool valid(DAM x) noexcept{return x.denominator!=0;}
constexpr bool valid(SOURCE x) noexcept{return valid(x.value)&&x.record&&x.revision;}
// Exact comparison without cross-product overflow (continued fractions).
constexpr int compare_valid(DAM a,DAM b) noexcept {
 bool reverse=false;
 for(;;){
  const U q=a.numerator/a.denominator,r=b.numerator/b.denominator;
  if(q!=r){const int s=q<r?-1:1;return reverse?-s:s;}
  const U x=a.numerator%a.denominator,y=b.numerator%b.denominator;
  if(!x||!y){const int s=x==y?0:!x?-1:1;return reverse?-s:s;}
  a={a.denominator,x};b={b.denominator,y};reverse=!reverse;
 }
}
struct GOAL {U id{},revision{};DAM minimum{},maximum{};};
constexpr STATUS assess(const SOURCE* measured,const GOAL* goal) noexcept {
 if(goal&&(!goal->id||!goal->revision||!valid(goal->minimum)||
 !valid(goal->maximum)||compare_valid(goal->minimum,goal->maximum)>0))
  return STATUS::CONTRADICTED;
 if(measured&&!valid(*measured))return STATUS::CONTRADICTED;
 if(!measured||!goal)return STATUS::HOLD;
 return compare_valid(measured->value,goal->minimum)>=0&&
 compare_valid(measured->value,goal->maximum)<=0?STATUS::READY:STATUS::CONTRADICTED;
}
// Digital archive capacity is a distinct dimension, never shelf length.
constexpr bool archive(U members,BYTES payload,BYTES& out) noexcept {
 BANKED::EXTENT e{};
 if(!BANKED::measure(members,e))return false;
 const U base=ARCHIVE_HEADER+e.combined;
 if(payload.value>~U(0)-base)return false;
 out={base+payload.value};return true;
}
constexpr bool boundaries() noexcept {
 constexpr U max=~U(0);
 const GOAL g{1,1,{1,10},{2,10}};
 const SOURCE low{{1,10},1,1},high{{2,10},2,1},above{{21,100},3,1};
 const SOURCE invalid{{1,0},4,1};
 BYTES b{77};
 if(archive(0,{0},b)||archive(4097,{0},b)||archive(1,{max},b)||b.value!=77)return false;
 return archive(1,{0},b)&&b.value==504&&
 assess(&low,&g)==STATUS::READY&&assess(&high,&g)==STATUS::READY&&
 assess(&above,&g)==STATUS::CONTRADICTED&&assess(&invalid,&g)==STATUS::CONTRADICTED&&
 assess(nullptr,&g)==STATUS::HOLD&&assess(&low,nullptr)==STATUS::HOLD&&
 compare_valid({max,max-1},{max-1,max})>0&&compare_valid({2,4},{1,2})==0;
}
static_assert(boundaries());
// Intended-use checks are proposed qualification requirements, not GAMP certification.
inline constexpr bool RELEASE_HOLD=true;
}
