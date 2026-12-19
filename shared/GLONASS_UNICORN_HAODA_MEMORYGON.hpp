// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_UNICORN_HAODA_TORNRADAM.hpp"
namespace GLONASS::UNICORN::HAODA::MEMORYGON {
enum class STATE {EMPTY,RESERVED,PUBLISHED,RETIRED};
struct TOKEN {U pool{},generation{};unsigned slot{};};
struct LEASE {TOKEN token{};unsigned consumer{};U serial{};};
inline constexpr U CAP=4294967296ULL;
template<unsigned N> class POOL {
 static_assert(N>=1&&N<=64);
 struct SLOT {PAGE page{};ID id{};U generation{},serial[64]{};U readers{};STATE state{};};
 static_assert(sizeof(SLOT)*U(N)<=CAP);
 SLOT slots_[N]{};U pool_{},serial_{};
 constexpr bool match(TOKEN t) const noexcept {
  return pool_&&t.pool==pool_&&t.slot<N&&t.generation&&slots_[t.slot].generation==t.generation;
 }
public:
 explicit constexpr POOL(U id) noexcept:pool_(id){}
 POOL(const POOL&)=delete;POOL& operator=(const POOL&)=delete;
 // External serialized access required. Pool ID must be unique for its lifetime.
 static constexpr U storage_bytes() noexcept{return sizeof(POOL);}
 constexpr bool reserve(TOKEN& out) noexcept {
  if(!pool_)return false;
  for(unsigned i=0;i<N;++i){auto& s=slots_[i];
   if(s.state==STATE::EMPTY&&s.generation!=~U{0}){
    ++s.generation;s.state=STATE::RESERVED;out={pool_,s.generation,i};return true;
   }
  }return false;
 }
 constexpr bool publish(TOKEN t,ID id,const PAGE& p) noexcept {
  if(!match(t)||!id.route||!id.revision||slots_[t.slot].state!=STATE::RESERVED)return false;
  auto& s=slots_[t.slot];s.page=p;s.id=id;s.state=STATE::PUBLISHED;return true;
 }
 constexpr bool acquire(TOKEN t,unsigned consumer,LEASE& out) noexcept {
  if(!match(t)||consumer>=64||serial_==~U{0})return false;
  auto& s=slots_[t.slot];U bit=U{1}<<consumer;
  if(s.state!=STATE::PUBLISHED||(s.readers&bit))return false;
  s.readers|=bit;s.serial[consumer]=++serial_;out={t,consumer,serial_};return true;
 }
 constexpr bool owns(LEASE l) const noexcept {
  if(!match(l.token)||l.consumer>=64||!l.serial)return false;
  const auto& s=slots_[l.token.slot];
  return (s.state==STATE::PUBLISHED||s.state==STATE::RETIRED)&&
   (s.readers&(U{1}<<l.consumer))&&s.serial[l.consumer]==l.serial;
 }
 constexpr bool read(LEASE l,ID expected,PAGE& out) const noexcept {
  if(!owns(l)||!same(slots_[l.token.slot].id,expected))return false;
  out=slots_[l.token.slot].page;return true;
 }
 constexpr bool release(LEASE l) noexcept {
  if(!owns(l))return false;
  auto& s=slots_[l.token.slot];s.readers&=~(U{1}<<l.consumer);return true;
 }
 constexpr bool retire(TOKEN t) noexcept {
  if(!match(t)||slots_[t.slot].state!=STATE::PUBLISHED)return false;
  slots_[t.slot].state=STATE::RETIRED;return true;
 }
 constexpr bool recycle(TOKEN t) noexcept {
  if(!match(t))return false;
  auto& s=slots_[t.slot];if(s.state!=STATE::RETIRED||s.readers)return false;
  s.page={};s.id={};s.state=STATE::EMPTY;return true;
 }
 constexpr bool cancel(TOKEN t) noexcept {
  if(!match(t)||slots_[t.slot].state!=STATE::RESERVED)return false;
  slots_[t.slot].state=STATE::EMPTY;return true;
 }
};
constexpr bool regression() noexcept {
 POOL<1> p(7);TOKEN t{},next{};LEASE a{},b{},c{};PAGE x{},y{};x.word[511]=9;
 if(!p.reserve(t)||p.reserve(next)||!p.publish(t,{1,2},x)||
 !p.acquire(t,0,a)||!p.acquire(t,1,b)||!p.release(a)||!p.acquire(t,0,c)||p.release(a))return false;
 if(!p.retire(t)||p.acquire(t,2,a)||p.recycle(t)||!p.read(b,{1,2},y)||!equal(x,y))return false;
 if(!p.release(b)||p.recycle(t)||!p.release(c)||!p.recycle(t)||!p.reserve(next))return false;
 return next.generation!=t.generation&&!p.publish(t,{1,3},x)&&p.cancel(next);
}
static_assert(regression());
inline constexpr bool NATIVE_QUALIFIED=false,CONCURRENT_ACCESS_VERIFIED=false,DURABLE=false,RELEASE_HOLD=true;
}
