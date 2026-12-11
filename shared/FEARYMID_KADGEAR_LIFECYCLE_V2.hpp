// SPDX-License-Identifier: 0BSD
#pragma once
#include "FEARYMID_KADGEAR_LIFECYCLE_REPLAY.hpp"
#include "SILVERTHREAD_TEE_TAIL.hpp"
namespace JEWLIESTLONSTAR::LOGGIJEWLA::FEARYMID::KADGEAR::LIFECYCLE_V2 {
namespace T=LIFECYCLE_TX; namespace R=LIFECYCLE_REPLAY;
namespace C=CUSTODY; namespace L=LIFECYCLE;
namespace S=::JEWLIESTLONSTAR::SILVERTHREAD_TEE_TAIL;
inline constexpr bool RELEASE_HOLD=true,NATIVE_MUTATION_ENABLED=false;
constexpr U PROTOCOL=0x4B474C5458000002ULL;
constexpr unsigned HEADER=32,LIMIT=HEADER+T::LIMIT,MAX_REVISIONS=32;
struct WIRE { unsigned char bytes[LIMIT]{}; unsigned size{}; };
struct REQUEST { T::REQUEST tx; U historical_revision; };
struct TRACE { U intent,log,archive_write,archive_flush,archive_readback,archive_close,state,readback,close; };
struct ENTRY { WIRE primary,witness,archive; U primary_custody,witness_custody,archive_custody; TRACE trace; bool fresh; };
enum class STATUS { HOLD,REJECTED,MODEL_ACK };
constexpr C::STATE compare(const WIRE& a,const WIRE& b) noexcept {
 if(b.size<HEADER+252||b.size>LIMIT||a.size>b.size)return C::STATE::REJECTED;
 for(unsigned i=0;i<a.size;++i)if(a.bytes[i]!=b.bytes[i])return C::STATE::REJECTED;
 return a.size==b.size?C::STATE::MATCH:C::STATE::HOLD;
}
constexpr bool prepare(const T::HEAD& h,const REQUEST& r,
 const T::HISTORICAL& past,WIRE& out) noexcept {
 const auto& t=r.tx;
 if(t.operation==T::OP::RESTORATION){
  if(!r.historical_revision||r.historical_revision!=t.restore_revision)return false;
 }else if(t.operation==T::OP::SYMBOLIC_LINK_EXCHANGE&&r.historical_revision){
  T::REQUEST proposal{};
  if(past.revision!=r.historical_revision||!R::ali3_restore(h,past,t.authorization,proposal)||
     !T::same(proposal.before,t.before)||!T::same(proposal.after,t.after))return false;
 }else if(r.historical_revision)return false;
 T::INTENT inner{};if(!T::prepare(h,t,past,inner))return false;
 WIRE w{};C::put(w.bytes,PROTOCOL);C::put(w.bytes+8,r.historical_revision);
 C::put(w.bytes+16,h.revision);C::put(w.bytes+24,inner.size);
 for(unsigned i=0;i<inner.size;++i)w.bytes[HEADER+i]=inner.bytes[i];
 w.size=HEADER+inner.size;out=w;return true;
}
constexpr bool decode(const WIRE& w,REQUEST& out) noexcept {
 if(w.size<HEADER+252||w.size>LIMIT||C::get(w.bytes)!=PROTOCOL)return false;
 const U n=C::get(w.bytes+24);
 if(n> T::LIMIT||n!=w.size-HEADER)return false;
 T::INTENT inner{};inner.size=static_cast<unsigned>(n);
 for(unsigned i=0;i<inner.size;++i)inner.bytes[i]=w.bytes[HEADER+i];
 REQUEST r{};if(!R::decode(inner,r.tx)||C::get(w.bytes+16)!=r.tx.revision-1)return false;
 r.historical_revision=C::get(w.bytes+8);
 if(r.tx.operation==T::OP::RESTORATION){
  if(!r.historical_revision||r.historical_revision!=r.tx.restore_revision)return false;
 }else if(r.historical_revision&&r.tx.operation!=T::OP::SYMBOLIC_LINK_EXCHANGE)return false;
 if(r.historical_revision>=r.tx.revision-1&&r.historical_revision)return false;
 out=r;return true;
}
// Reuse SILVERTHREAD exact byte/coordinate equality on every block.
// Chain continuity is checked separately at transaction granularity.
constexpr bool silver(const WIRE& a,const WIRE& b,U source,U lineage,U rev,U ca,U cb) noexcept {
 if(!ca||!cb||ca==cb||compare(a,b)!=C::STATE::MATCH)return false;
 for(unsigned at=0;at<a.size;at+=64){
  unsigned n=a.size-at<64?a.size-at:64;
  S::RECORD x{source,lineage,ca,rev,at/64,at,n,at?S::EDGE::CONTINUE:S::EDGE::START,{}};
  S::RECORD y=x;y.custody=cb;
  for(unsigned j=0;j<n;++j){x.bytes[j]=a.bytes[at+j];y.bytes[j]=b.bytes[at+j];}
  if(!S::same(x,y))return false;
 }
 return true;
}
// A complete bounded chain starts at an independently retained revision-zero
// anchor. No checkpoint shortcut, gaps, or unauthenticated historical flags.
constexpr STATUS reconcile(const T::HEAD& anchor,const ENTRY* entries,unsigned count,
 const T::HEAD& expected,T::HEAD& out) noexcept {
 if(!entries||count>MAX_REVISIONS||anchor.revision||anchor.last_receipt||
 !anchor.epoch||!T::same(anchor.active,anchor.active)||
 expected.epoch!=anchor.epoch||expected.revision!=count)return STATUS::REJECTED;
 T::HEAD h=anchor;
 T::SNAPSHOT history[MAX_REVISIONS+1]{};history[0]=anchor.active;
 bool complete=true;
 for(unsigned i=0;i<count;++i){
  const auto& e=entries[i];REQUEST r{};
  if(!decode(e.primary,r)||r.tx.epoch!=h.epoch||r.tx.revision!=h.revision+1||
     !T::same(r.tx.before,h.active))return STATUS::REJECTED;
  T::HISTORICAL past{};
  if(r.historical_revision){
   if(r.historical_revision>=h.revision)return STATUS::REJECTED;
   past={h.epoch,r.historical_revision,history[r.historical_revision],true};
  }
  WIRE canonical{};if(!prepare(h,r,past,canonical)||
     compare(e.primary,canonical)!=C::STATE::MATCH)return STATUS::REJECTED;
  const auto match=compare(e.witness,canonical);
  if(match==C::STATE::REJECTED)return STATUS::REJECTED;
  if(match!=C::STATE::MATCH||!e.fresh||!e.primary_custody||!e.witness_custody||
     e.primary_custody==e.witness_custody)complete=false;
  else if(!silver(e.primary,e.witness,h.active.genome.axis.source,
   h.active.genome.axis.lineage,r.tx.revision,e.primary_custody,e.witness_custody))
   return STATUS::REJECTED;
  const bool tomb=r.tx.operation==T::OP::OBLITERATION;
  if(tomb){
   const auto m=compare(e.archive,canonical);
   if(m==C::STATE::REJECTED)return STATUS::REJECTED;
   if(m!=C::STATE::MATCH||!e.archive_custody||e.archive_custody==e.primary_custody||
      e.archive_custody==e.witness_custody)complete=false;
  }else if(e.archive.size||e.archive_custody||e.trace.archive_write||
   e.trace.archive_flush||e.trace.archive_readback||e.trace.archive_close)return STATUS::REJECTED;
  const U ids[]{e.trace.intent,e.trace.log,e.trace.archive_write,e.trace.archive_flush,
   e.trace.archive_readback,e.trace.archive_close,e.trace.state,e.trace.readback,e.trace.close};
  bool missing=false;U last=h.last_receipt;
  for(unsigned j=0;j<9;++j){
   if(!tomb&&j>=2&&j<=5)continue;
   if(!ids[j]){missing=true;complete=false;continue;}
   if(missing||ids[j]<=last)return STATUS::REJECTED;
   last=ids[j];
  }
  if(tomb&&e.trace.archive_readback&&compare(e.archive,canonical)!=C::STATE::MATCH)
   return STATUS::REJECTED;
  h.active=r.tx.after;h.revision=r.tx.revision;h.last_receipt=last;
  history[h.revision]=h.active;
 }
 if(!T::same(h.active,expected.active))return STATUS::REJECTED;
 if(complete&&h.last_receipt!=expected.last_receipt)return STATUS::REJECTED;
 if(!complete)return STATUS::HOLD;
 out=h;return STATUS::MODEL_ACK;
}
constexpr bool fixtures() noexcept {
 GENOME g{{1,2,3,4},10,VERSION,0,{}},empty=g;CELL c{};
 if(!FEARYMID::decode(1,c)||!append(g,g.axis,10,c))return false;
 T::SNAPSHOT a{g,{7,1,{1,2,3},L::LINK_KIND::SYMBOLIC}},b=a,z=a;
 b.binding.target.object=9;++b.binding.revision;z.genome=empty;
 T::HEAD root{8,0,0,a},h=root;ENTRY chain[4]{};
 T::HISTORICAL past{};
 const T::OP ops[]{T::OP::STASIS,T::OP::SYMBOLIC_LINK_EXCHANGE,
 T::OP::SYMBOLIC_LINK_EXCHANGE,T::OP::OBLITERATION};
 for(unsigned i=0;i<4;++i){
  auto after=h.active;
  if(i==1)after=b;
  if(i==2){after.binding.target=a.binding.target;++after.binding.revision;
   past={8,1,a,true};}
  if(i==3)after.genome=empty;
  REQUEST r{{ops[i],8,i+1,100+i,0,h.active,after},i==2?1ULL:0ULL};
  auto& e=chain[i];if(!prepare(h,r,past,e.primary))return false;
  e.witness=e.primary;e.primary_custody=1;e.witness_custody=2;e.fresh=true;
  U n=h.last_receipt;e.trace.intent=++n;e.trace.log=++n;
  if(i==3){e.archive=e.primary;e.archive_custody=3;e.trace.archive_write=++n;
   e.trace.archive_flush=++n;e.trace.archive_readback=++n;e.trace.archive_close=++n;}
  e.trace.state=++n;e.trace.readback=++n;e.trace.close=++n;
  h={8,i+1,n,after};
 }
 T::HEAD out{};if(reconcile(root,chain,4,h,out)!=STATUS::MODEL_ACK)return false;
 chain[0].fresh=false;if(reconcile(root,chain,4,h,out)!=STATUS::HOLD)return false;
 chain[0].fresh=true;chain[3].archive.bytes[0]^=1;
 if(reconcile(root,chain,4,h,out)!=STATUS::REJECTED)return false;
 chain[3].archive.bytes[0]^=1;chain[1].witness.bytes[0]^=1;
 return reconcile(root,chain,4,h,out)==STATUS::REJECTED;
}
// Callable fixtures; native MSVC NOT_TESTED.
}
