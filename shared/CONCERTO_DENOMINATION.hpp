// SPDX-License-Identifier: 0BSD
#pragma once
#include "CONCERTO_TEMPORAL.hpp"
#include "SLACKLINE.hpp"
namespace GLONASS::CONCERTO::DENOMINATION {
namespace X=TEMPORAL;
namespace L=::GLONASS::SLACKLINE;
using STATUS=X::STATUS;
enum class KIND:U {
 QUARTERPHASE=1,MODEL_LUNAR32=2,QUARTER=3,YEARICLE=4,
 CIESTA=5,ISLAND=6,COMPRESSED=7,GREGORIAN_FIXED=8,YURGUL=9
};
struct PERIOD {KIND kind{};U source{},revision{},protocol{},span{};};
// Days derived from existing authorities; span is meaningful only for YURGUL.
constexpr bool days(const PERIOD& p,U& out) noexcept {
 if(!p.source||!p.revision||!p.protocol)return false;
 U n=0;
 if(p.kind==KIND::YURGUL){
  if(!p.span||p.span>~U(0)/::GLONASS::YEARICLE::DAYS)return false;
  n=p.span*::GLONASS::YEARICLE::DAYS;
 }else{
  if(p.span)return false;
  switch(p.kind){
   case KIND::QUARTERPHASE:n=::GLONASS::QUARTERPHASE::PHASE_DAYS;break;
   case KIND::MODEL_LUNAR32:n=::GLONASS::QUARTERPHASE::MONTH_DAYS;break;
   case KIND::QUARTER:n=::GLONASS::YEARICLE::QUARTER_MONTHS*::GLONASS::QUARTERPHASE::MONTH_DAYS;break;
   case KIND::YEARICLE:n=::GLONASS::YEARICLE::DAYS;break;
   case KIND::CIESTA:n=L::days(L::CLOCK::CIESTA);break;
   case KIND::ISLAND:n=L::days(L::CLOCK::ISLAND);break;
   case KIND::COMPRESSED:n=L::days(L::CLOCK::COMPRESSED);break;
   case KIND::GREGORIAN_FIXED:n=L::days(L::CLOCK::GREGORIAN);break;
   default:return false;
  }
 }
 out=n;return true;
}
constexpr bool same(const PERIOD& a,const PERIOD& b) noexcept {
 return a.kind==b.kind&&a.source==b.source&&a.revision==b.revision&&
 a.protocol==b.protocol&&a.span==b.span;
}
struct VIEW {
 X::IDENTITY identity{};
 X::BASIS basis{};
 PERIOD period{};
 U cycle{},day{},second{},femtosecond{};
};
// Zero-based cycle and day. Divide elapsed days before multiplying anything:
// valid very large YURGUL spans need not fit in a single seconds integer.
constexpr STATUS project(const X::RECORD& r,const PERIOD& p,VIEW& out) noexcept {
 const auto s=X::assess(r);if(s!=STATUS::EXACT)return s;
 U n=0;if(!days(p,n))return STATUS::REJECTED;
 if(p.protocol!=r.basis.protocol)return STATUS::INCOMPARABLE;
 constexpr U unit=::GLONASS::QUARTERPHASE::DAY_SECONDS;
 const U total=r.elapsed.seconds/unit;
 out={r.identity,r.basis,p,total/n,total%n,r.elapsed.seconds%unit,r.elapsed.femtoseconds};
 return STATUS::EXACT;
}
constexpr STATUS recover(const VIEW& v,X::RECORD& out) noexcept {
 U n=0;
 constexpr U unit=::GLONASS::QUARTERPHASE::DAY_SECONDS;
 if(!X::valid(v.identity)||!X::valid(v.basis)||!days(v.period,n)||
 v.day>=n||v.second>=unit||v.femtosecond>=T::FS_PER_SECOND)return STATUS::REJECTED;
 if(v.period.protocol!=v.basis.protocol)return STATUS::INCOMPARABLE;
 if(v.cycle>(~U(0)-v.day)/n)return STATUS::HOLD;
 const U total=v.cycle*n+v.day;
 if(total>(~U(0)-v.second)/unit)return STATUS::HOLD;
 out={v.identity,v.basis,{total*unit+v.second,v.femtosecond},true};
 return STATUS::EXACT;
}
constexpr STATUS verify(const X::RECORD& expected,const PERIOD& period,const VIEW& v) noexcept {
 const auto s=X::assess(expected);if(s!=STATUS::EXACT)return s;
 if(!same(period,v.period)||!X::same(expected.identity,v.identity))return STATUS::REJECTED;
 X::RECORD back{};const auto q=recover(v,back);if(q!=STATUS::EXACT)return q;
 return X::same(expected.basis,back.basis)&&X::same(expected.elapsed,back.elapsed)?
 STATUS::EXACT:STATUS::REJECTED;
}
// Re-denomination is exact elapsed-time preservation, not cycle scaling.
constexpr STATUS convert(const VIEW& from,const PERIOD& expected_source,
 const PERIOD& target,VIEW& out) noexcept {
 if(!same(from.period,expected_source))return STATUS::REJECTED;
 X::RECORD r{};const auto s=recover(from,r);if(s!=STATUS::EXACT)return s;
 return project(r,target,out);
}
inline constexpr bool RELEASE_HOLD=true;
}
