// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_MEMORYGON_ORIGIN.hpp"
namespace GLONASS::MEMORYGON_FOUNDATION {
namespace O=MEMORYGON_ORIGIN;
using U=O::U;
inline constexpr U CAP=O::BANK;
inline constexpr bool NATIVE_QUALIFIED=false,PROCESS_CAP_ENFORCED=false,RELEASE_HOLD=true;
// Serialized reference state machine. One externally serialized authority.
// No OS allocation or synchronization; tokens are identities, not credentials.
// All category byte charges must be disjoint; caller proves actual extents.
enum class KIND:unsigned {PAYLOAD,METADATA,STAGING,HOST,IPC,SCRATCH,RESTART};
enum class STATE:unsigned {FREE,RESERVED,COMMITTED};
struct CHARGE {U bytes[7]{};};
struct TOKEN {U authority{},serial{},owner{};unsigned slot{};};
struct ENTRY {TOKEN id{};CHARGE charge{};U total{};STATE state{};};
struct SNAPSHOT {U committed{},reserved{},free{};};
constexpr bool sum(const CHARGE& c,U& out) noexcept {
 U s=0;for(U x:c.bytes){if(x>CAP-s)return false;s+=x;}out=s;return true;
}
constexpr bool equal(TOKEN a,TOKEN b) noexcept {
 return a.authority==b.authority&&a.serial==b.serial&&a.owner==b.owner&&a.slot==b.slot;
}
template<unsigned N> class LEDGER {
 static_assert(N>0&&N<=1024);
 ENTRY slots_[N]{};
 U authority_{},serial_{},u_{},r_{};
 constexpr bool match(TOKEN t,STATE state) const noexcept {
  return authority_&&t.authority==authority_&&t.slot<N&&t.serial&&t.owner&&
   slots_[t.slot].state==state&&equal(slots_[t.slot].id,t);
 }
public:
 constexpr LEDGER() noexcept=default;
 LEDGER(const LEDGER&)=delete;LEDGER& operator=(const LEDGER&)=delete;
 // Authority ID must never be reused across simultaneously live or restarted ledgers.
 // Include ledger storage in HOST; external backing overhead remains caller supplied.
 constexpr bool initialize(U authority) noexcept {
  if(authority_||!authority||sizeof(LEDGER)>CAP)return false;
  authority_=authority;u_=sizeof(LEDGER);return true;
 }
 constexpr SNAPSHOT snapshot() const noexcept {
  return authority_?SNAPSHOT{u_,r_,CAP-u_-r_}:SNAPSHOT{};
 }
 constexpr bool reserve(U owner,const CHARGE& c,TOKEN& out) noexcept {
  U d{};if(!authority_||!owner||serial_==~U{0}||!sum(c,d)||!d||
    d>CAP-u_-r_)return false;
  for(unsigned i=0;i<N;++i)if(slots_[i].state==STATE::FREE){
   TOKEN t{authority_,serial_+1,owner,i};
   slots_[i]={t,c,d,STATE::RESERVED};++serial_;r_+=d;out=t;return true;
  }
  return false;
 }
 constexpr bool commit(TOKEN t) noexcept {
  if(!match(t,STATE::RESERVED))return false;
  auto& e=slots_[t.slot];r_-=e.total;u_+=e.total;e.state=STATE::COMMITTED;return true;
 }
 constexpr bool cancel(TOKEN t) noexcept {
  if(!match(t,STATE::RESERVED))return false;
  auto& e=slots_[t.slot];r_-=e.total;e={};return true;
 }
 constexpr bool release(TOKEN t) noexcept {
  if(!match(t,STATE::COMMITTED))return false;
  auto& e=slots_[t.slot];u_-=e.total;e={};return true;
 }
 constexpr bool audit() const noexcept {
  if(!authority_)return false;
  U u=sizeof(LEDGER),r=0;
  for(unsigned i=0;i<N;++i){
   const auto& e=slots_[i];if(e.state==STATE::FREE)continue;
   U d{};if(!e.id.owner||!e.id.serial||e.id.serial>serial_||
    e.id.authority!=authority_||e.id.slot!=i||!sum(e.charge,d)||!d||d!=e.total)return false;
   if(e.state==STATE::COMMITTED){if(d>CAP-u)return false;u+=d;}
   else if(e.state==STATE::RESERVED){if(d>CAP-r)return false;r+=d;}
   else return false;
   for(unsigned j=0;j<i;++j)if(slots_[j].state!=STATE::FREE&&slots_[j].id.serial==e.id.serial)return false;
  }return u==u_&&r==r_&&r<=CAP-u;
 }
};
constexpr bool regression() noexcept {
 LEDGER<4> l;TOKEN a{},b{},c{},sentinel{99,99,99,99};
 if(l.reserve(1,{{1}},a)||!l.initialize(1)||l.initialize(2)||!l.audit())return false;
 const U base=l.snapshot().committed;
 if(!l.reserve(1,{{CAP-base}},a)||l.snapshot().free||
    l.reserve(2,{{1}},sentinel)||sentinel.authority!=99||!l.commit(a)||
    l.commit(a)||l.cancel(a)||!l.audit()||l.snapshot().committed!=CAP||
    !l.release(a)||l.release(a)||l.snapshot().committed!=base)return false;
 if(l.reserve(1,{{CAP-base+1}},sentinel)||l.reserve(1,{{~U{0},1}},sentinel)||
    l.reserve(1,{},sentinel)||l.reserve(0,{{1}},sentinel))return false;
 // Host includes the existing ledger; total committed exactly 3 GiB.
 if(!l.reserve(1,{{3*O::GIB-base}},a)||!l.commit(a)||
    !l.reserve(2,{{768*O::MIB}},b)||l.reserve(3,{{768*O::MIB}},sentinel)||
    l.release(b)||!l.cancel(b)||l.cancel(b)||!l.reserve(3,{{768*O::MIB}},c)||
    l.commit(b)||l.commit({c.authority,c.serial,2,c.slot})||
    !l.commit(c)||!l.audit()||!l.release(c)||!l.release(a))return false;
 if(!l.reserve(1,{{1,2,3,4,5,6,7}},a)||l.snapshot().reserved!=28||
    !l.cancel(a)||!l.audit())return false;
 return l.snapshot().committed==base&&l.snapshot().reserved==0;
}
static_assert(regression());
}
