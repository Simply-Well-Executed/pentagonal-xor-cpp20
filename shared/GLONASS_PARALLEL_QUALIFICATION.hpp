// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_MEMORYGON_FOUNDATION.hpp"
namespace GLONASS::PARALLEL_QUALIFICATION {
using U=MEMORYGON_FOUNDATION::U;
inline constexpr bool NATIVE_QUALIFIED=false,MEASURED=false,RELEASE_HOLD=true;
struct TARGET {U core{},scratch{},bytes{};unsigned group{},logical{};};
struct PLAN {TARGET main{},worker[7]{};unsigned count{};U shared_bytes{};};
constexpr bool distinct(TARGET a,TARGET b) noexcept {
 return a.core!=b.core&&(a.group!=b.group||a.logical!=b.logical)&&a.scratch!=b.scratch;
}
constexpr bool valid(TARGET a) noexcept {return a.core&&a.scratch&&a.bytes&&a.logical<64;}
constexpr bool admit(const PLAN& p,U& out) noexcept {
 constexpr U cap=MEMORYGON_FOUNDATION::CAP;
 if(!p.count||p.count>7||!valid(p.main)||p.shared_bytes>cap)return false;
 U total=p.shared_bytes;
 if(p.main.bytes>cap-total)return false;total+=p.main.bytes;
 for(unsigned i=0;i<p.count;++i){
  const auto w=p.worker[i];
  if(!valid(w)||!distinct(w,p.main)||w.bytes>cap-total)return false;
  for(unsigned j=0;j<i;++j)if(!distinct(w,p.worker[j]))return false;
  total+=w.bytes;
 }
 out=total;return true;
}
// Labels represent declared extents and topology, not OS observations.
struct WINDOW {U clock{},begin{},end{};};
constexpr bool valid(WINDOW w) noexcept {return w.clock&&w.end>w.begin;}
constexpr bool overlap(WINDOW a,WINDOW b,U& out) noexcept {
 if(!valid(a)||!valid(b)||a.clock!=b.clock)return false;
 const U lo=a.begin>b.begin?a.begin:b.begin,hi=a.end<b.end?a.end:b.end;
 out=hi>lo?hi-lo:0;return true;
}
struct PAIR {U id{},workload{},frequency{},reference_ticks{},candidate_ticks{};bool candidate_first{},equal{};};
struct SERIES {
 PAIR pair[8]{};unsigned count{};
 constexpr bool append(PAIR p) noexcept {
  if(count>=8||!p.id||!p.workload||!p.frequency||!p.reference_ticks||!p.candidate_ticks||
   !p.equal||p.candidate_first!=bool(count%2))return false;
  if(count&&(p.id<=pair[count-1].id||p.workload!=pair[0].workload||p.frequency!=pair[0].frequency))return false;
  pair[count++]=p;return true;
 }
 constexpr bool balanced() const noexcept {return count>=2&&count<=8&&count%2==0;}
};
constexpr bool regression() noexcept {
 PLAN p{};p.main={1,1,4096,0,0};p.count=7;p.shared_bytes=4096;
 for(unsigned i=0;i<7;++i)p.worker[i]={i+2,i+2,4096,0,i+1};
 U n=99;if(!admit(p,n)||n!=9*4096)return false;
 auto bad=p;bad.worker[6].scratch=1;if(admit(bad,n))return false;
 bad=p;bad.worker[6].core=1;if(admit(bad,n))return false;
 bad=p;bad.worker[6].logical=0;if(admit(bad,n))return false;
 bad=p;bad.shared_bytes=MEMORYGON_FOUNDATION::CAP-8*4096;
 if(!admit(bad,n)||n!=MEMORYGON_FOUNDATION::CAP)return false;
 ++bad.shared_bytes;if(admit(bad,n))return false;
 if(!overlap({1,10,30},{1,20,40},n)||n!=10||
 !overlap({1,10,20},{1,20,30},n)||n||overlap({1,10,20},{2,10,20},n))return false;
 SERIES s{};PAIR a{1,1,1000,120,80,false,true};
 if(!s.append(a)||s.balanced()||s.append(a))return false;
 a.id=2;a.candidate_first=true;
 return s.append(a)&&s.balanced();
}
static_assert(regression());
}
