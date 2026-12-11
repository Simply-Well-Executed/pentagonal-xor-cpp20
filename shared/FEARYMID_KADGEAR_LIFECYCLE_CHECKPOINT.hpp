// SPDX-License-Identifier: 0BSD
#pragma once
#include "FEARYMID_KADGEAR_LIFECYCLE_STREAM.hpp"
namespace JEWLIESTLONSTAR::LOGGIJEWLA::FEARYMID::KADGEAR::LIFECYCLE_CHECKPOINT {
namespace Q=LIFECYCLE_STREAM; namespace V=Q::V; namespace T=Q::T;
namespace C=Q::C; namespace J=Q::J; namespace M=Q::M;
using STATUS=Q::STATUS;
inline constexpr bool RELEASE_HOLD=true,NATIVE_WRITE_ENABLED=false;
constexpr U PROTOCOL=0x4B47435000000001ULL;
constexpr unsigned HEADER=64,LIMIT=HEADER+T::BINDING_BYTES+V2::LIMIT;
struct WIRE { unsigned char bytes[LIMIT]{}; unsigned size{}; };
struct CHECKPOINT { U manifest,revision,receipt; T::HEAD head; };
constexpr bool same_head(const T::HEAD& a,const T::HEAD& b) noexcept {
 return a.epoch==b.epoch&&a.revision==b.revision&&a.last_receipt==b.last_receipt&&
 T::same(a.active,b.active);
}
constexpr bool encode(const CHECKPOINT& c,WIRE& out) noexcept {
 if(!c.manifest||!c.receipt||!c.head.epoch||c.revision!=c.head.revision||
 c.revision>Q::MAX_SCAN||!T::same(c.head.active,c.head.active))return false;
 V2::WIRE g{};if(!V2::encode(c.head.active.genome,g))return false;
 WIRE w{};C::put(w.bytes,PROTOCOL);C::put(w.bytes+8,c.manifest);
 C::put(w.bytes+16,c.head.epoch);C::put(w.bytes+24,c.revision);
 C::put(w.bytes+32,c.head.last_receipt);C::put(w.bytes+40,c.receipt);
 C::put(w.bytes+48,g.size); // last eight bytes reserved zero
 T::binding_bytes(w.bytes+HEADER,c.head.active.binding);
 for(unsigned i=0;i<g.size;++i)w.bytes[HEADER+T::BINDING_BYTES+i]=g.bytes[i];
 w.size=HEADER+T::BINDING_BYTES+g.size;out=w;return true;
}
constexpr C::STATE compare(const WIRE& actual,const WIRE& expected) noexcept {
 if(expected.size<HEADER+T::BINDING_BYTES+V2::HEADER||
 expected.size>LIMIT||actual.size>expected.size)return C::STATE::REJECTED;
 for(unsigned i=0;i<actual.size;++i)if(actual.bytes[i]!=expected.bytes[i])return C::STATE::REJECTED;
 return actual.size==expected.size?C::STATE::MATCH:C::STATE::HOLD;
}
struct RECEIPTS { U write,flush,readback,close; };
constexpr STATUS checkpoint_admit(const CHECKPOINT& c,const WIRE& observed,
 const WIRE& independent,U primary,U witness,const RECEIPTS& r) noexcept {
 WIRE w{};if(!encode(c,w))return STATUS::REJECTED;
 const auto a=compare(observed,w),b=compare(independent,w);
 if(a==C::STATE::REJECTED||b==C::STATE::REJECTED)return STATUS::REJECTED;
 const U ids[]{r.write,r.flush,r.readback,r.close};
 U last=c.head.last_receipt;bool missing=false;
 for(U id:ids){if(!id){missing=true;continue;}
  if(missing||id<=last)return STATUS::REJECTED;last=id;}
 if(r.readback&&a!=C::STATE::MATCH)return STATUS::REJECTED;
 if(r.close&&r.close!=c.receipt)return STATUS::REJECTED;
 if(missing||a!=C::STATE::MATCH||b!=C::STATE::MATCH||!primary||!witness||
 primary==witness)return STATUS::HOLD;
 return STATUS::MODEL_ACK;
}
// Separately supplied streams: 0 absent, 1 present, other contradiction.
// Compare full exact bytes; no majority selection or synthetic witness.
template<class Primary,class Witness,class Frames>
constexpr STATUS scan(const T::HEAD& root,const T::HEAD& expected,U manifest,
 Primary& p,Witness& witness,Frames& frames,const J::EVIDENCE& evidence,
 Q::CAPACITY& cap,T::HEAD& out) noexcept {
 if(!manifest)return STATUS::REJECTED;
 bool incomplete=false;
 auto joined=[&](U i,V::ENTRY& e) constexpr noexcept ->unsigned {
  V::WIRE other{};const unsigned a=p(i,e),b=witness(i,other);
  if(a>1||b>1)return 2;
  if(!a){if(b)return 2;return 0;}
  if(i>=expected.revision)return 2;
  if(b){
   auto match=V::compare(other,e.primary);
   if(match==C::STATE::REJECTED)return 2;
   if(match!=C::STATE::MATCH)incomplete=true;
   // Also reject disagreement with the witness embedded in the primary entry.
   if(V::compare(e.witness,e.primary)==C::STATE::REJECTED)return 2;
   e.witness=other;
  }else{e.witness={};incomplete=true;}
  V::REQUEST r{};bool root_ref=false;
  if(!Q::decode(e.primary,r,root_ref))return 2;
  auto provider=[&](unsigned k,M::FRAME& f) constexpr noexcept ->unsigned {
   return frames(i,k,f);
  };
  const auto s=Q::verify_transport(e.primary,r.tx.before.genome.axis.source,
   r.tx.revision,(e.primary.size+63)/64,provider,evidence);
  if(s==J::STATUS::REJECTED)return 2;
  if(s!=J::STATUS::PASS)incomplete=true;
  // Explicit extra-frame probe to reject trailing folded records.
  M::FRAME extra{};if(frames(i,(e.primary.size+63)/64,extra))return 2;
  return 1;
 };
 T::HEAD candidate{};
 auto s=Q::reconcile(root,expected,joined,cap,candidate);
 if(s==STATUS::REJECTED)return s;
 if(s!=STATUS::MODEL_ACK||incomplete)return STATUS::HOLD;
 out=candidate;return STATUS::MODEL_ACK;
}
// Resume revalidates the entire checkpoint prefix, including transport,
// then scans the endpoint. No unauthenticated cursor shortcut.
template<class Primary,class Witness,class Frames>
constexpr STATUS resume(const T::HEAD& root,const T::HEAD& expected,U manifest,
 const CHECKPOINT& c,const WIRE& stored,const WIRE& independent,
 U primary,U observer,const RECEIPTS& receipt,Primary& p,Witness& w,Frames& f,
 const J::EVIDENCE& evidence,Q::CAPACITY& cap,T::HEAD& out) noexcept {
 if(!manifest||c.manifest!=manifest||c.revision>expected.revision||
 c.head.epoch!=root.epoch)return STATUS::REJECTED;
 auto s=checkpoint_admit(c,stored,independent,primary,observer,receipt);
 if(s!=STATUS::MODEL_ACK)return s;
 auto pp=[&](U i,V::ENTRY& e) constexpr noexcept ->unsigned {
  return i>=c.revision?0:p(i,e);
 };
 auto ww=[&](U i,V::WIRE& x) constexpr noexcept ->unsigned {
  return i>=c.revision?0:w(i,x);
 };
 T::HEAD checked{};
 s=scan(root,c.head,manifest,pp,ww,f,evidence,cap,checked);
 if(s!=STATUS::MODEL_ACK)return s;
 if(!same_head(checked,c.head))return STATUS::REJECTED;
 // Re-scan is deliberate: no cryptographic authenticated prefix cache.
 return scan(root,expected,manifest,p,w,f,evidence,cap,out);
}
constexpr bool fixtures() noexcept {
 GENOME g{{1,2,3,4},10,VERSION,0,{}},empty=g;CELL cell{};
 if(!FEARYMID::decode(1,cell)||!append(g,g.axis,10,cell))return false;
 GENOME small=g;
 if(!FEARYMID::decode(2,cell)||!append(g,g.axis,11,cell))return false;
 T::SNAPSHOT a{g,{7,1,{1,2,3},Q::L::LINK_KIND::SYMBOLIC}},b=a,z=a;
 b.genome=small;z.genome=empty;
 T::HEAD root{8,0,0,a},h=root,mid{};V::ENTRY chain[3]{};
 for(unsigned i=0;i<3;++i){
  auto after=i==0?b:i==1?z:a;
  auto op=i==0?T::OP::SHRINKAGE:i==1?T::OP::OBLITERATION:T::OP::RESTORATION;
  T::REQUEST r{op,8,i+1,100+i,0,h.active,after};auto& e=chain[i];
  if(i==2){if(!Q::root_prepare(h,root,r,e.primary))return false;}
  else if(!V::prepare(h,{r,0},{},e.primary))return false;
  e.witness=e.primary;e.primary_custody=1;e.witness_custody=2;e.fresh=true;
  U n=h.last_receipt;e.trace.intent=++n;e.trace.log=++n;
  if(i==1){e.archive=e.primary;e.archive_custody=3;e.trace.archive_write=++n;
   e.trace.archive_flush=++n;e.trace.archive_readback=++n;e.trace.archive_close=++n;}
  e.trace.state=++n;e.trace.readback=++n;e.trace.close=++n;
  h={8,i+1,n,after};if(i==1)mid=h;
 }
 U gap=~U{0},fork=~U{0},badframe=~U{0},missingframe=~U{0};
 auto p=[&](U i,V::ENTRY& e) constexpr noexcept ->unsigned {
  if(i>=3||i==gap)return 0;e=chain[i];return 1;
 };
 auto w=[&](U i,V::WIRE& e) constexpr noexcept ->unsigned {
  if(i>=3||i==gap)return 0;e=chain[i].witness;if(i==fork)e.bytes[0]^=1;return 1;
 };
 auto f=[&](U i,unsigned k,M::FRAME& frame) constexpr noexcept ->unsigned {
  if(i>=3||k>=(chain[i].primary.size+63)/64)return 0;
  if(i==missingframe&&k==0)return 0;
  if(!Q::fold_block(chain[i].primary,2,i+1,k,frame))return 2;
  if(i==badframe&&k==0)frame.r_prime.data[0]^=1;return 1;
 };
 J::EVIDENCE evidence{};for(auto& x:evidence.lane)x=J::WITNESS::VERIFIED;
 Q::CAPACITY cap{{0,2}};T::HEAD out{};
 if(scan(root,h,9,p,w,f,evidence,cap,out)!=STATUS::MODEL_ACK)return false;
 for(U i=0;i<3;++i){
  gap=i;if(scan(root,h,9,p,w,f,evidence,cap,out)!=STATUS::HOLD)return false;gap=~U{0};
  fork=i;if(scan(root,h,9,p,w,f,evidence,cap,out)!=STATUS::REJECTED)return false;fork=~U{0};
  badframe=i;if(scan(root,h,9,p,w,f,evidence,cap,out)!=STATUS::REJECTED)return false;badframe=~U{0};
  missingframe=i;if(scan(root,h,9,p,w,f,evidence,cap,out)!=STATUS::HOLD)return false;missingframe=~U{0};
 }
 CHECKPOINT c{9,mid.revision,mid.last_receipt+4,mid};WIRE wire{};
 RECEIPTS r{mid.last_receipt+1,mid.last_receipt+2,mid.last_receipt+3,mid.last_receipt+4};
 if(!encode(c,wire)||resume(root,h,9,c,wire,wire,4,5,r,p,w,f,evidence,cap,out)!=STATUS::MODEL_ACK)return false;
 for(unsigned i=0;i<wire.size;++i){
  auto cut=wire;cut.size=i;
  if(checkpoint_admit(c,cut,wire,4,5,r)!=STATUS::REJECTED)return false;
  auto bad=wire;bad.bytes[i]^=1;
  if(checkpoint_admit(c,bad,wire,4,5,r)!=STATUS::REJECTED)return false;
 }
 return !cap.budget.used;
}
// Reference fixtures only; native MSVC qualification held.
}
