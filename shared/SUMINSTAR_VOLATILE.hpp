// SPDX-License-Identifier: 0BSD
#pragma once
#include "SUMINSTAR_REGULAR.hpp"
#include "GLONASS_PIPELINE_LOT16.hpp"
namespace GLONASS::SUMINSTAR::VOLATILE {
namespace R=::GLONASS::SUMINSTAR::REGULAR;
namespace F=::GLONASS::PIPELINE::LOT16;
namespace D=::SWE::DONBASS;
// Single-owner RAM only; no C++ volatile qualifier, atomics or durability claim.
enum class STATUS { HOLD, READY, FULL, STALE, INVALID };
struct HANDLE {unsigned slot{};U generation{};};
struct EVENT {U tick{};unsigned symbol{};};
template<unsigned N> class MEMORY {
 static_assert(N>0&&N<=36);
 struct CELL {
  ROW row{};U generation{};bool active=false;
  R::INSPO::SET state{};U last_tick{};bool started=false;unsigned last_symbol{};
 };
 CELL cells[N]{};
 R::INSPO::PLAN plan{};
 bool configured=false;
 // Stable, noncopyable Vec9a witness per slot, independent of row custody.
 D::SLOT vectors[N]{};
 D::CascadeContext clock{};
public:
 constexpr MEMORY() noexcept=default;
 MEMORY(const MEMORY&)=delete;MEMORY& operator=(const MEMORY&)=delete;
 constexpr bool configure(const R::MACHINE& m) noexcept {
  if(configured||!plan.configure(m))return false;
  configured=true;return true;
 }
 constexpr bool live(HANDLE h) const noexcept {
  return h.slot<N&&cells[h.slot].active&&cells[h.slot].generation==h.generation;
 }
 constexpr STATUS admit(const ROW& row,F::POINT point,HANDLE& out) noexcept {
  if(!configured)return STATUS::HOLD;
  if(!::GLONASS::SUMINSTAR::valid(row)||!F::BOUNDED(point))return STATUS::INVALID;
  for(unsigned i=0;i<N;++i)if(cells[i].active&&cells[i].row.core.address==row.core.address)return STATUS::INVALID;
  for(unsigned i=0;i<N;++i){
   auto& c=cells[i];if(c.active||c.generation==~U{0})continue;
   auto& v=vectors[i];
   // Explicit release of derived witness only; canonical source stays external.
   v.value={};v.occupied=false;
   if(!D::COSMICIK(&clock,v,nullptr,double(point.z),double(point.x),double(point.y)))return STATUS::HOLD;
   ++c.generation;c.row=row;c.active=true;c.state=plan.seed();c.last_tick=0;c.started=false;c.last_symbol=0;
   out={i,c.generation};return STATUS::READY;
  }
  return STATUS::FULL;
 }
 constexpr STATUS read(HANDLE h,ROW& out) const noexcept {
  if(!live(h))return STATUS::STALE;out=cells[h.slot].row;return STATUS::READY;
 }
 constexpr STATUS witness(HANDLE h,F::POINT& out,U& q,U& zq) const noexcept {
  if(!live(h))return STATUS::STALE;
  const auto& v=vectors[h.slot].value.base;
  if(v.B!=&v)return STATUS::HOLD;
  // Original point is integral, bounded and exactly represented by COSMICIK
  // with no hypothetical input; do not use inverse-square display values.
  out={static_cast<long long>(v.x),static_cast<long long>(v.y),static_cast<long long>(v.z)};
  q=v.Q;zq=v.zQ;return STATUS::READY;
 }
 constexpr STATUS push(HANDLE h,EVENT e,R::RESULT& result) noexcept {
  if(!live(h))return STATUS::STALE;
  auto& c=cells[h.slot];
  if(e.symbol>=16||(c.started&&e.tick<=c.last_tick)||e.tick<c.row.core.tick)return STATUS::INVALID;
  R::INSPO::SET next{};
  if(!plan.advance(c.state,R::INSPO::SYMBOL(e.symbol),next))return STATUS::HOLD;
  c.state=next;c.started=true;c.last_tick=e.tick;c.last_symbol=e.symbol;
  result=plan.result(next);
  return STATUS::READY;
 }

 // Nine-lane atomic-at-interface batch, single owner only. Reject duplicates
 // and all invalid inputs before publishing any state or output.
 constexpr STATUS push9(const HANDLE (&h)[9],const EVENT (&e)[9],R::RESULT (&out)[9]) noexcept {
  R::INSPO::VEC9A next{};
  for(unsigned i=0;i<9;++i){
   if(!live(h[i]))return STATUS::STALE;
   for(unsigned j=0;j<i;++j)if(h[i].slot==h[j].slot)return STATUS::INVALID;
   const auto& c=cells[h[i].slot];
   if(e[i].symbol>=16||(c.started&&e[i].tick<=c.last_tick)||e[i].tick<c.row.core.tick)return STATUS::INVALID;
   if(!plan.advance(c.state,R::INSPO::SYMBOL(e[i].symbol),next.lane[i]))return STATUS::HOLD;
  }
  for(unsigned i=0;i<9;++i){
   auto& c=cells[h[i].slot];c.state=next.lane[i];c.started=true;c.last_tick=e[i].tick;c.last_symbol=e[i].symbol;
   out[i]=plan.result(c.state);
  }
  return STATUS::READY;
 }
 // Read-only current event state. No input consumed; no timestamp advanced.
 // An admitted record with no observations is explicitly HOLD.
 constexpr STATUS observe(HANDLE h,ROW& row,R::RESULT& result,U& tick,bool& observed) const noexcept {
  if(!live(h))return STATUS::STALE;
  const auto& c=cells[h.slot];
  row=c.row;observed=c.started;tick=c.started?c.last_tick:0;
  result=c.started?plan.result(c.state):R::RESULT::HOLD;
  return STATUS::READY;
 }
 constexpr STATUS release(HANDLE h) noexcept {
  if(!live(h))return STATUS::STALE;
  cells[h.slot].active=false;vectors[h.slot].value.base.expire_glints();
  return STATUS::READY;
 }
 // FAMILY and FRIENDS are explicit typed relationship queries, not inferred
 // from adjacency, a common vector, or common source.
 enum class RELATION { FAMILY, FRIEND };
 struct LINK {unsigned from{},to{},source{};RELATION kind{};};
 constexpr bool cross_reference(HANDLE a,HANDLE b,const LINK& link) const noexcept {
  if(!live(a)||!live(b)||!link.source||
     (link.kind!=RELATION::FAMILY&&link.kind!=RELATION::FRIEND))return false;
  return link.from!=link.to&&cells[a.slot].row.core.person==link.from&&
   cells[b.slot].row.core.person==link.to;
 }
};
inline constexpr bool RELEASE_HOLD=true;
}
