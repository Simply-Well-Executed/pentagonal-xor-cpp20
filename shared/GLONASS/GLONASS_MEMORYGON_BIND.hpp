// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_MEMORYGON_FOUNDATION.hpp"
namespace GLONASS::MEMORYGON_BIND {
namespace F=MEMORYGON_FOUNDATION;
using U=F::U;
inline constexpr bool NATIVE_QUALIFIED=false,PROCESS_CAP_ENFORCED=false,RELEASE_HOLD=true;
struct TOKEN {U arena{},generation{},worker{},session{};unsigned bank{};};
struct LEASE {TOKEN binding{};U serial{},reader{};unsigned slot{};};
constexpr bool same(TOKEN a,TOKEN b) noexcept {
 return a.arena==b.arena&&a.generation==b.generation&&a.worker==b.worker&&a.session==b.session&&a.bank==b.bank;
}
// One serialized authority, one direct owner per bank and per worker.
// Logical identities only; caller authenticates sessions and actual thread binding.
template<unsigned N> class DIRECTORY {
 static_assert(N>=1&&N<=1024);
 struct READER {U serial{},reader{};};
 struct BANK {TOKEN id{};F::TOKEN charge{};U generation{},readers{};bool draining{};READER leases[64]{};};
 F::LEDGER<N> budget_{};
 BANK banks_[8]{};
 F::TOKEN overhead_{};
 U arena_{},main_{},serial_{};
 unsigned active_{};
 constexpr bool live(TOKEN t) const noexcept {
  return arena_&&t.bank<active_&&t.worker&&same(t,banks_[t.bank].id);
 }
public:
 constexpr DIRECTORY() noexcept=default;
 DIRECTORY(const DIRECTORY&)=delete;DIRECTORY& operator=(const DIRECTORY&)=delete;
 constexpr bool initialize(U arena,U main,unsigned count) noexcept {
  if(arena_||!arena||!main||!count||count>8)return false;
  // Ledger itself is already charged; reserve the remaining fixed object extent.
  if(!budget_.initialize(arena))return false;
  F::CHARGE c{};c.bytes[3]=sizeof(DIRECTORY)-sizeof(budget_);
  if(!budget_.reserve(main,c,overhead_)||!budget_.commit(overhead_))return false;
  arena_=arena;main_=main;active_=count;return true;
 }
 constexpr F::SNAPSHOT snapshot() const noexcept {return budget_.snapshot();}
 constexpr bool bind(unsigned bank,U worker,U session,const F::CHARGE& c,TOKEN& out) noexcept {
  if(!arena_||bank>=active_||!worker||worker==main_||!session)return false;
  auto& b=banks_[bank];
  if(b.id.worker||b.generation==~U{0})return false;
  for(unsigned i=0;i<active_;++i)if(banks_[i].id.worker==worker)return false;
  F::TOKEN charge{};
  if(!budget_.reserve(worker,c,charge))return false;
  // In this abstract model commitment represents a logical admission only.
  if(!budget_.commit(charge)){budget_.cancel(charge);return false;}
  ++b.generation;b.id={arena_,b.generation,worker,session,bank};b.charge=charge;
  out=b.id;return true;
 }
 constexpr bool direct(TOKEN t) const noexcept {return live(t)&&!banks_[t.bank].draining;}
 constexpr bool acquire(TOKEN t,U reader,LEASE& out) noexcept {
  if(!direct(t)||!reader||serial_==~U{0})return false;
  auto& b=banks_[t.bank];
  for(unsigned i=0;i<64;++i)if(!b.leases[i].serial){
   ++serial_;b.leases[i]={serial_,reader};++b.readers;out={t,serial_,reader,i};return true;
  }
  return false;
 }
 constexpr bool readable(LEASE l) const noexcept {
  if(!live(l.binding)||l.slot>=64||!l.serial||!l.reader)return false;
  const auto& r=banks_[l.binding.bank].leases[l.slot];
  return r.serial==l.serial&&r.reader==l.reader;
 }
 constexpr bool release_reader(LEASE l) noexcept {
  if(!readable(l))return false;
  auto& b=banks_[l.binding.bank];b.leases[l.slot]={};--b.readers;return true;
 }
 constexpr bool drain(TOKEN t) noexcept {
  if(!direct(t))return false;
  banks_[t.bank].draining=true;return true;
 }
 // Caller attests actual quiescence and backing release; no OS observation here.
 constexpr bool unbind(TOKEN t,bool quiescent,bool backing_released) noexcept {
  if(!live(t)||!quiescent||!backing_released)return false;
  auto& b=banks_[t.bank];
  if(!b.draining||b.readers||!budget_.release(b.charge))return false;
  const U g=b.generation;b={};b.generation=g;return true;
 }
 constexpr bool audit() const noexcept {
  if(!arena_||!budget_.audit())return false;
  for(unsigned i=0;i<active_;++i){
   const auto& b=banks_[i];U count=0;
   for(const auto& r:b.leases)if(r.serial){if(!r.reader||r.serial>serial_)return false;++count;}
   if(count!=b.readers)return false;
   if(!b.id.worker){if(count||b.draining)return false;continue;}
   if(!live(b.id)||b.id.bank!=i||b.id.generation!=b.generation||b.id.worker==main_)return false;
   for(unsigned j=0;j<i;++j)if(banks_[j].id.worker==b.id.worker)return false;
  }return true;
 }
};
constexpr bool regression() noexcept {
 DIRECTORY<10> d;TOKEN a{},b{},fresh{},sentinel{99,99,99,99,99};LEASE l{},m{};
 F::CHARGE c{{4096}};
 if(!d.initialize(7,1,8)||!d.audit())return false;
 const U base=d.snapshot().committed;
 if(d.bind(0,1,1,c,sentinel)||d.bind(8,2,1,c,sentinel)||
 !d.bind(0,2,1,c,a)||d.bind(0,3,1,c,sentinel)||d.bind(1,2,2,c,sentinel)||
 !d.bind(1,3,1,c,b)||sentinel.arena!=99||!d.acquire(a,3,l)||!d.acquire(a,3,m)||
 !d.drain(a)||d.direct(a)||d.acquire(a,4,m)||!d.readable(l)||
 d.unbind(a,true,true)||!d.release_reader(l)||d.release_reader(l)||
 !d.release_reader(m)||d.unbind(a,false,true)||d.unbind(a,true,false)||
 !d.unbind(a,true,true)||d.direct(a)||!d.bind(0,2,2,c,fresh)||
 fresh.generation!=a.generation+1||d.readable(l)||d.drain(a)||
 !d.drain(fresh)||!d.unbind(fresh,true,true)||!d.drain(b)||!d.unbind(b,true,true))return false;
 return d.audit()&&d.snapshot().committed==base&&d.snapshot().reserved==0;
}
static_assert(regression());
}
