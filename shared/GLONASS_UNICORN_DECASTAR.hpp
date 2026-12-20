// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_UNICORN_PENTIBIT_FRAME.hpp"
#include "GLONASS_UNICORN_NOVETRAINBONED.hpp"
#include "GLONASS_MEMORYGON_ORIGIN.hpp"
namespace GLONASS::UNICORN::DECASTAR {
namespace F=PENTIBIT_FRAME;
namespace N=NOVETRAINBONED;
namespace O=::GLONASS::MEMORYGON_ORIGIN;
using U=F::U;
enum class GATE:unsigned {INTEGRITY=0,AUTHENTICATION=1,REPLAY=2,CAPACITY=3,RECONSTRUCTION=4};
enum class STATE:unsigned char {UNKNOWN=0,REJECTED=1,ACCEPTED=2};
struct CLAIM {GATE gate{};F::ID id{};U transaction{},witness{};STATE state{};};
struct REPORT {N::YINYANG stars{};unsigned rejected{};};
// Local evidence reconciliation only. Witness labels and transaction IDs
// must come from trusted external custody, not from the incoming frame.
// This contract cannot authenticate a claim, reserve memory or publish.
constexpr bool reconcile(F::ID id,U transaction,const CLAIM (&claims)[5],REPORT& out) noexcept {
 if(!F::valid(id)||!transaction)return false;
 REPORT r{};r.stars={0,0,0};
 for(unsigned i=0;i<5;++i){
  const auto& c=claims[i];
  if(static_cast<unsigned>(c.gate)!=i||!F::same(c.id,id)||c.transaction!=transaction||
     static_cast<unsigned>(c.state)>2)return false;
  if(c.state==STATE::UNKNOWN){if(c.witness)return false;continue;}
  if(!c.witness)return false;
  for(unsigned j=0;j<i;++j)if(claims[j].witness==c.witness)return false;
  unsigned bit=1U<<i;
  r.stars.observed|=bit|(bit<<5);
  // YANG records gate outcome; YIN records presence of a distinct receipt.
  r.stars.YIN|=bit;
  if(c.state==STATE::ACCEPTED)r.stars.YANG|=bit;
  else r.rejected|=bit;
 }
 out=r;return true;
}
// CORE is logical eligibility only, never permission to publish.
constexpr bool eligible(const REPORT& r) noexcept {
 return !r.rejected&&N::CORE(r.stars);
}
// Exact local capacity snapshot, not a reservation. All quantities disjoint;
// caller includes frame buffer, decode scratch, metadata and host costs.
constexpr bool capacity(O::BUDGET b,U& total) noexcept {return O::accounted(1,b,total);}
constexpr bool regression() noexcept {
 F::ID id{1,2,9,1,2,3};CLAIM c[5]{};
 for(unsigned i=0;i<5;++i)c[i]={static_cast<GATE>(i),id,7,i+1,STATE::ACCEPTED};
 REPORT r{};
 if(!reconcile(id,7,c,r)||!eligible(r))return false;
 for(unsigned i=0;i<5;++i){
  auto saved=c[i];c[i].state=STATE::UNKNOWN;c[i].witness=0;
  if(!reconcile(id,7,c,r)||eligible(r)||r.rejected)return false;
  c[i]=saved;c[i].state=STATE::REJECTED;
  if(!reconcile(id,7,c,r)||eligible(r)||r.rejected!=(1U<<i))return false;
  c[i]=saved;
 }
 if(!reconcile(id,7,c,r)||!eligible(r))return false;
 c[1].witness=c[0].witness;
 if(reconcile(id,7,c,r)||!eligible(r))return false;
 c[1].witness=2;c[1].id.session++;
 if(reconcile(id,7,c,r))return false;
 c[1].id=id;c[1].transaction=8;
 if(reconcile(id,7,c,r))return false;
 c[1].transaction=7;c[1].gate=GATE::REPLAY;
 if(reconcile(id,7,c,r))return false;
 U total=0;
 return capacity({O::BANK-8192,0,8192,0},total)&&total==O::BANK&&
 !capacity({O::BANK,0,1,0},total)&&total==O::BANK;
}
static_assert(regression());
inline constexpr bool NATIVE_QUALIFIED=false,AUTHENTICATED=false,
 REPLAY_ENFORCED=false,PROCESS_CAP_ENFORCED=false,RELEASE_HOLD=true;
}
