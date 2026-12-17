// SPDX-License-Identifier: 0BSD
#pragma once
#include "CONCERTO_GREGORIAN.hpp"
#include "DIMEPIECE.hpp"
namespace GLONASS::CONCERTO::CHINA_SCHEDULE {
namespace G=GREGORIAN;
namespace X=TEMPORAL;
namespace D=::GLONASS::DIMEPIECE;
namespace H=D::H;
using STATUS=X::STATUS;
inline constexpr U SCHEMA=0x434e434853430001ULL,MAX_ROWS=4096;
// Imported labels, not an astronomical calculator or national schedule claim.
enum class KIND:U { LUNISOLAR_MONTHS=1,WORK_DAYS=2 };
enum class WORK:U { UNSET=0,WORKING=1,REST=2 };
struct ROW {
 U start{},days{},year{},month{};
 bool intercalary=false;
 WORK work{};
};
struct TABLE {
 KIND kind{};
 U schedule{},source{},revision{},protocol{},jurisdiction{};
 const ROW* rows{};
 U count{};
};
constexpr bool row_valid(KIND k,const ROW& r) noexcept {
 if(!r.days||r.days>~U(0)-r.start)return false;
 if(k==KIND::WORK_DAYS)
  return r.days==1&&!r.year&&!r.month&&!r.intercalary&&
   (r.work==WORK::WORKING||r.work==WORK::REST);
 if(k==KIND::LUNISOLAR_MONTHS)
  return (r.days==29||r.days==30)&&r.year&&r.month>=1&&r.month<=12&&r.work==WORK::UNSET;
 return false;
}
constexpr bool successor(const ROW& a,const ROW& b) noexcept {
 if(b.intercalary)return !a.intercalary&&a.year==b.year&&a.month==b.month;
 if(a.month<12)return b.year==a.year&&b.month==a.month+1;
 return a.year!=~U(0)&&b.year==a.year+1&&b.month==1;
}
constexpr bool valid(const TABLE& t) noexcept {
 if(!t.schedule||!t.source||!t.revision||!t.protocol||!t.jurisdiction||
 !t.rows||!t.count||t.count>MAX_ROWS)return false;
 bool leap_seen=false;U year=0;
 for(U i=0;i<t.count;++i){
  const auto& r=t.rows[i];
  if(!row_valid(t.kind,r))return false;
  if(i&&(r.start!=t.rows[i-1].start+t.rows[i-1].days||
   (t.kind==KIND::LUNISOLAR_MONTHS&&!successor(t.rows[i-1],r))))return false;
  if(r.year!=year){year=r.year;leap_seen=false;}
  if(r.intercalary){if(leap_seen)return false;leap_seen=true;}
 }
 return true;
}
constexpr bool digest(const TABLE& t,H::Digest& out) noexcept {
 if(!valid(t))return false;
 H::Stream h;const U meta[]={SCHEMA,U(t.kind),t.schedule,t.source,t.revision,t.protocol,t.jurisdiction,t.count};
 for(U v:meta)if(!D::word(h,v))return false;
 for(U i=0;i<t.count;++i){
  const auto& r=t.rows[i];
  const U words[]={r.start,r.days,r.year,r.month,U(r.intercalary),U(r.work)};
  for(U v:words)if(!D::word(h,v))return false;
 }
 H::Digest d{};if(!h.finish(d))return false;out=d;return true;
}
constexpr STATUS admit(const TABLE& t,const H::Digest* expected) noexcept {
 H::Digest d{};if(!digest(t,d))return STATUS::REJECTED;
 if(!expected)return STATUS::HOLD;
 return H::equal(d,*expected)?STATUS::EXACT:STATUS::REJECTED;
}
struct VIEW {
 G::VIEW civil{};
 KIND kind{};
 U schedule{},source{},revision{},protocol{},jurisdiction{},row{},day{};
 U year{},month{};
 bool intercalary=false;
 WORK work{};
 H::Digest commitment{};
};
// Caller owns stable table bytes and independent expected seal.
// Day labels use the explicit Gregorian epoch mapping, not timezone inference.
constexpr STATUS project(const X::RECORD& r,const G::EPOCH& e,const TABLE& t,
 const H::Digest* expected,VIEW& out) noexcept {
 const auto a=admit(t,expected);if(a!=STATUS::EXACT)return a;
 G::VIEW g{};const auto s=G::project(r,e,g);if(s!=STATUS::EXACT)return s;
 U day=0;if(!G::ordinal(g.civil.date,day))return STATUS::REJECTED;
 for(U i=0;i<t.count;++i){
  const auto& x=t.rows[i];
  if(day>=x.start&&day-x.start<x.days){
   out={g,t.kind,t.schedule,t.source,t.revision,t.protocol,t.jurisdiction,i,
    day-x.start+1,x.year,x.month,x.intercalary,x.work,*expected};
   return STATUS::EXACT;
  }
 }
 return STATUS::HOLD;
}
constexpr STATUS recover(const VIEW& v,const G::EPOCH& e,const TABLE& t,
 const H::Digest* expected,X::RECORD& out) noexcept {
 const auto a=admit(t,expected);if(a!=STATUS::EXACT)return a;
 if(!G::same(v.civil.epoch,e)||!H::equal(v.commitment,*expected))return STATUS::REJECTED;
 X::RECORD r{};const auto s=G::recover(v.civil,r);if(s!=STATUS::EXACT)return s;
 VIEW check{};const auto q=project(r,e,t,expected,check);if(q!=STATUS::EXACT)return q;
 if(v.kind!=check.kind||v.schedule!=check.schedule||v.source!=check.source||
 v.revision!=check.revision||v.protocol!=check.protocol||v.jurisdiction!=check.jurisdiction||
 v.row!=check.row||v.day!=check.day||v.year!=check.year||v.month!=check.month||
 v.intercalary!=check.intercalary||v.work!=check.work)return STATUS::REJECTED;
 out=r;return STATUS::EXACT;
}
inline constexpr bool SOURCE_DATA_VERIFIED=false,RELEASE_HOLD=true;
}
