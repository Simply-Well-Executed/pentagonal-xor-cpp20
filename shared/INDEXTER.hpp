// SPDX-License-Identifier: 0BSD
#pragma once
#include "BOOLEANSTAR.hpp"
#include "QAEASER.hpp"
namespace GLONASS::INDEXTER {
namespace B=::swe::geometry::booleanstar;
using U=unsigned long long;
enum class STATUS { HOLD, READY, REJECTED };
struct ROW { unsigned person,edge,source; U tick; unsigned address; };
// tick is a caller-supplied logical observation clock, not historical date or CPU time.
constexpr bool equal(ROW a,ROW b) noexcept {
 return a.person==b.person&&a.edge==b.edge&&a.source==b.source&&a.tick==b.tick&&a.address==b.address;
}
constexpr bool valid(ROW r) noexcept {return r.person&&r.edge&&r.source;}
constexpr unsigned field(ROW r,unsigned i) noexcept {
 return i==0?r.person:i==1?r.edge:i==2?r.source:r.address;
}
constexpr bool less(ROW a,ROW b) noexcept {
 if(a.person!=b.person)return a.person<b.person;
 if(a.edge!=b.edge)return a.edge<b.edge;
 if(a.source!=b.source)return a.source<b.source;
 if(a.tick!=b.tick)return a.tick<b.tick;
 return a.address<b.address;
}
template<unsigned N> struct INDEX {
 static_assert(N>0&&N<=4096);
 ROW rows[N]{}; unsigned order[N]{},count{}; bool sealed{};
 constexpr bool append(ROW r) noexcept {
  if(sealed||count>=N||!valid(r))return false;
  for(unsigned i=0;i<count;++i)if(rows[i].address==r.address)return false;
  rows[count++]=r;return true;
 }
 constexpr bool verify() const noexcept {
  if(!sealed||!count||count>N)return false;
  bool seen[N]{};
  for(unsigned i=0;i<count;++i){
   if(!valid(rows[i])||order[i]>=count||seen[order[i]])return false;
   seen[order[i]]=true;
   if(i&&less(rows[order[i]],rows[order[i-1]]))return false;
   for(unsigned j=0;j<i;++j)if(rows[i].address==rows[j].address)return false;
  }
  return true;
 }
 constexpr bool seal() noexcept {
  if(sealed||!count||count>N)return false;
  for(unsigned i=0;i<count;++i){
   if(!valid(rows[i]))return false;
   for(unsigned j=0;j<i;++j)if(rows[i].address==rows[j].address)return false;
  }
  for(unsigned i=0;i<count;++i){
   unsigned j=i;while(j&&less(rows[i],rows[order[j-1]])){order[j]=order[j-1];--j;}order[j]=i;
  }
  sealed=true;return true;
 }
};
struct WITNESS {bool present=false,value=true;};
struct STAR {STATUS status=STATUS::HOLD; unsigned completed{};};
constexpr STAR booleanstar(const WITNESS (&w)[5]) noexcept {
 B::STEP s[5]{};for(unsigned i=0;i<5;++i)s[i]={B::OP::AND,w[i].value,w[i].present};
 const auto t=B::chain(true,s,5);
 // Missing evidence stays HOLD even if an earlier gate rejected.
 if(t.result.status!=B::STATUS::READY)return {STATUS::HOLD,t.completed};
 return {t.result.value?STATUS::READY:STATUS::REJECTED,t.completed};
}
struct QUERY {ROW key{};unsigned dimensions{};};
constexpr bool matches(ROW r,QUERY q) noexcept {
 if(q.dimensions<1||q.dimensions>5)return false;
 return r.person==q.key.person&&(q.dimensions<2||r.edge==q.key.edge)&&
 (q.dimensions<3||r.source==q.key.source)&&(q.dimensions<4||r.tick==q.key.tick)&&
 (q.dimensions<5||r.address==q.key.address);
}
constexpr QUERY phaeser1(ROW r) noexcept{return {r,1};}
constexpr QUERY phaeser2(ROW r) noexcept{return {r,2};}
constexpr QUERY phaeser3(ROW r) noexcept{return {r,3};}
constexpr QUERY phaeser4(ROW r) noexcept{return {r,4};}
constexpr QUERY phaeser5(ROW r) noexcept{return {r,5};}
struct RANGE {unsigned first{},last{};STATUS status=STATUS::HOLD;};
// Verified prefix search: O(log N + output) after verification; verification is O(N^2).
template<unsigned N> constexpr RANGE search(const INDEX<N>& x,QUERY q) noexcept {
 if(!x.verify()||q.dimensions<1||q.dimensions>5)return {};
 unsigned lo=0,hi=x.count;
 while(lo<hi){unsigned m=lo+(hi-lo)/2;if(less(x.rows[x.order[m]],q.key)){
  if(matches(x.rows[x.order[m]],q))hi=m;else lo=m+1;
 }else hi=m;}
 unsigned end=lo;while(end<x.count&&matches(x.rows[x.order[end]],q))++end;
 return {lo,end,STATUS::READY};
}
// QAESER 1: forward sorted position to original custody slot.
template<unsigned N> constexpr bool qaeser1(const INDEX<N>& x,unsigned sorted,unsigned& slot) noexcept {
 if(!x.verify()||sorted>=x.count)return false;slot=x.order[sorted];return true;
}
// QAESER 2: inverse custody slot to sorted position. No mutation.
template<unsigned N> constexpr bool qaeser2(const INDEX<N>& x,unsigned slot,unsigned& sorted) noexcept {
 if(!x.verify()||slot>=x.count)return false;
 for(unsigned i=0;i<x.count;++i)if(x.order[i]==slot){sorted=i;return true;}return false;
}
inline constexpr bool RELEASE_HOLD=true;
}
