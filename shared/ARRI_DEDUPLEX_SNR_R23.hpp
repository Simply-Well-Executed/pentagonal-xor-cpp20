/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "ARRI_EVENT_HORIZON_R22.hpp"
// Offline telemetry and reversible display aggregation only.
namespace SWE::ARRI_DEDUPLEX_SNR_R23 {
namespace H=ARRI_EVENT_HORIZON_R22;
namespace R=H::R;namespace B=R::B;
using U=H::U;using I=B::I;using Result=H::Result;
enum class Membership:unsigned {UNKNOWN,INSIDE,OUTSIDE};
struct Sample {
 unsigned requested{};U source{},scope{},epoch{},clock{},tick{},evidence{},setup{};
 bool power_known{};I signal_mdbm{},noise_mdbm{};
};
struct Snapshot {H::Horizon horizon{};U setup{};unsigned count{};Sample sample[63]{};};
struct Node {
 Membership membership{};unsigned owner{},sample_index=B::none;
 bool snr_known{};I snr_mdb{};
};
struct Summary {
 unsigned identities{},inside{},outside{},unknown{},rankable{},leaves{};
 I min_snr_mdb{},max_snr_mdb{};
};
struct Report {
 Snapshot source{};unsigned depth{},identities{},visible{},hidden{},ranked{};
 Node node[64]{};Summary stub[64]{};unsigned rank[63]{};
};
constexpr bool power(I v) noexcept {return v>=-300000&&v<=300000;}
constexpr bool sample_valid(const Sample& w,const Snapshot& s) noexcept {
 const auto& h=s.horizon;
 return w.source==h.source&&w.scope==h.scope&&w.epoch==h.epoch&&w.clock==h.clock&&
 w.evidence&&w.setup==s.setup&&
 (w.power_known?(power(w.signal_mdbm)&&power(w.noise_mdbm)):
 (!w.signal_mdbm&&!w.noise_mdbm));
}
constexpr void add(Summary& t,const Node& n,bool leaf) noexcept {
 ++t.identities;if(leaf)++t.leaves;
 switch(n.membership){
 case Membership::INSIDE:++t.inside;break;
 case Membership::OUTSIDE:++t.outside;break;
 case Membership::UNKNOWN:++t.unknown;break;
 }
 if(n.membership==Membership::INSIDE&&n.snr_known){
  if(!t.rankable||n.snr_mdb<t.min_snr_mdb)t.min_snr_mdb=n.snr_mdb;
  if(!t.rankable||n.snr_mdb>t.max_snr_mdb)t.max_snr_mdb=n.snr_mdb;
  ++t.rankable;
 }
}
// Caller supplies one comparable measurement setup (receiver, bandwidth,
// channel, calibration and power estimator). No measurement or clock access.
// R22 baseline PASS is not implied by a successful display transformation.
constexpr Result project(const B::Map& m,const Snapshot& s,unsigned depth,Report& out) noexcept {
 if(!B::valid(m)||!H::valid(s.horizon)||s.horizon.source!=m.record[0].source||
 !s.setup||s.count>63||depth>B::max_depth)return Result::REJECTED;
 Report z{};z.source=s;z.depth=depth;z.identities=m.count-1;
 for(unsigned i=0;i<s.count;++i){
  const auto& w=s.sample[i];R::View v{};
  if(!sample_valid(w,s)||!R::resolve(m,w.requested,v))return Result::REJECTED;
  auto& n=z.node[v.identity.canonical];
  if(n.sample_index!=B::none)return Result::REJECTED;
  n.sample_index=i;
  n.membership=w.tick<s.horizon.begin||w.tick>s.horizon.end?Membership::OUTSIDE:Membership::INSIDE;
  n.snr_known=w.power_known;
  if(w.power_known)n.snr_mdb=w.signal_mdbm-w.noise_mdbm;
 }
 // A branch is all-outside only if every member is explicitly outside.
 // Unknown or in-window descendants prevent this automatic display stub.
 bool all_outside[64]{};
 for(unsigned i=m.count-1;i>0;--i){
  const auto first=m.record[i].first;
  all_outside[i]=z.node[i].membership==Membership::OUTSIDE&&
   (first==B::none||(all_outside[first]&&all_outside[first+1]));
 }
 // Preserve root and canonical identities; parent precedes child.
 for(unsigned i=1;i<m.count;++i){
  auto& n=z.node[i];const auto& r=m.record[i];
  if(i==1)n.owner=i;
  else {
   const unsigned parent=r.parent,owner=z.node[parent].owner;
   n.owner=(owner!=parent||m.record[parent].depth>=depth||all_outside[parent])?owner:i;
  }
  if(n.owner==i)++z.visible;else ++z.hidden;
  add(z.stub[n.owner],n,r.first==B::none);
  if(n.membership==Membership::INSIDE&&n.snr_known){
   unsigned k=z.ranked++;
   // Higher measured SNR first; equal values retain canonical ID order.
   while(k&&z.node[z.rank[k-1]].snr_mdb<n.snr_mdb){z.rank[k]=z.rank[k-1];--k;}
   z.rank[k]=i;
  }
 }
 out=z;return Result::PASS;
}
inline constexpr bool ACCEPTED=false,RELEASE_HOLD=true;
}
