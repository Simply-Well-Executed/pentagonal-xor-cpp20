// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_RADIANT_MEMORYGON.hpp"
namespace GLONASS::RADIANT::OCTAPLEX {
namespace M=MEMORYGON;
namespace F=M::F;
using U=M::U;
inline constexpr unsigned LANES=8;
// Lane zero is the conductor. The other seven are draw lanes.
// Logical lanes are not physical cores or native worker activation.
enum class Stage:unsigned {FREE,RESERVED,COMMITTED};
struct Ticket {U batch{},owner{};unsigned lane{};F::TOKEN token{};};
struct Entry {Ticket id{};Stage stage{};};
// Single externally serialized host authority. This adapter must be
// charged as disjoint host storage, before creation by the caller.
// Retain it until every ticket has been explicitly closed.
template<unsigned N> class Batch {
 F::LEDGER<N>& ledger_;
 U batch_{};
 Entry entry_[LANES]{};
 constexpr bool match(Ticket t,Stage s) const noexcept {
  if(!batch_||t.batch!=batch_||t.lane>=LANES)return false;
  const auto& e=entry_[t.lane];
  return e.stage==s&&e.id.owner==t.owner&&t.owner&&
   e.id.batch==t.batch&&e.id.lane==t.lane&&F::equal(e.id.token,t.token);
 }
public:
 constexpr Batch(F::LEDGER<N>& ledger,U batch) noexcept:ledger_(ledger),batch_(batch){}
 Batch(const Batch&)=delete;Batch& operator=(const Batch&)=delete;
 constexpr unsigned mask() const noexcept {
  unsigned m=0;for(unsigned k=0;k<LANES;++k)if(entry_[k].stage!=Stage::FREE)m|=1u<<k;
  return m;
 }
 constexpr bool reserve(unsigned lane,U owner,M::Footprint f,Ticket& out) noexcept {
  if(!batch_||lane>=LANES||!owner||entry_[lane].stage!=Stage::FREE)return false;
  for(const auto& e:entry_)if(e.stage!=Stage::FREE&&e.id.owner==owner)return false;
  F::TOKEN t{};if(!M::reserve(ledger_,owner,f,t))return false;
  Ticket id{batch_,owner,lane,t};entry_[lane]={id,Stage::RESERVED};out=id;return true;
 }
 // Supplied lifecycle receipts are caller assertions, not measured backing.
 constexpr bool commit(Ticket t,bool allocation_complete) noexcept {
  if(!allocation_complete||!match(t,Stage::RESERVED)||!ledger_.commit(t.token))return false;
  entry_[t.lane].stage=Stage::COMMITTED;return true;
 }
 constexpr bool cancel(Ticket t,bool cleanup_complete) noexcept {
  if(!cleanup_complete||!match(t,Stage::RESERVED)||!ledger_.cancel(t.token))return false;
  entry_[t.lane]={};return true;
 }
 constexpr bool release(Ticket t,bool joined,bool backing_destroyed) noexcept {
  if(!joined||!backing_destroyed||!match(t,Stage::COMMITTED)||!ledger_.release(t.token))return false;
  entry_[t.lane]={};return true;
 }
};
// Existing guarded native dispatcher remains unchanged. The adapter never
// starts threads, sets affinity, frees backing or publishes results.
inline constexpr bool NATIVE_QUALIFIED=false,PHYSICAL_CORE_VERIFIED=false,
 PARALLEL_DISPATCH_QUALIFIED=false,PROCESS_CAP_ENFORCED=false,
 PUBLICATION_AUTHORIZED=false,RELEASE_HOLD=true;
}
