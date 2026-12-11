// SPDX-License-Identifier: 0BSD
#pragma once
#include "FEARYMID_KADGEAR_MANIFEST_FAULTS.hpp"
namespace JEWLIESTLONSTAR::LOGGIJEWLA::FEARYMID::KADGEAR::MANIFEST_ADVERSARIAL {
namespace A=LIFECYCLE_MANIFEST; namespace Q=A::Q; namespace V=A::V;
namespace T=A::T; namespace C=A::C; namespace J=A::J; namespace M=A::M;
using STATUS=A::STATUS;
inline constexpr bool RELEASE_HOLD=true,NATIVE_WRITE_ENABLED=false;
constexpr unsigned MAX_PINNED=32;
struct SLOT { V::ENTRY entry{}; A::CHECKPOINT_RECORD checkpoint{}; bool present{}; };
struct PINNED { U manifest{},count{}; SLOT slots[MAX_PINNED]{}; };
constexpr bool same_slot(U manifest,U index,const SLOT& a,const SLOT& b) noexcept {
 if(a.present!=b.present)return false;
 if(!a.present)return true;
 A::ROW x{},y{};
 return A::row(manifest,index,a.entry,a.checkpoint,x)&&
 A::row(manifest,index,b.entry,b.checkpoint,y)&&A::exact(x,y)&&
 A::same_checkpoint_meta(a.checkpoint,b.checkpoint);
}
constexpr STATUS combine(STATUS a,STATUS b) noexcept {
 if(a==STATUS::REJECTED||b==STATUS::REJECTED)return STATUS::REJECTED;
 if(a==STATUS::HOLD||b==STATUS::HOLD)return STATUS::HOLD;
 return STATUS::MODEL_ACK;
}
template<class Provider> constexpr bool read(Provider& p,U i,SLOT& out) noexcept {
 SLOT s{};unsigned n=p(i,s.entry,s.checkpoint);
 if(n>1)return false;
 s.present=n==1;
 if(!s.present)s={};
 out=s;return true;
}
// The caller owns scratch; no dynamic allocation. Capture the independent
// reference once, then compare every observed read against the pinned row.
// Expected provider is also re-read to detect observed substitution.
template<class Expected> constexpr STATUS pin(U manifest,U count,Expected& expected,PINNED& out) noexcept {
 if(!manifest||count>MAX_PINNED)return STATUS::REJECTED;
 PINNED p{};p.manifest=manifest;p.count=count;STATUS s=STATUS::MODEL_ACK;
 for(U i=0;i<count;++i){
  if(!read(expected,i,p.slots[i]))return STATUS::REJECTED;
  if(!p.slots[i].present)s=STATUS::HOLD;
  else { A::ROW r{};if(!A::row(manifest,i,p.slots[i].entry,p.slots[i].checkpoint,r))return STATUS::REJECTED; }
 }
 SLOT extra{};if(!read(expected,count,extra)||extra.present)return STATUS::REJECTED;
 out=p;return s;
}
// Local checks remain meaningful after a gap. They do not establish
// predecessor continuity, historical authorization or a complete chain.
template<class Frames> constexpr STATUS inspect(U epoch,U index,const SLOT& slot,
 Frames& frames,const J::EVIDENCE& evidence) noexcept {
 const auto gate=J::PENTAGONAL_XAND(evidence);
 if(gate==J::STATUS::REJECTED)return STATUS::REJECTED;
 if(!slot.present)return STATUS::HOLD;
 const auto& e=slot.entry;const auto& cp=slot.checkpoint;
 V::REQUEST r{};bool root=false;
 if(!Q::decode(e.primary,r,root)||r.tx.epoch!=epoch||r.tx.revision!=index+1)
  return STATUS::REJECTED;
 T::HEAD local{epoch,index,0,r.tx.before};U last=0;
 auto s=Q::check_entry(local,e,e.primary,r.tx.operation==T::OP::OBLITERATION,last);
 if(s==STATUS::REJECTED)return s;
 if(cp.bytes.size){
  A::K::CHECKPOINT c{};
  if(!A::decode_checkpoint(cp.bytes,c)||c.head.epoch!=epoch||c.revision!=index+1||
    c.head.last_receipt!=e.trace.close||!T::same(c.head.active,r.tx.after))return STATUS::REJECTED;
  s=combine(s,A::K::checkpoint_admit(c,cp.bytes,cp.bytes,cp.primary,cp.witness,cp.receipts));
 }else if(!A::empty_checkpoint(cp))return STATUS::REJECTED;
 auto provider=[&](unsigned k,M::FRAME& f) constexpr noexcept ->unsigned {
  return frames(index,k,f);
 };
 const unsigned count=(e.primary.size+63)/64;
 const auto t=Q::verify_transport(e.primary,r.tx.before.genome.axis.source,
  r.tx.revision,count,provider,evidence);
 M::FRAME extra{};if(frames(index,count,extra))return STATUS::REJECTED;
 return combine(s,t==J::STATUS::REJECTED?STATUS::REJECTED:
 t==J::STATUS::HOLD?STATUS::HOLD:STATUS::MODEL_ACK);
}
template<class Observed,class Expected,class Frames>
constexpr STATUS admit(const T::HEAD& root,const T::HEAD& endpoint,const PINNED& pinned,
 U observed_custody,U expected_custody,U final_watermark,Observed& observed,
 Expected& expected,Frames& frames,const J::EVIDENCE& evidence,
 Q::CAPACITY& cap,T::HEAD& out) noexcept {
 if(!pinned.manifest||pinned.count>MAX_PINNED||pinned.count!=endpoint.revision||
 root.epoch!=endpoint.epoch||!root.epoch)return STATUS::REJECTED;
 STATUS result=observed_custody&&expected_custody&&observed_custody!=expected_custody?
 STATUS::MODEL_ACK:STATUS::HOLD;
 // Read all coordinates even after gaps. Compare independently present
 // records and inspect the available expected record if observed is absent.
 for(U i=0;i<pinned.count;++i){
  SLOT a{},b{};
  if(!read(observed,i,a)||!read(expected,i,b))return STATUS::REJECTED;
  const auto& ref=pinned.slots[i];
  if(!same_slot(pinned.manifest,i,b,ref))return STATUS::REJECTED;
  if(a.present&&ref.present&&!same_slot(pinned.manifest,i,a,ref))return STATUS::REJECTED;
  if(!a.present||!ref.present)result=combine(result,STATUS::HOLD);
  if(a.present&&a.checkpoint.bytes.size){
   A::K::CHECKPOINT c{};if(!A::decode_checkpoint(a.checkpoint.bytes,c)||c.manifest!=pinned.manifest)return STATUS::REJECTED;
  }
  if(ref.present&&ref.checkpoint.bytes.size){
   A::K::CHECKPOINT c{};if(!A::decode_checkpoint(ref.checkpoint.bytes,c)||c.manifest!=pinned.manifest)return STATUS::REJECTED;
  }
  result=combine(result,inspect(root.epoch,i,a.present?a:ref,frames,evidence));
  if(result==STATUS::REJECTED)return result;
 }
 SLOT extra_a{},extra_b{};
 if(!read(observed,pinned.count,extra_a)||!read(expected,pinned.count,extra_b)||
 extra_a.present||extra_b.present)return STATUS::REJECTED;
 if(J::PENTAGONAL_XAND(evidence)==J::STATUS::REJECTED)return STATUS::REJECTED;
 if(result!=STATUS::MODEL_ACK)return result;
 // Final admission uses only the pinned reference rows. Every live
 // observed and expected re-read must equal its captured reference.
 bool substituted=false;
 auto checked=[&](U i,V::ENTRY& e,A::CHECKPOINT_RECORD& cp) constexpr noexcept ->unsigned {
  SLOT a{},b{};
  if(!read(observed,i,a)||!read(expected,i,b)){substituted=true;return 2;}
  if(i>=pinned.count){if(a.present||b.present){substituted=true;return 2;}return 0;}
  const auto& ref=pinned.slots[i];
  if(!same_slot(pinned.manifest,i,a,ref)||!same_slot(pinned.manifest,i,b,ref)){
   substituted=true;return 2;
  }
  e=ref.entry;cp=ref.checkpoint;return 1;
 };
 auto reference=[&](U i,V::ENTRY& e,A::CHECKPOINT_RECORD& cp) constexpr noexcept ->unsigned {
  if(i>=pinned.count)return 0;
  e=pinned.slots[i].entry;cp=pinned.slots[i].checkpoint;return pinned.slots[i].present?1:0;
 };
 T::HEAD candidate{};
 auto s=A::admit(root,endpoint,pinned.manifest,observed_custody,expected_custody,
 final_watermark,checked,reference,frames,evidence,cap,candidate);
 if(substituted)return STATUS::REJECTED;
 if(s==STATUS::MODEL_ACK)out=candidate;return s;
}
// Exhaust every individual bit in the seven 64-bit frame metadata fields.
constexpr bool metadata_faults(const V::WIRE& w,U source,U revision) noexcept {
 J::EVIDENCE e{};for(auto& lane:e.lane)lane=J::WITNESS::VERIFIED;
 for(unsigned i=0;i<(w.size+63)/64;++i){
  M::FRAME f{};if(!Q::fold_block(w,source,revision,i,f))return false;
  for(unsigned field=0;field<7;++field)for(unsigned bit=0;bit<64;++bit){
   auto bad=f;U* fields[]{&bad.transform_protocol,&bad.core.source,&bad.core.revision,
   &bad.core.protocol,&bad.target.source,&bad.target.revision,&bad.target.protocol};
   *fields[field]^=U{1}<<bit;
   if(M::VERIFY(Q::record(w,source,revision,i,true),Q::record(w,source,revision,i,false),bad,e)
      !=J::STATUS::REJECTED)return false;
  }
 }
 return true;
}
constexpr bool fixtures() noexcept {
 GENOME g{{1,2,3,4},10,VERSION,0,{}};CELL c{};
 if(!FEARYMID::decode(1,c)||!append(g,g.axis,10,c))return false;
 T::SNAPSHOT a{g,{7,1,{1,2,3},Q::L::LINK_KIND::SYMBOLIC}};
 T::HEAD root{8,0,0,a},head=root;V::ENTRY rows[3]{};
 for(unsigned i=0;i<3;++i){
  T::REQUEST r{T::OP::STASIS,8,i+1,100+i,0,a,a};auto& x=rows[i];
  if(!V::prepare(head,{r,0},{},x.primary))return false;
  x.witness=x.primary;x.primary_custody=1;x.witness_custody=2;x.fresh=true;
  U n=head.last_receipt;x.trace.intent=++n;x.trace.log=++n;
  x.trace.state=++n;x.trace.readback=++n;x.trace.close=++n;
  head={8,i+1,n,a};
 }
 U gap=~U{0},bad=~U{0},sub=~U{0};unsigned calls[3]{};
 auto expected=[&](U i,V::ENTRY& x,A::CHECKPOINT_RECORD& cp) constexpr noexcept ->unsigned {
  if(i>=3)return 0;x=rows[i];cp={};return 1;
 };
 auto observed=[&](U i,V::ENTRY& x,A::CHECKPOINT_RECORD& cp) constexpr noexcept ->unsigned {
  if(i>=3||i==gap)return 0;x=rows[i];cp={};
  if(i==sub&&++calls[i]>1)++x.trace.close;return 1;
 };
 auto frames=[&](U i,unsigned k,M::FRAME& f) constexpr noexcept ->unsigned {
  if(i>=3||k>=(rows[i].primary.size+63)/64)return 0;
  if(!Q::fold_block(rows[i].primary,2,i+1,k,f))return 2;
  if(i==bad&&!k)f.target.protocol^=1;return 1;
 };
 PINNED pinned{};if(pin(9,3,expected,pinned)!=STATUS::MODEL_ACK)return false;
 Q::CAPACITY cap{{0,2}};J::EVIDENCE evidence{};
 for(auto& lane:evidence.lane)lane=J::WITNESS::VERIFIED;
 T::HEAD out{};
 if(admit(root,head,pinned,10,11,15,observed,expected,frames,evidence,cap,out)!=STATUS::MODEL_ACK)return false;
 for(U i=0;i<3;++i){
  gap=i;
  if(admit(root,head,pinned,10,11,15,observed,expected,frames,evidence,cap,out)!=STATUS::HOLD)return false;
  for(U j=0;j<3;++j){
   bad=j;
   if(admit(root,head,pinned,10,11,15,observed,expected,frames,evidence,cap,out)!=STATUS::REJECTED)return false;
  }
  bad=~U{0};gap=~U{0};sub=i;
  if(admit(root,head,pinned,10,11,15,observed,expected,frames,evidence,cap,out)!=STATUS::REJECTED)return false;
  sub=~U{0};
 }
 return metadata_faults(rows[0].primary,2,1)&&!cap.budget.used;
}
// Authored reference fixtures, not executed.
}
