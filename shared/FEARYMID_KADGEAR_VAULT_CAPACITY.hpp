// SPDX-License-Identifier: 0BSD
#pragma once
#include "FEARYMID_KADGEAR_MANIFEST_SEGMENTED.hpp"
namespace JEWLIESTLONSTAR::LOGGIJEWLA::FEARYMID::KADGEAR::VAULT_CAPACITY {
namespace S=MANIFEST_SEGMENTED;namespace D=S::D;namespace A=S::A;
namespace Q=S::Q;namespace V=S::V;namespace T=S::T;namespace J=S::J;
using STATUS=S::STATUS;
inline constexpr bool RELEASE_HOLD=true,NATIVE_WRITE_ENABLED=false;
struct KEY { U manifest,epoch,first,count; };
constexpr bool valid_key(KEY k) noexcept {
 return k.manifest&&k.epoch&&k.count&&k.count<=S::WINDOW&&
 k.first<S::MAX_ROWS&&k.count<=S::MAX_ROWS-k.first;
}
constexpr bool same_key(KEY a,KEY b) noexcept {
 return a.manifest==b.manifest&&a.epoch==b.epoch&&a.first==b.first&&a.count==b.count;
}
struct OBJECT { KEY key{}; S::SEGMENT segment{}; S::BOUNDARY boundary{}; };
constexpr bool valid_object(const OBJECT& x) noexcept {
 const auto k=x.key;const auto& b=x.boundary;
 if(!valid_key(k)||x.segment.manifest!=k.manifest||x.segment.first!=k.first||
 x.segment.count!=k.count||b.manifest!=k.manifest||b.first!=k.first||
 b.count!=k.count||b.before.epoch!=k.epoch||b.after.epoch!=k.epoch||
 b.before.revision!=k.first||b.after.revision!=k.first+k.count||
 !T::same(b.before.active,b.before.active)||!T::same(b.after.active,b.after.active))return false;
 auto h=b.before;U mark=h.last_receipt;
 for(U j=0;j<k.count;++j){
  const auto& slot=x.segment.rows[j];A::ROW row{};
  if(!slot.present||!A::row(k.manifest,k.first+j,slot.entry,slot.checkpoint,row))return false;
  V::REQUEST r{};bool zero=false;
  if(!Q::decode(slot.entry.primary,r,zero)||r.tx.epoch!=k.epoch||
   r.tx.revision!=k.first+j+1||!T::same(h.active,r.tx.before)||
   !A::chronology(mark,slot.entry.trace,r.tx.operation==T::OP::OBLITERATION,slot.checkpoint))return false;
  h={k.epoch,r.tx.revision,slot.entry.trace.close,r.tx.after};
 }
 return A::K::same_head(h,b.after)&&mark==b.watermark;
}
constexpr bool same_object(const OBJECT& a,const OBJECT& b) noexcept {
 if(!valid_object(a)||!valid_object(b)||!same_key(a.key,b.key)||
 !S::same_boundary(a.boundary,b.boundary))return false;
 for(U j=0;j<a.key.count;++j)
  if(!D::same_slot(a.key.manifest,a.key.first+j,a.segment.rows[j],b.segment.rows[j]))return false;
 return true;
}
enum class PRESENCE { UNKNOWN,ABSENT,PRESENT };
struct RECEIPTS { U create,write,flush,close,reopen,readback,final_close; };
struct PUBLICATION { bool occupied{}; KEY key{}; U last_receipt{}; };
enum class PUB { HOLD,REJECTED,CREATE_NEW,MODEL_PUBLISHED,MODEL_RETAINED };
// Model-only create-new admission. Never authorize overwriting an existing
// key, even when existing content differs. Exact expected bytes external.
constexpr PUB publication(PUBLICATION& state,const OBJECT& expected,
 PRESENCE presence,const OBJECT& observed,const OBJECT& witness,
 U primary,U observer,const RECEIPTS& r,bool exclusive) noexcept {
 if(!valid_object(expected)||static_cast<unsigned>(presence)>2)return PUB::REJECTED;
 if(state.occupied&&!same_key(state.key,expected.key))return PUB::REJECTED;
 const U ids[]{r.create,r.write,r.flush,r.close,r.reopen,r.readback,r.final_close};
 if(presence!=PRESENCE::PRESENT){
  for(U id:ids)if(id)return PUB::REJECTED;
  if(state.occupied&&presence==PRESENCE::ABSENT)return PUB::REJECTED;
  return presence==PRESENCE::ABSENT&&exclusive?PUB::CREATE_NEW:PUB::HOLD;
 }
 if(!same_object(expected,observed)||!same_object(expected,witness))return PUB::REJECTED;
 if(!exclusive||!primary||!observer||primary==observer)return PUB::HOLD;
 U last=state.last_receipt;bool missing=false;
 for(U id:ids){
  if(!id){missing=true;continue;}
  if(missing||id<=last)return PUB::REJECTED;
  last=id;
 }
 if(missing)return PUB::HOLD;
 const bool retained=state.occupied;
 state={true,expected.key,last};
 return retained?PUB::MODEL_RETAINED:PUB::MODEL_PUBLISHED;
}
// On-demand deterministic fixture: R1 shrinks, R65 restores R0,
// R129 shrinks again, R193 restores R65 (cross-segment historical lookup).
// Remaining rows are stasis, all global coordinates and receipts exact.
struct FIXTURE {
 T::SNAPSHOT full{},small{};
 constexpr bool init() noexcept {
  GENOME g{{1,2,3,4},10,VERSION,0,{}};CELL c{};
  if(!FEARYMID::decode(1,c)||!append(g,g.axis,10,c))return false;
  small={g,{7,1,{1,2,3},Q::L::LINK_KIND::SYMBOLIC}};
  if(!FEARYMID::decode(2,c)||!append(g,g.axis,11,c))return false;
  full={g,small.binding};return true;
 }
 constexpr T::SNAPSHOT at(U revision) const noexcept {
  return (revision>=1&&revision<65)||(revision>=129&&revision<193)?small:full;
 }
 constexpr T::HEAD head(U revision) const noexcept {return {8,revision,5*revision,at(revision)};}
 constexpr unsigned get(U i,V::ENTRY& e,A::CHECKPOINT_RECORD& cp) const noexcept {
  if(i>=4096)return 0;
  auto h=head(i);auto after=at(i+1);auto op=T::OP::STASIS;
  if(i==0||i==128)op=T::OP::SHRINKAGE;
  if(i==64||i==192)op=T::OP::RESTORATION;
  T::REQUEST r{op,8,i+1,100+i,i==192?65ULL:0ULL,h.active,after};
  e={};cp={};
  if(i==64){if(!Q::root_prepare(h,head(0),r,e.primary))return 2;}
  else{
   T::HISTORICAL hist{};
   if(i==192)hist={8,65,at(65),true};
   if(!V::prepare(h,{r,r.restore_revision},hist,e.primary))return 2;
  }
  e.witness=e.primary;e.primary_custody=1;e.witness_custody=2;e.fresh=true;
  e.trace={5*i+1,5*i+2,0,0,0,0,5*i+3,5*i+4,5*i+5};return 1;
 }
 constexpr unsigned boundary(U first,U count,S::BOUNDARY& b) const noexcept {
  b={9,first,count,5*(first+count),head(first),head(first+count)};return 1;
 }
};
enum class FAULT { NONE,EVICTED_MISSING,EVICTED_SUBSTITUTION,BOUNDARY_SUBSTITUTION };
constexpr STATUS capacity_case(U length,U width,FAULT fault,T::HEAD& out) noexcept {
 if(length>4096||width>32)return STATUS::REJECTED;
 FIXTURE fx{};if(!fx.init())return STATUS::REJECTED;
 bool evicted=false;
 auto vault=[&](U i,V::ENTRY& e,A::CHECKPOINT_RECORD& cp) constexpr noexcept ->unsigned {
  return i<length?fx.get(i,e,cp):0;
 };
 auto live=[&](U i,V::ENTRY& e,A::CHECKPOINT_RECORD& cp) constexpr noexcept ->unsigned {
  if(evicted&&i==64&&fault==FAULT::EVICTED_MISSING)return 0;
  auto s=vault(i,e,cp);
  if(s==1&&evicted&&i==64&&fault==FAULT::EVICTED_SUBSTITUTION)++e.trace.close;
  return s;
 };
 auto ba=[&](U first,U count,S::BOUNDARY& b) constexpr noexcept ->unsigned {
  return fx.boundary(first,count,b);
 };
 auto bb=[&](U first,U count,S::BOUNDARY& b) constexpr noexcept ->unsigned {
  fx.boundary(first,count,b);
  if(first<=64&&64-first<count)evicted=true;
  if(first&&fault==FAULT::BOUNDARY_SUBSTITUTION)++b.watermark;
  return 1;
 };
 auto frames=[&](U i,unsigned k,Q::M::FRAME& f) constexpr noexcept ->unsigned {
  V::ENTRY e{};A::CHECKPOINT_RECORD cp{};
  if(vault(i,e,cp)!=1||k>=(e.primary.size+63)/64)return 0;
  return Q::fold_block(e.primary,2,i+1,k,f)?1:2;
 };
 J::EVIDENCE evidence{};for(auto& x:evidence.lane)x=J::WITNESS::VERIFIED;
 BUDGET window{0,width};Q::CAPACITY scan{{0,2}};
 auto s=S::admit(fx.head(0),fx.head(length),9,10,11,12,5*length,
 vault,live,live,frames,ba,bb,evidence,window,scan,out);
 return window.used||scan.budget.used?STATUS::REJECTED:s;
}
constexpr bool full_capacity_fixture() noexcept {
 T::HEAD out{};
 return capacity_case(4096,32,FAULT::NONE,out)==STATUS::MODEL_ACK&&out.revision==4096;
}
constexpr bool faults() noexcept {
 T::HEAD out{};
 if(capacity_case(193,32,FAULT::NONE,out)!=STATUS::MODEL_ACK||
 capacity_case(193,32,FAULT::EVICTED_MISSING,out)!=STATUS::HOLD||
 capacity_case(193,32,FAULT::EVICTED_SUBSTITUTION,out)!=STATUS::REJECTED||
 capacity_case(193,32,FAULT::BOUNDARY_SUBSTITUTION,out)!=STATUS::REJECTED)return false;
 FIXTURE fx{};if(!fx.init())return false;
 OBJECT o{};o.key={9,8,0,1};o.segment.manifest=9;o.segment.first=0;o.segment.count=1;
 auto& slot=o.segment.rows[0];slot.present=fx.get(0,slot.entry,slot.checkpoint)==1;
 fx.boundary(0,1,o.boundary);
 PUBLICATION p{};RECEIPTS r{1,2,3,4,5,6,7};
 if(publication(p,o,PRESENCE::ABSENT,{}, {},4,5,{},true)!=PUB::CREATE_NEW||
 publication(p,o,PRESENCE::PRESENT,o,o,4,5,r,true)!=PUB::MODEL_PUBLISHED||
 publication(p,o,PRESENCE::PRESENT,o,o,4,5,r,true)!=PUB::REJECTED||
 publication(p,o,PRESENCE::ABSENT,{}, {},4,5,{},true)!=PUB::REJECTED)return false;
 auto bad=o;++bad.segment.rows[0].entry.trace.close;
 return publication(p,o,PRESENCE::PRESENT,bad,o,4,5,{8,9,10,11,12,13,14},true)==PUB::REJECTED;
}
// Callable fixtures only. Native MSVC execution remains HOLD.
}
