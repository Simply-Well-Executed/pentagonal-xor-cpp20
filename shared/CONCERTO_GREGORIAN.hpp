// SPDX-License-Identifier: 0BSD
#pragma once
#include "CONCERTO_TEMPORAL.hpp"
namespace GLONASS::CONCERTO::GREGORIAN {
namespace X=TEMPORAL;
using STATUS=X::STATUS;
inline constexpr U CYCLE_YEARS=400,CYCLE_DAYS=146097,DAY_SECONDS=86400;
// Proleptic Gregorian, positive years only, ordinal zero = 0001-01-01.
// Uniform nominal civil days: no UTC leap seconds, DST or timezone conversion.
struct DATE {U year{};unsigned month{},day{};};
struct CIVIL {DATE date{};U second{},femtosecond{};};
constexpr bool leap(U year) noexcept {
 return year&&year%4==0&&(year%100!=0||year%400==0);
}
constexpr unsigned month_days(U year,unsigned month) noexcept {
 constexpr unsigned lengths[]={31,28,31,30,31,30,31,31,30,31,30,31};
 if(!year||month<1||month>12)return 0;
 return lengths[month-1]+(month==2&&leap(year)?1U:0U);
}
constexpr bool valid(DATE d) noexcept {
 return d.day&&d.day<=month_days(d.year,d.month);
}
constexpr bool valid(CIVIL c) noexcept {
 return valid(c.date)&&c.second<DAY_SECONDS&&c.femtosecond<T::FS_PER_SECOND;
}
constexpr bool same(DATE a,DATE b) noexcept {
 return a.year==b.year&&a.month==b.month&&a.day==b.day;
}
constexpr bool same(CIVIL a,CIVIL b) noexcept {
 return same(a.date,b.date)&&a.second==b.second&&a.femtosecond==b.femtosecond;
}
constexpr bool ordinal(DATE d,U& out) noexcept {
 if(!valid(d))return false;
 const U y=d.year-1,cycles=y/CYCLE_YEARS,tail=y%CYCLE_YEARS;
 U rest=tail*365+tail/4-tail/100;
 for(unsigned m=1;m<d.month;++m)rest+=month_days(d.year,m);
 rest+=d.day-1;
 if(cycles>(~U(0)-rest)/CYCLE_DAYS)return false;
 out=cycles*CYCLE_DAYS+rest;return true;
}
constexpr bool date(U ordinal,DATE& out) noexcept {
 const U cycles=ordinal/CYCLE_DAYS;
 if(cycles>(~U(0)-400)/CYCLE_YEARS)return false;
 U year=cycles*CYCLE_YEARS+1,rest=ordinal%CYCLE_DAYS;
 for(unsigned i=0;i<400;++i){
  const U n=leap(year)?366:365;
  if(rest<n)break;
  rest-=n;++year;
 }
 for(unsigned m=1;m<=12;++m){
  const U n=month_days(year,m);
  if(rest<n){out={year,m,static_cast<unsigned>(rest+1)};return true;}
  rest-=n;
 }
 return false;
}
// Explicit mapping from a logical basis to nominal Gregorian midnight.
// Source/revision identify the mapping, not the underlying datum.
struct EPOCH {X::BASIS basis{};DATE midnight{};U source{},revision{};};
constexpr bool valid(const EPOCH& e) noexcept {
 U day=0;return X::valid(e.basis)&&e.source&&e.revision&&ordinal(e.midnight,day);
}
constexpr bool same(const EPOCH& a,const EPOCH& b) noexcept {
 return X::same(a.basis,b.basis)&&same(a.midnight,b.midnight)&&
 a.source==b.source&&a.revision==b.revision;
}
struct VIEW {X::IDENTITY identity{};EPOCH epoch{};CIVIL civil{};};
constexpr STATUS project(const X::RECORD& r,const EPOCH& e,VIEW& out) noexcept {
 const auto s=X::assess(r);if(s!=STATUS::EXACT)return s;
 if(!valid(e))return STATUS::REJECTED;
 if(!X::same(r.basis,e.basis))return STATUS::INCOMPARABLE;
 U base=0; if(!ordinal(e.midnight,base))return STATUS::REJECTED;
 const U days=r.elapsed.seconds/DAY_SECONDS;
 if(days>~U(0)-base)return STATUS::HOLD;
 VIEW v{r.identity,e,{}};
 if(!date(base+days,v.civil.date))return STATUS::HOLD;
 v.civil.second=r.elapsed.seconds%DAY_SECONDS;
 v.civil.femtosecond=r.elapsed.femtoseconds;
 out=v;return STATUS::EXACT;
}
constexpr STATUS recover(const VIEW& v,X::RECORD& out) noexcept {
 if(!X::valid(v.identity)||!valid(v.epoch)||!valid(v.civil))return STATUS::REJECTED;
 U base=0,day=0;
 if(!ordinal(v.epoch.midnight,base)||!ordinal(v.civil.date,day))return STATUS::HOLD;
 if(day<base)return STATUS::REJECTED;
 const U delta=day-base;
 if(delta>(~U(0)-v.civil.second)/DAY_SECONDS)return STATUS::HOLD;
 out={v.identity,v.epoch.basis,{delta*DAY_SECONDS+v.civil.second,v.civil.femtosecond},true};
 return STATUS::EXACT;
}
// Independently retained epoch and record are required for agreement.
constexpr STATUS verify(const X::RECORD& r,const EPOCH& e,const VIEW& v) noexcept {
 const auto s=X::assess(r);if(s!=STATUS::EXACT)return s;
 if(!valid(e)||!same(e,v.epoch)||!X::same(r.identity,v.identity))return STATUS::REJECTED;
 X::RECORD back{};const auto q=recover(v,back);if(q!=STATUS::EXACT)return q;
 return X::same(r.basis,back.basis)&&X::same(r.elapsed,back.elapsed)?
 STATUS::EXACT:STATUS::REJECTED;
}
inline constexpr bool RELEASE_HOLD=true;
}
