// SPDX-License-Identifier: 0BSD
#pragma once
#include "PARTITION.hpp"
#include "BOOLEANSTAR.hpp"
namespace GLONASS::PARTITION::N_PLUS_ONE {
namespace B=::swe::geometry::booleanstar;
using U=::GLONASS::PARTITION::U;
template<unsigned N> struct MAP {
 static_assert(N<=4095);
 U extent{};
 RANGE part[N+1]{};
};
template<unsigned N> constexpr bool valid(const MAP<N>& m) noexcept {
 U cursor=0;
 for(unsigned i=0;i<=N;++i){
  if(m.part[i].begin!=cursor||m.part[i].length>m.extent-cursor)return false;
  cursor+=m.part[i].length;
 }
 return cursor==m.extent;
}
template<unsigned N> constexpr bool build(const U (&lengths)[N+1],MAP<N>& out) noexcept {
 MAP<N> m{};
 for(unsigned i=0;i<=N;++i){
  if(lengths[i]>~U(0)-m.extent)return false;
  m.part[i]={m.extent,lengths[i]};m.extent+=lengths[i];
 }
 out=m;return true;
}
template<unsigned N> constexpr bool route(const MAP<N>& m,U index,ADDRESS& out) noexcept {
 if(!valid(m)||index>=m.extent)return false;
 for(unsigned i=0;i<=N;++i)if(index>=m.part[i].begin&&index-m.part[i].begin<m.part[i].length){
  out={i,index-m.part[i].begin};return true;}
 return false;
}
template<unsigned N> constexpr bool restore(const MAP<N>& m,ADDRESS a,U& out) noexcept {
 if(!valid(m)||a.part>N||a.local>=m.part[a.part].length)return false;
 out=m.part[a.part].begin+a.local;return true;
}
// Scope is a historical PR plus a local LOT or expedition key.
// A partition is custody, never evidence of implementation or qualification.
enum class STATE { OPEN,PARTIAL,HOLD,VERIFIED };
struct RECORD {U pr{},lot{};STATE state=STATE::OPEN;U receipt{};};
constexpr bool valid(RECORD r) noexcept {
 return r.pr&&unsigned(r.state)<=unsigned(STATE::VERIFIED)&&
 (r.state!=STATE::VERIFIED||r.receipt);
}
template<unsigned N> constexpr bool roster(const RECORD (&r)[N+1]) noexcept {
 for(unsigned i=0;i<=N;++i){
  if(!valid(r[i]))return false;
  for(unsigned j=0;j<i;++j)if(r[i].pr==r[j].pr&&r[i].lot==r[j].lot)return false;
 }
 return true;
}
// All partitions must have independent qualification evidence; aggregation
// never promotes OPEN/PARTIAL/HOLD to VERIFIED. Receipt IDs are references,
// not authenticated test results. No merge permission is implied.
template<unsigned N> constexpr B::RESULT qualification(const RECORD (&r)[N+1]) noexcept {
 if(!roster<N>(r))return {B::STATUS::INVALID,false};
 for(unsigned i=0;i<=N;++i)if(r[i].state!=STATE::VERIFIED)return {B::STATUS::HOLD,false};
 return B::evaluate(B::OP::AND,true,true);
}
inline constexpr bool RELEASE_HOLD=true;
}
