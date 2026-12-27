/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "ARRI_DIRECTORY_R21.hpp"
// Offline metadata and evidence qualification, not a network stack.
namespace SWE::ARRI_EVENT_HORIZON_R22 {
namespace D=ARRI_DIRECTORY_R21;
namespace R=D::R;
using U=D::U;using Result=D::Result;
struct Field {bool present{};unsigned value{};};
struct Policy {Field service_pcp{},customer_pcp{},dscp{},sgt{};};
struct Vector {D::Tags tags{};Policy policy{};};
inline constexpr U profile_count=9ULL*9*65*65537;
inline constexpr U vector_count=static_cast<U>(D::space)*profile_count;
constexpr bool encode(Field f,unsigned max,U& out) noexcept {
 if(f.present?f.value>max:f.value!=0)return false;
 out=f.present?static_cast<U>(f.value)+1:0;return true;
}
constexpr Field field(U code) noexcept {
 return code?Field{true,static_cast<unsigned>(code-1)}:Field{};
}
// PCP is part of its own VLAN tag; a missing tag cannot carry PCP.
// DSCP and SGT remain independent optional metadata, not authorization.
constexpr bool encode(const Vector& v,U& out) noexcept {
 unsigned tags{};U a{},b{},c{},d{};
 if(!D::encode(v.tags,tags)||
 (v.tags.service.presence==D::Presence::ABSENT&&v.policy.service_pcp.present)||
 (v.tags.customer.presence==D::Presence::ABSENT&&v.policy.customer_pcp.present)||
 !encode(v.policy.service_pcp,7,a)||!encode(v.policy.customer_pcp,7,b)||
 !encode(v.policy.dscp,63,c)||!encode(v.policy.sgt,65535,d))return false;
 const U z=((a*9+b)*65+c)*65537+d;
 out=static_cast<U>(tags)*profile_count+z;return true;
}
constexpr bool decode(U code,Vector& out) noexcept {
 if(code>=vector_count)return false;
 Vector z{};
 if(!D::decode(static_cast<unsigned>(code/profile_count),z.tags))return false;
 U p=code%profile_count;
 z.policy.sgt=field(p%65537);p/=65537;
 z.policy.dscp=field(p%65);p/=65;
 z.policy.customer_pcp=field(p%9);p/=9;
 z.policy.service_pcp=field(p);
 U round{};if(!encode(z,round)||round!=code)return false;
 out=z;return true;
}
enum Check:unsigned {
 IDENTITY=1u<<0,MANAGEMENT=1u<<1,ACCESS=1u<<2,ACCOUNT=1u<<3,
 SECURE_CHANNEL=1u<<4,INTERFACE=1u<<5,ROUTE=1u<<6,
 TRANSLATION=1u<<7,PERSISTENCE=1u<<8,VERIFICATION=1u<<9
};
inline constexpr unsigned all_checks=(1u<<10)-1;
inline constexpr unsigned core=all_checks&~(ROUTE|TRANSLATION);
// Declared inclusive evidence window, on a caller-defined common clock.
// No clock reads, authentication, or evidence fabrication.
struct Horizon {U source{},scope{},epoch{},clock{},begin{},end{};};
struct Witness {
 unsigned requested{};U source{},scope{},epoch{},clock{},tick{},evidence{};
 unsigned required{},passed{},failed{};
};
struct Snapshot {Horizon horizon{};unsigned count{};Witness witness[63]{};};
struct Report {
 unsigned slots{},identities{},observed{},effective{},incomplete{},failed{};
 bool complete{};
};
constexpr bool valid(const Horizon& h) noexcept {
 return h.source&&h.scope&&h.epoch&&h.clock&&h.begin<=h.end;
}
constexpr Result qualify(const R::B::Map& m,const Snapshot& s,Report& out) noexcept {
 const auto& h=s.horizon;
 if(!R::B::valid(m)||!valid(h)||h.source!=m.record[0].source||s.count>63)return Result::REJECTED;
 Report z{};z.slots=m.count;z.identities=m.count-1;
 U seen=0;
 for(unsigned i=0;i<s.count;++i){
  const auto& w=s.witness[i];R::View v{};
  if(!R::resolve(m,w.requested,v)||w.source!=h.source||w.scope!=h.scope||
   w.epoch!=h.epoch||w.clock!=h.clock||w.tick<h.begin||w.tick>h.end||
   !w.evidence||(w.required&~all_checks)||(w.required&core)!=core||
   ((w.passed|w.failed)&~w.required)||(w.passed&w.failed))return Result::REJECTED;
  const U bit=1ULL<<(v.identity.canonical-1);
  if(seen&bit)return Result::REJECTED; // MAP/ROOT alias cannot count twice.
  seen|=bit;++z.observed;
  if(w.failed)++z.failed;
  else if(w.passed!=w.required)++z.incomplete;
  else ++z.effective;
 }
 z.incomplete+=z.identities-z.observed;
 z.complete=z.effective==z.identities;
 out=z;return z.complete?Result::PASS:Result::HOLD;
}
inline constexpr bool ACCEPTED=false,RELEASE_HOLD=true;
}
