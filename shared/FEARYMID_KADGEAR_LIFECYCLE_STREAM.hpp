// SPDX-License-Identifier: 0BSD
#pragma once
#include "FEARYMID_KADGEAR_LIFECYCLE_V2.hpp"
namespace JEWLIESTLONSTAR::LOGGIJEWLA::FEARYMID::KADGEAR::LIFECYCLE_STREAM {
namespace V=LIFECYCLE_V2; namespace T=V::T; namespace C=V::C;
namespace L=V::L; namespace M=T::M; namespace J=T::J;
inline constexpr bool RELEASE_HOLD=true,NATIVE_MUTATION_ENABLED=false;
constexpr U ROOT_PROTOCOL=0x4B474C5458000003ULL;
constexpr unsigned LIMIT=V::LIMIT,BLOCKS=(LIMIT+63)/64;
constexpr U CHECKPOINT_CEILING=64,MAX_SCAN=4096;
enum class STATUS { HOLD,REJECTED,MODEL_ACK };
// V2 remains byte-identical. Extension uses the same envelope dimensions
// with distinct magic and explicit restoration of revision zero.
// Root genome restoration embeds a structurally valid R01 surrogate;
// root ALI3 restoration embeds ordinary symbolic exchange.
constexpr bool root_prepare(const T::HEAD& h,const T::HEAD& root,
 const T::REQUEST& requested,V::WIRE& out) noexcept {
 if(root.revision||root.last_receipt||root.epoch!=h.epoch||!h.revision||
 !T::same(root.active,root.active)||requested.restore_revision)return false;
 auto r=requested;T::HISTORICAL past{};
 if(r.operation==T::OP::RESTORATION){
  if(h.revision<2||!T::same(r.after,root.active))return false;
  r.restore_revision=1;past={h.epoch,1,root.active,true};
 }else if(r.operation==T::OP::SYMBOLIC_LINK_EXCHANGE){
  const auto& a=h.active.binding;const auto& b=root.active.binding;
  if(a.ali3!=b.ali3||a.kind!=L::LINK_KIND::SYMBOLIC||
     b.kind!=L::LINK_KIND::SYMBOLIC||b.revision>=a.revision||
     !L::same_target(r.after.binding.target,b.target))return false;
 }else return false;
 T::INTENT inner{};if(!T::prepare(h,r,past,inner))return false;
 V::WIRE w{};C::put(w.bytes,ROOT_PROTOCOL);C::put(w.bytes+8,0);
 C::put(w.bytes+16,h.revision);C::put(w.bytes+24,inner.size);
 for(unsigned i=0;i<inner.size;++i)w.bytes[V::HEADER+i]=inner.bytes[i];
 w.size=V::HEADER+inner.size;out=w;return true;
}
constexpr bool decode(const V::WIRE& w,V::REQUEST& out,bool& root_ref) noexcept {
 if(w.size<V::HEADER+252||w.size>LIMIT)return false;
 if(C::get(w.bytes)==V::PROTOCOL){
  V::REQUEST r{};if(!V::decode(w,r))return false;
  out=r;root_ref=false;return true;
 }
 if(C::get(w.bytes)!=ROOT_PROTOCOL||C::get(w.bytes+8)||
    C::get(w.bytes+24)!=w.size-V::HEADER)return false;
 T::INTENT inner{};inner.size=w.size-V::HEADER;
 for(unsigned i=0;i<inner.size;++i)inner.bytes[i]=w.bytes[V::HEADER+i];
 T::REQUEST r{};if(!V::R::decode(inner,r)||r.revision<2||
 C::get(w.bytes+16)!=r.revision-1)return false;
 if(r.operation==T::OP::RESTORATION){if(r.restore_revision!=1)return false;r.restore_revision=0;}
 else if(r.operation!=T::OP::SYMBOLIC_LINK_EXCHANGE)return false;
 out={r,0};root_ref=true;return true;
}
// Transport uses existing MEMORYGON mapping over the entire outer envelope.
constexpr J::RECORD record(const V::WIRE& w,U source,U revision,unsigned i,bool baseline) noexcept {
 J::RECORD r{};if(w.size>LIMIT||i>=BLOCKS||i*64>=w.size||!source||!revision)return r;
 unsigned at=i*64;r.string.length=w.size-at<64?w.size-at:64;
 if(!baseline)for(unsigned k=0;k<r.string.length;++k)r.string.bytes[k]=w.bytes[at+k];
 r.integer.value=i;r.custody={source,revision-(baseline?1:0),C::get(w.bytes)};
 return r;
}
constexpr bool fold_block(const V::WIRE& w,U source,U revision,unsigned i,M::FRAME& out) noexcept {
 V::REQUEST r{};bool root=false;
 if(!decode(w,r,root)||r.tx.revision!=revision||r.tx.before.genome.axis.source!=source||
 i>=(w.size+63)/64)return false;
 auto f=M::FORWARD(record(w,source,revision,i,true),record(w,source,revision,i,false));
 if(f.status!=J::STATUS::PASS)return false;out=f.frame;return true;
}
// Provider returns 0 missing, 1 present, other contradictory. One frame scratch.
template<class Provider> constexpr J::STATUS verify_transport(const V::WIRE& w,
 U source,U revision,unsigned count,Provider& p,const J::EVIDENCE& e) noexcept {
 V::REQUEST r{};bool root=false;
 if(!decode(w,r,root)||r.tx.revision!=revision||r.tx.before.genome.axis.source!=source||
 count!=(w.size+63)/64)return J::STATUS::REJECTED;
 bool complete=true;
 for(unsigned i=0;i<count;++i){
  M::FRAME f{};unsigned s=p(i,f);
  if(!s){complete=false;continue;}if(s!=1)return J::STATUS::REJECTED;
  auto v=M::VERIFY(record(w,source,revision,i,true),record(w,source,revision,i,false),f,e);
  if(v==J::STATUS::REJECTED)return v;
  complete=complete&&v==J::STATUS::PASS;
 }
 auto gate=J::PENTAGONAL_XAND(e);if(gate==J::STATUS::REJECTED)return gate;
 return complete&&gate==J::STATUS::PASS?J::STATUS::PASS:J::STATUS::HOLD;
}
// FEARYMID slots represent temporary checkpoint work, not allocated bytes.
// No retained snapshot array: historical lookup replays structural prefixes
// from the same immutable provider. Final acceptance requires full scan.
struct CAPACITY { BUDGET budget; };
constexpr bool resize_capacity(CAPACITY& c,U n) noexcept {
 return FEARYMID::resize(c.budget,n,CHECKPOINT_CEILING);
}
constexpr STATUS check_entry(const T::HEAD& h,const V::ENTRY& e,
 const V::WIRE& canonical,bool tomb,U& last) noexcept {
 if(V::compare(e.primary,canonical)!=C::STATE::MATCH)return STATUS::REJECTED;
 auto m=V::compare(e.witness,canonical);
 if(m==C::STATE::REJECTED)return STATUS::REJECTED;
 bool complete=m==C::STATE::MATCH&&e.fresh&&e.primary_custody&&e.witness_custody&&
 e.primary_custody!=e.witness_custody;
 if(complete&&!V::silver(e.primary,e.witness,h.active.genome.axis.source,
 h.active.genome.axis.lineage,h.revision+1,e.primary_custody,e.witness_custody))return STATUS::REJECTED;
 if(tomb){
  m=V::compare(e.archive,canonical);
  if(m==C::STATE::REJECTED||(e.trace.archive_readback&&m!=C::STATE::MATCH))return STATUS::REJECTED;
  complete=complete&&m==C::STATE::MATCH&&e.archive_custody&&
   e.archive_custody!=e.primary_custody&&e.archive_custody!=e.witness_custody;
 }else if(e.archive.size||e.archive_custody||e.trace.archive_write||e.trace.archive_flush||
 e.trace.archive_readback||e.trace.archive_close)return STATUS::REJECTED;
 const U ids[]{e.trace.intent,e.trace.log,e.trace.archive_write,e.trace.archive_flush,
 e.trace.archive_readback,e.trace.archive_close,e.trace.state,e.trace.readback,e.trace.close};
 bool missing=false;last=h.last_receipt;
 for(unsigned i=0;i<9;++i){
  if(!tomb&&i>=2&&i<=5)continue;
  if(!ids[i]){missing=true;complete=false;continue;}
  if(missing||ids[i]<=last)return STATUS::REJECTED;last=ids[i];
 }
 return complete?STATUS::MODEL_ACK:STATUS::HOLD;
}
// Provider is a stable random-access snapshot; historical lookup is
// O(1) records via previously scanned index, not a trusted shortcut.
// A provider must not substitute records between reads.
template<class Provider> constexpr STATUS reconcile(const T::HEAD& root,
 const T::HEAD& expected,Provider& p,CAPACITY& capacity,T::HEAD& out) noexcept {
 if(root.revision||root.last_receipt||!root.epoch||!T::same(root.active,root.active)||
 expected.epoch!=root.epoch||expected.revision>MAX_SCAN||
 capacity.budget.used||capacity.budget.limit>CHECKPOINT_CEILING)return STATUS::REJECTED;
 if(!FEARYMID::reserve(capacity.budget,2))return STATUS::HOLD;
 T::HEAD h=root;bool complete=true;STATUS result=STATUS::MODEL_ACK;
 for(U i=0;i<expected.revision;++i){
  V::ENTRY e{};unsigned supplied=p(i,e);
  if(!supplied){result=STATUS::HOLD;break;}
  if(supplied!=1){result=STATUS::REJECTED;break;}
  V::REQUEST r{};bool root_ref=false;
  if(!decode(e.primary,r,root_ref)||r.tx.epoch!=h.epoch||r.tx.revision!=i+1||
   !T::same(r.tx.before,h.active)){result=STATUS::REJECTED;break;}
  T::HISTORICAL past{};V::WIRE canonical{};
  if(root_ref){
   if(!root_prepare(h,root,r.tx,canonical)){result=STATUS::REJECTED;break;}
  }else{
   if(r.historical_revision){
    V::ENTRY prior{};unsigned read=p(r.historical_revision-1,prior);
    if(!read){result=STATUS::HOLD;break;}
    V::REQUEST old{};bool old_root=false;
    if(read!=1||r.historical_revision>=h.revision||!decode(prior.primary,old,old_root)||
       old.tx.epoch!=h.epoch||old.tx.revision!=r.historical_revision){
     result=STATUS::REJECTED;break;
    }
    past={h.epoch,r.historical_revision,old.tx.after,true};
   }
   if(!V::prepare(h,r,past,canonical)){result=STATUS::REJECTED;break;}
  }
  U last=0;auto s=check_entry(h,e,canonical,r.tx.operation==T::OP::OBLITERATION,last);
  if(s==STATUS::REJECTED){result=s;break;}
  complete=complete&&s==STATUS::MODEL_ACK;
  h={h.epoch,i+1,last,r.tx.after};
 }
 if(result==STATUS::MODEL_ACK){
  V::ENTRY extra{};unsigned more=p(expected.revision,extra);
  if(more||!T::same(h.active,expected.active)||
     (complete&&h.last_receipt!=expected.last_receipt))result=STATUS::REJECTED;
  else if(!complete)result=STATUS::HOLD;
 }
 if(!FEARYMID::release(capacity.budget,2))return STATUS::REJECTED;
 if(result==STATUS::MODEL_ACK)out=h;return result;
}
constexpr bool fixtures() noexcept {
 GENOME g{{1,2,3,4},10,VERSION,0,{}},empty=g;CELL c{};
 if(!FEARYMID::decode(1,c)||!append(g,g.axis,10,c))return false;
 T::SNAPSHOT a{g,{7,1,{1,2,3},L::LINK_KIND::SYMBOLIC}},b=a,z=a;
 b.binding.target.object=9;++b.binding.revision;z.genome=empty;
 T::HEAD root{8,0,0,a},h=root;V::ENTRY entries[3]{};
 for(unsigned i=0;i<3;++i){
  auto after=h.active;auto op=T::OP::SYMBOLIC_LINK_EXCHANGE;
  if(!i)after=b;
  else if(i==1){after.binding.target=a.binding.target;++after.binding.revision;}
  else{after.genome=empty;op=T::OP::OBLITERATION;}
  T::REQUEST r{op,8,i+1,100+i,0,h.active,after};auto& e=entries[i];
  if(i==1){if(!root_prepare(h,root,r,e.primary))return false;}
  else if(!V::prepare(h,{r,0},{},e.primary))return false;
  e.witness=e.primary;e.primary_custody=1;e.witness_custody=2;e.fresh=true;
  U n=h.last_receipt;e.trace.intent=++n;e.trace.log=++n;
  if(i==2){e.archive=e.primary;e.archive_custody=3;e.trace.archive_write=++n;
   e.trace.archive_flush=++n;e.trace.archive_readback=++n;e.trace.archive_close=++n;}
  e.trace.state=++n;e.trace.readback=++n;e.trace.close=++n;
  h={8,i+1,n,after};
 }
 auto provider=[&](U i,V::ENTRY& e) constexpr noexcept ->unsigned {
  if(i>=3)return 0;e=entries[i];return 1;
 };
 CAPACITY cap{{0,1}};T::HEAD out{};
 if(reconcile(root,h,provider,cap,out)!=STATUS::HOLD||cap.budget.used||
 !resize_capacity(cap,2)||reconcile(root,h,provider,cap,out)!=STATUS::MODEL_ACK)return false;
 auto saved=entries[1];entries[1]=entries[0];
 if(reconcile(root,h,provider,cap,out)!=STATUS::REJECTED)return false;
 entries[1]=saved;entries[1].witness.bytes[0]^=1;
 if(reconcile(root,h,provider,cap,out)!=STATUS::REJECTED)return false;
 entries[1]=saved;entries[2].archive.bytes[0]^=1;
 if(reconcile(root,h,provider,cap,out)!=STATUS::REJECTED)return false;
 entries[2].archive.bytes[0]^=1;entries[0].fresh=false;
 if(reconcile(root,h,provider,cap,out)!=STATUS::HOLD)return false;
 J::EVIDENCE e{};for(auto& x:e.lane)x=J::WITNESS::VERIFIED;
 auto& w=entries[1].primary;
 auto blocks=[&](unsigned i,M::FRAME& f) constexpr noexcept ->unsigned {
  return fold_block(w,2,2,i,f)?1:2;
 };
 return verify_transport(w,2,2,(w.size+63)/64,blocks,e)==J::STATUS::PASS;
}
// Native qualification intentionally held.
}
