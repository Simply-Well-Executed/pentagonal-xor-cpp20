/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "NOSTRODOMAS.hpp"
namespace SWE::NOSTRODOMAS::INTERVAL {
inline constexpr unsigned CAPACITY=32;
enum class CATEGORY:unsigned char {WORK,NECESSITY,ADMINISTRATION,CAREGIVING};
enum class COVERAGE:unsigned char {UNKNOWN,PARTIAL,COMPLETE};
enum class STATE:unsigned char {INVALID,HOLD,EXACT};
struct RECORD {U64 begin,end,source;CATEGORY category;};
struct DAY {U64 time;RECORD records[CAPACITY];unsigned count;COVERAGE coverage[4];};
struct PREFIX_WITNESS {U64 compulsory_lower,compulsory_upper,luxury_lower,luxury_upper;STATE state;};
struct WITNESS {
 U64 compulsory_lower,compulsory_upper,luxury_lower,luxury_upper,overlap;
 unsigned observed_mask,complete_mask,zero_mask;
 STATE state;
 PREFIX_WITNESS ladder[4];
};
constexpr WITNESS inspect(const DAY& day) noexcept {
 WITNESS r{};
 if(!day.time||day.count>CAPACITY)return r;
 for(unsigned i=0;i<4;++i){
  switch(day.coverage[i]){
   case COVERAGE::COMPLETE:r.complete_mask|=1u<<i;break;
   case COVERAGE::PARTIAL:case COVERAGE::UNKNOWN:break;
   default:return {};
  }
 }
 for(unsigned i=0;i<day.count;++i){
  const auto& x=day.records[i];
  const unsigned c=static_cast<unsigned>(x.category);
  if(c>=4||!x.source||x.begin>=x.end||x.end>day.time)return {};
  for(unsigned j=0;j<i;++j)if(day.records[j].source==x.source)return {};
  r.observed_mask|=1u<<c;
 }
 r.zero_mask=r.complete_mask&~r.observed_mask;
 U64 cursor=0;
 while(cursor<day.time){
  U64 next=day.time;unsigned active=0,active_categories=0;
  for(unsigned i=0;i<day.count;++i){
   const auto& x=day.records[i];
   if(x.begin>cursor&&x.begin<next)next=x.begin;
   if(x.end>cursor&&x.end<next)next=x.end;
   if(x.begin<=cursor&&cursor<x.end){
    ++active;active_categories|=1u<<static_cast<unsigned>(x.category);
   }
  }
  const U64 duration=next-cursor;
  if(active)r.compulsory_lower+=duration;
  if(active>1)r.overlap+=duration;
  for(unsigned i=0;i<4;++i)
   if(active_categories&((1u<<(i+1))-1u))r.ladder[i].compulsory_lower+=duration;
  cursor=next;
 }
 for(unsigned i=0;i<4;++i){
  if(!EQ::ordinary(i+1))return {};
  auto& p=r.ladder[i];const unsigned mask=(1u<<(i+1))-1u;
  p.luxury_upper=day.time-p.compulsory_lower;
  if((r.complete_mask&mask)==mask){
   p.compulsory_upper=p.compulsory_lower;p.luxury_lower=p.luxury_upper;p.state=STATE::EXACT;
  }else{p.compulsory_upper=day.time;p.state=STATE::HOLD;}
 }
 const auto p=r.ladder[3];
 r.compulsory_upper=p.compulsory_upper;r.luxury_lower=p.luxury_lower;r.luxury_upper=p.luxury_upper;r.state=p.state;
 return r;
}
constexpr DAY fixture(bool complete=true) noexcept {
 DAY d{};d.time=24;
 if(complete)for(auto& c:d.coverage)c=COVERAGE::COMPLETE;
 return d;
}
constexpr bool I01() noexcept {
 const auto r=inspect(fixture());
 return r.state==STATE::EXACT&&r.compulsory_lower==0&&r.compulsory_upper==0&&r.luxury_lower==24&&r.luxury_upper==24&&r.zero_mask==15;
}
constexpr bool I02() noexcept {
 const auto r=inspect(fixture(false));
 return r.state==STATE::HOLD&&r.zero_mask==0&&r.compulsory_lower==0&&r.compulsory_upper==24&&r.luxury_lower==0&&r.luxury_upper==24;
}
constexpr bool I03() noexcept {
 auto d=fixture();d.records[0]={1,4,1,CATEGORY::WORK};d.records[1]={7,11,2,CATEGORY::NECESSITY};d.count=2;
 const auto r=inspect(d);return r.state==STATE::EXACT&&r.compulsory_lower==7&&r.overlap==0&&r.luxury_lower==17;
}
constexpr bool I04() noexcept {
 auto d=fixture();d.records[0]={2,8,1,CATEGORY::ADMINISTRATION};d.records[1]={5,10,2,CATEGORY::CAREGIVING};d.count=2;
 const auto r=inspect(d);return r.state==STATE::EXACT&&r.compulsory_lower==8&&r.overlap==3&&r.luxury_lower==16&&r.ladder[2].compulsory_lower==6;
}
constexpr bool I05() noexcept {
 auto d=fixture();d.records[0]={2,12,1,CATEGORY::WORK};d.records[1]={4,6,2,CATEGORY::WORK};d.count=2;
 const auto r=inspect(d);return r.state==STATE::EXACT&&r.compulsory_lower==10&&r.overlap==2&&r.observed_mask==1;
}
constexpr bool I06() noexcept {
 auto d=fixture();d.records[0]={0,4,1,CATEGORY::WORK};d.records[1]={4,8,2,CATEGORY::CAREGIVING};d.count=2;
 const auto r=inspect(d);return r.state==STATE::EXACT&&r.compulsory_lower==8&&r.overlap==0;
}
constexpr bool I07() noexcept {
 auto d=fixture();d.time=~U64{0};d.count=3;
 d.records[0]={0,d.time,1,CATEGORY::WORK};d.records[1]={0,d.time,2,CATEGORY::ADMINISTRATION};d.records[2]={0,d.time,3,CATEGORY::CAREGIVING};
 const auto r=inspect(d);return r.state==STATE::EXACT&&r.compulsory_lower==d.time&&r.overlap==d.time&&r.luxury_lower==0;
}
constexpr bool I08() noexcept {
 auto d=fixture();d.count=1;d.records[0]={5,4,1,CATEGORY::WORK};if(inspect(d).state!=STATE::INVALID)return false;
 d.records[0]={1,25,1,CATEGORY::WORK};if(inspect(d).state!=STATE::INVALID)return false;
 d.records[0]={1,1,1,CATEGORY::WORK};if(inspect(d).state!=STATE::INVALID)return false;
 d.records[0]={1,2,0,CATEGORY::WORK};if(inspect(d).state!=STATE::INVALID)return false;
 d.records[0]={1,2,1,static_cast<CATEGORY>(4)};if(inspect(d).state!=STATE::INVALID)return false;
 d.records[0]={1,2,1,CATEGORY::WORK};d.records[1]={2,3,1,CATEGORY::WORK};d.count=2;
 if(inspect(d).state!=STATE::INVALID)return false;
 d.count=33;if(inspect(d).state!=STATE::INVALID)return false;
 d.count=0;d.coverage[0]=static_cast<COVERAGE>(3);
 if(inspect(d).state!=STATE::INVALID)return false;
 d=fixture();d.time=0;return inspect(d).state==STATE::INVALID;
}
constexpr bool I09() noexcept {
 auto d=fixture(false);d.coverage[0]=COVERAGE::COMPLETE;d.coverage[2]=COVERAGE::PARTIAL;
 d.records[0]={3,9,1,CATEGORY::ADMINISTRATION};d.count=1;
 const auto r=inspect(d);return r.state==STATE::HOLD&&r.compulsory_lower==6&&r.compulsory_upper==24&&r.luxury_lower==0&&r.luxury_upper==18&&r.zero_mask==1&&r.observed_mask==4&&r.ladder[0].state==STATE::EXACT&&r.ladder[2].state==STATE::HOLD;
}
static_assert(I01());static_assert(I02());static_assert(I03());
static_assert(I04());static_assert(I05());static_assert(I06());
static_assert(I07());static_assert(I08());static_assert(I09());
// Separate capacity/boundary review fixtures; I01-I09 remain unchanged.
constexpr bool B01() noexcept {
 auto d=fixture();d.time=65;d.count=CAPACITY;
 for(unsigned i=0;i<CAPACITY;++i)d.records[i]={2u*i+1u,2u*i+2u,i+1u,static_cast<CATEGORY>(i%4)};
 const auto r=inspect(d);
 return r.state==STATE::EXACT&&r.compulsory_lower==32&&r.overlap==0&&r.luxury_lower==33&&
 r.ladder[0].compulsory_lower==8&&r.ladder[1].compulsory_lower==16&&r.ladder[2].compulsory_lower==24;
}
constexpr bool B02() noexcept {
 auto d=fixture();d.time=~U64{0};d.count=CAPACITY;
 for(unsigned i=0;i<CAPACITY;++i)d.records[i]={0,d.time,i+1u,static_cast<CATEGORY>(i%4)};
 const auto r=inspect(d);
 return r.state==STATE::EXACT&&r.compulsory_lower==d.time&&r.overlap==d.time&&r.luxury_upper==0;
}
constexpr bool B03() noexcept {
 auto d=fixture();d.time=~U64{0};d.count=CAPACITY;
 for(unsigned i=0;i<CAPACITY;++i)d.records[i]={i,d.time-i,i+1u,static_cast<CATEGORY>(i%4)};
 const auto r=inspect(d);
 return r.state==STATE::EXACT&&r.compulsory_lower==d.time&&r.overlap==d.time-2;
}
constexpr bool B04() noexcept {
 auto d=fixture();d.time=~U64{0};d.count=CAPACITY;
 for(unsigned i=0;i<CAPACITY;++i)d.records[i]={d.time-64+2u*i,d.time-63+2u*i,i+1u,static_cast<CATEGORY>(i%4)};
 const auto r=inspect(d);
 return r.state==STATE::EXACT&&r.compulsory_lower==32&&r.overlap==0&&r.luxury_lower==d.time-32;
}
constexpr bool B05() noexcept {
 auto d=fixture(false);d.time=~U64{0};d.count=CAPACITY;
 for(unsigned i=0;i<CAPACITY;++i)d.records[i]={0,d.time,i+1u,CATEGORY::WORK};
 d.coverage[0]=COVERAGE::COMPLETE;
 const auto r=inspect(d);
 return r.state==STATE::HOLD&&r.compulsory_lower==d.time&&r.compulsory_upper==d.time&&
 r.luxury_lower==0&&r.luxury_upper==0&&r.zero_mask==0&&r.ladder[0].state==STATE::EXACT;
}
constexpr bool B06() noexcept {
 auto d=fixture();d.time=65;d.count=CAPACITY;
 for(unsigned i=0;i<CAPACITY;++i)d.records[i]={2u*i+1u,2u*i+2u,i+1u,CATEGORY::WORK};
 d.records[CAPACITY-1].source=1;
 if(inspect(d).state!=STATE::INVALID)return false;
 d.records[CAPACITY-1].source=CAPACITY;d.count=CAPACITY+1;
 return inspect(d).state==STATE::INVALID;
}
static_assert(B01());static_assert(B02());static_assert(B03());
static_assert(B04());static_assert(B05());static_assert(B06());
inline constexpr bool MISSING_EVIDENCE_EQUALS_ZERO=false,NATIVE_QUALIFIED=false,RELEASE_AUTHORIZED=false;
}
