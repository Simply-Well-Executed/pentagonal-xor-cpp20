// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_UNICORN_COREAO_MAESTRO.hpp"
namespace GLONASS::UNICORN::PANCAKE_T3 {
namespace M=::GLONASS::UNICORN::COREAO_MAESTRO;
using U=M::U;
inline constexpr unsigned MAX_DRAWS=8;
enum class MODE { HOLD,PANCAKE,PARTITIONED };
struct CORE {unsigned id{};bool available{};};
struct PLAN {MODE mode{};unsigned main{},draws{},core[MAX_DRAWS]{};U revision{};};
// IDs are caller-supplied distinct physical-core representatives.
// Do not equate SMT logical processors with independent physical cores.
// Main and draw share only in explicit single-core PANCAKE mode.
constexpr bool plan(const CORE* c,unsigned n,U revision,PLAN& out) noexcept {
 if(!c||!n||n>256||!revision)return false;
 PLAN p{};p.revision=revision;unsigned available=0;
 for(unsigned i=0;i<n;++i){
  if(!c[i].available)continue;
  for(unsigned j=0;j<i;++j)if(c[j].available&&c[i].id==c[j].id)return false;
  if(!available)p.main=c[i].id;
  else if(p.draws<MAX_DRAWS)p.core[p.draws++]=c[i].id;
  ++available;
 }
 if(!available)return false;
 if(available==1){p.mode=MODE::PANCAKE;p.draws=1;p.core[0]=p.main;}
 else p.mode=MODE::PARTITIONED;
 out=p;return true;
}
// A fixed logical tile partition, independent of worker count or affinity.
// A tile ordinal is canonical; worker assignment may change only between groups.
struct RANGE {U first{},count{};};
constexpr bool partition(U tiles,unsigned lanes,unsigned lane,RANGE& out) noexcept {
 if(!tiles||!lanes||lanes>MAX_DRAWS||lane>=lanes)return false;
 U q=tiles/lanes,r=tiles%lanes;
 out={U(lane)*q+(lane<r?lane:r),q+(lane<r?1:0)};return true;
}
struct TICKET {U group{},revision{};unsigned lane{};RANGE range{};};
struct RECEIPT {TICKET ticket{};U source{},completed{};bool supplied{};};
// Serialized conductor state. Workers operate on disjoint caller-owned
// output ranges; only the conductor calls these methods. No OS threads,
// affinity, memory fences or independent authentication implemented here.
class COREAO {
 PLAN p_{};U group_{},last_group_{},tiles_{};
 unsigned issued_{},done_{};bool active_{};
 static constexpr bool valid(const PLAN& p) noexcept {
  if(!p.revision||!p.draws||p.draws>MAX_DRAWS)return false;
  if(p.mode==MODE::PANCAKE)return p.draws==1&&p.core[0]==p.main;
  if(p.mode!=MODE::PARTITIONED)return false;
  for(unsigned i=0;i<p.draws;++i){
   if(p.core[i]==p.main)return false;
   for(unsigned j=0;j<i;++j)if(p.core[i]==p.core[j])return false;
  }return true;
 }
public:
 constexpr bool configure(const PLAN& p) noexcept {
  if(active_||!valid(p)||p.revision<=p_.revision)return false;
  p_=p;return true;
 }
 constexpr bool begin(U group,U tiles) noexcept {
  if(active_||!valid(p_)||!group||group<=last_group_||!tiles)return false;
  group_=group;last_group_=group;tiles_=tiles;issued_=done_=0;active_=true;return true;
 }
 constexpr bool issue(unsigned lane,TICKET& out) noexcept {
  if(!active_||lane>=p_.draws||(issued_&(1U<<lane)))return false;
  RANGE r{};if(!partition(tiles_,p_.draws,lane,r))return false;
  // Empty lanes need no work; their zero-length receipt is still explicit.
  out={group_,p_.revision,lane,r};issued_|=1U<<lane;return true;
 }
 constexpr bool accept(const RECEIPT& r) noexcept {
  const auto& t=r.ticket;
  if(!active_||!r.supplied||!r.source||t.group!=group_||t.revision!=p_.revision||
   t.lane>=p_.draws||!(issued_&(1U<<t.lane))||(done_&(1U<<t.lane)))return false;
  RANGE expected{};if(!partition(tiles_,p_.draws,t.lane,expected)||
   t.range.first!=expected.first||t.range.count!=expected.count||
   r.completed!=expected.count)return false;
  done_|=1U<<t.lane;return true;
 }
 constexpr bool ready() const noexcept {
  return active_&&done_==((1U<<p_.draws)-1U);
 }
 constexpr bool close(U group) noexcept {
  if(group!=group_||!ready())return false;
  active_=false;return true;
 }
};
constexpr bool regression() noexcept {
 CORE c[9]{};for(unsigned i=0;i<9;++i)c[i]={i,true};
 PLAN p{},q{},r{};
 if(!plan(c,4,1,p)||p.draws!=3||p.main!=0||p.core[2]!=3||
 !plan(c,9,2,q)||q.draws!=8||!plan(c,1,3,r)||r.mode!=MODE::PANCAKE||r.core[0]!=r.main)return false;
 COREAO m;if(!m.configure(p)||!m.begin(1,10)||m.configure(q))return false;
 U total=0;
 for(unsigned i=0;i<3;++i){
  TICKET t{};if(!m.issue(i,t)||t.range.first!=total)return false;
  total+=t.range.count;
  RECEIPT e{t,1,t.range.count,true};
  if(!m.accept(e)||m.accept(e))return false;
 }
 if(total!=10||!m.ready()||!m.close(1)||!m.configure(q)||!m.configure(r)||!m.begin(2,10))return false;
 TICKET t{};return m.issue(0,t)&&t.range.first==0&&t.range.count==10&&
 m.accept({t,1,10,true})&&m.close(2);
}
static_assert(regression());
inline constexpr bool NATIVE_QUALIFIED=false,OS_AFFINITY_VERIFIED=false,
 PARALLEL_MEASURED=false,RELEASE_HOLD=true;
}
