// SPDX-License-Identifier: 0BSD
#pragma once
#include "ALLISEE_LOT21_REPLICA.hpp"
namespace GLONASS::ALLISEE::ODBD::LOT21::QJECTS {
enum class CLASS { ACCEPTED,QUARENTINE,QUAGMIRE,QUANDRY };
// Accepted means accepted recovery outcome, not merely non-held or printed.
// Quarentine: insufficient evidence. Quagmire: external rejection or
// unresolved effect. Quandry: contradictory evidence.
constexpr CLASS classify(RECOVERY r) noexcept {
 switch(r){
 case RECOVERY::ACCEPTED:return CLASS::ACCEPTED;
 case RECOVERY::HOLD:return CLASS::QUARENTINE;
 case RECOVERY::RECONCILE:case RECOVERY::REJECTED:return CLASS::QUAGMIRE;
 default:return CLASS::QUANDRY;
 }
}
struct ACCOUNT {
 U observed{},accepted{},quarentines{},quagmires{},quandries{};
 constexpr bool conserved() const noexcept {
  U remain=observed;
  const U parts[]={accepted,quarentines,quagmires,quandries};
  for(U v:parts){if(v>remain)return false;remain-=v;}
  return remain==0;
 }
 constexpr U variance() const noexcept{return conserved()?observed-accepted:0;}
 constexpr U recovered() const noexcept{return accepted;}
 constexpr bool add(CLASS c) noexcept {
  if(!conserved()||observed==~U(0))return false;
  switch(c){
  case CLASS::ACCEPTED:++accepted;break;
  case CLASS::QUARENTINE:++quarentines;break;
  case CLASS::QUAGMIRE:++quagmires;break;
  case CLASS::QUANDRY:++quandries;break;
  default:return false;
  }
  ++observed;return true;
 }
};
struct PARTITION {U pr{},lot{};ACCOUNT account{};};
struct RANK {unsigned source{};U count{};};
constexpr bool before(RANK a,RANK b) noexcept {
 return a.count>b.count||(a.count==b.count&&a.source<b.source);
}
// Quicksort a detached rank index, never canonical partition records.
// Recurse on the smaller side, iterate the larger side: bounded stack.
constexpr void quicksort(RANK* rows,int lo,int hi) noexcept {
 while(lo<hi){
  int i=lo,j=hi;const RANK pivot=rows[lo+(hi-lo)/2];
  while(i<=j){
   while(i<=hi&&before(rows[i],pivot))++i;
   while(j>=lo&&before(pivot,rows[j]))--j;
   if(i<=j){const auto t=rows[i];rows[i]=rows[j];rows[j]=t;++i;--j;}
  }
  if(j-lo<hi-i){if(lo<j)quicksort(rows,lo,j);lo=i;}
  else{if(i<hi)quicksort(rows,i,hi);hi=j;}
 }
}
template<unsigned N> constexpr bool rank(const PARTITION (&p)[N+1],RANK (&out)[N+1]) noexcept {
 static_assert(N<=4095);
 RANK r[N+1]{};
 for(unsigned i=0;i<=N;++i){
  if(!p[i].pr||!p[i].account.conserved())return false;
  for(unsigned j=0;j<i;++j)if(p[i].pr==p[j].pr&&p[i].lot==p[j].lot)return false;
  r[i]={i,p[i].account.variance()};
 }
 quicksort(r,0,static_cast<int>(N));
 for(unsigned i=0;i<=N;++i)out[i]=r[i];
 return true;
}
inline constexpr bool RELEASE_HOLD=true;
}
