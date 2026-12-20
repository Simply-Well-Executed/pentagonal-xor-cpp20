// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_UNICORN_POINTERS.hpp"
namespace GLONASS::UNICORN::POINTERS_MEMORYGON {
namespace H=HAODA;
namespace M=H::MEMORYGON;
using U=H::U;
struct TOKEN {U arena{},owner{},generation{};unsigned slot{};};
struct LEASE {TOKEN token{};unsigned consumer{};U serial{};};
constexpr bool same(TOKEN a,TOKEN b) noexcept {
 return a.arena==b.arena&&a.owner==b.owner&&a.generation==b.generation&&a.slot==b.slot;
}
// Private owned backing; no caller array binding, no copy/move, no escaped
// pointer. All groups use this same owner under external serialization.
// Arena IDs must be unique across retained token lifetimes.
template<unsigned N> class OWNER {
 static_assert(N>=1&&U(N)<=POINTERS::CAP/POINTERS::PAGE_BYTES);
 struct META {
  U owner{},generation{},readers{},serial[64]{};
  H::ID id{};M::STATE state{};
 };
 H::PAGE pages_[N]{};
 META meta_[N]{};
 U arena_{},serial_{},overhead_{};
 constexpr bool match(TOKEN t) const noexcept {
  if(!arena_||t.arena!=arena_||!t.owner||!t.generation||t.slot>=N)return false;
  const auto& m=meta_[t.slot];
  return m.owner==t.owner&&m.generation==t.generation&&m.state!=M::STATE::EMPTY;
 }
 constexpr void clear(unsigned i) noexcept {
  U g=meta_[i].generation;*(pages_+i)={};meta_[i]={};meta_[i].generation=g;
 }
public:
 constexpr OWNER() noexcept=default;
 OWNER(const OWNER&)=delete;OWNER& operator=(const OWNER&)=delete;
 constexpr bool initialize(U id,U overhead) noexcept {
  if(arena_||!id||sizeof(OWNER)>POINTERS::CAP||overhead>POINTERS::CAP-sizeof(OWNER))return false;
  arena_=id;overhead_=overhead;return true;
 }
 constexpr U accounted_bytes() const noexcept {return arena_?sizeof(OWNER)+overhead_:0;}
 constexpr bool reserve(U owner,TOKEN& out) noexcept {
  if(!arena_||!owner)return false;
  for(unsigned i=0;i<N;++i){
   auto& m=meta_[i];if(m.state!=M::STATE::EMPTY||m.generation==~U{0})continue;
   ++m.generation;m.owner=owner;m.state=M::STATE::RESERVED;
   out={arena_,owner,m.generation,i};return true;
  }
  return false;
 }
 constexpr bool publish(TOKEN t,H::ID id,const H::PAGE& p) noexcept {
  if(!match(t)||!id.route||!id.revision||meta_[t.slot].state!=M::STATE::RESERVED)return false;
  *(pages_+t.slot)=p;auto& m=meta_[t.slot];m.id=id;m.state=M::STATE::PUBLISHED;return true;
 }
 constexpr bool acquire(TOKEN t,unsigned consumer,LEASE& out) noexcept {
  if(!match(t)||consumer>=64||serial_==~U{0})return false;
  auto& m=meta_[t.slot];U bit=U{1}<<consumer;
  if(m.state!=M::STATE::PUBLISHED||(m.readers&bit))return false;
  m.readers|=bit;m.serial[consumer]=++serial_;out={t,consumer,serial_};return true;
 }
 constexpr bool owns(LEASE l) const noexcept {
  if(!match(l.token)||l.consumer>=64||!l.serial)return false;
  const auto& m=meta_[l.token.slot];
  return (m.state==M::STATE::PUBLISHED||m.state==M::STATE::RETIRED)&&
   (m.readers&(U{1}<<l.consumer))&&m.serial[l.consumer]==l.serial;
 }
 constexpr bool read(LEASE l,H::ID expected,H::PAGE& out) const noexcept {
  if(!owns(l)||!H::same(meta_[l.token.slot].id,expected))return false;
  out=*(pages_+l.token.slot);return true;
 }
 constexpr bool release(LEASE l) noexcept {
  if(!owns(l))return false;
  meta_[l.token.slot].readers&=~(U{1}<<l.consumer);return true;
 }
 constexpr bool retire(TOKEN t) noexcept {
  if(!match(t)||meta_[t.slot].state!=M::STATE::PUBLISHED)return false;
  meta_[t.slot].state=M::STATE::RETIRED;return true;
 }
 constexpr bool recycle(TOKEN t) noexcept {
  if(!match(t)||meta_[t.slot].state!=M::STATE::RETIRED||meta_[t.slot].readers)return false;
  clear(t.slot);return true;
 }
 constexpr bool cancel(TOKEN t) noexcept {
  if(!match(t)||meta_[t.slot].state!=M::STATE::RESERVED)return false;
  clear(t.slot);return true;
 }
};
// IDs are logical custody labels, not security credentials. This candidate
// bounds one owner object, not process memory. Existing RING uses its own pool.
constexpr bool regression() noexcept {
 OWNER<2> a;TOKEN x{},y{},z{};LEASE l{},m{};H::PAGE p{},out{};p.word[511]=42;
 if(a.initialize(1,POINTERS::CAP)||!a.initialize(1,4096)||a.initialize(2,0)||
 !a.reserve(7,x)||!a.reserve(8,y)||a.reserve(7,z)||!a.publish(x,{1,2},p)||
 !a.acquire(x,0,l)||!a.acquire(x,1,m)||!a.retire(x)||a.recycle(x)||
 !a.read(l,{1,2},out)||!H::equal(p,out)||!a.release(l)||a.release(l)||a.recycle(x)||
 !a.release(m)||!a.recycle(x)||!a.reserve(8,z)||same(x,z)||a.publish(x,{1,3},p))return false;
 auto forged=z;forged.owner=7;
 return !a.cancel(forged)&&a.cancel(z)&&a.cancel(y)&&a.accounted_bytes()<=POINTERS::CAP;
}
static_assert(regression());
inline constexpr bool NATIVE_QUALIFIED=false,PROCESS_CAP_ENFORCED=false,RELEASE_HOLD=true;
}
