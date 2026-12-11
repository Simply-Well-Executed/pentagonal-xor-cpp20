// SPDX-License-Identifier: 0BSD
#pragma once
#include "FEARYMID_KADGEAR_LIFECYCLE_CHECKPOINT.hpp"
namespace JEWLIESTLONSTAR::LOGGIJEWLA::FEARYMID::KADGEAR::LIFECYCLE_MANIFEST {
namespace K=LIFECYCLE_CHECKPOINT; namespace Q=K::Q;
namespace V=K::V; namespace T=K::T; namespace C=K::C;
namespace J=K::J; namespace M=K::M;
using STATUS=K::STATUS;
inline constexpr bool RELEASE_HOLD=true,NATIVE_WRITE_ENABLED=false;
constexpr U PROTOCOL=0x4B474D4600000001ULL;
constexpr bool decode_checkpoint(const K::WIRE& w,K::CHECKPOINT& out) noexcept {
 if(w.size<K::HEADER+T::BINDING_BYTES+V2::HEADER||w.size>K::LIMIT||
 C::get(w.bytes)!=K::PROTOCOL||C::get(w.bytes+56))return false;
 const U n=C::get(w.bytes+48);
 if(n<V2::HEADER||n>V2::LIMIT||w.size!=K::HEADER+T::BINDING_BYTES+n)return false;
 const auto* p=w.bytes+K::HEADER;const U kind=C::get(p+40);
 if(kind>1)return false;
 T::ALI3_BINDING b{C::get(p),C::get(p+8),{C::get(p+16),C::get(p+24),
 C::get(p+32)},static_cast<Q::L::LINK_KIND>(kind)};
 V2::WIRE g{};g.size=static_cast<unsigned>(n);
 for(unsigned i=0;i<g.size;++i)g.bytes[i]=p[T::BINDING_BYTES+i];
 GENOME genome{};if(!V2::decode_wire(g,genome))return false;
 K::CHECKPOINT c{C::get(w.bytes+8),C::get(w.bytes+24),C::get(w.bytes+40),
 {C::get(w.bytes+16),C::get(w.bytes+24),C::get(w.bytes+32),{genome,b}}};
 K::WIRE canonical{};
 if(!K::encode(c,canonical)||K::compare(w,canonical)!=C::STATE::MATCH)return false;
 out=c;return true;
}
// Exact manifest row binds transaction bytes, custody labels, all stage
// receipts and optional checkpoint bytes and receipts. No hash surrogate.
constexpr unsigned ROW_HEADER=160,ROW_LIMIT=ROW_HEADER+3*V::LIMIT+K::LIMIT;
struct ROW { unsigned char bytes[ROW_LIMIT]{}; unsigned size{}; };
struct CHECKPOINT_RECORD { K::WIRE bytes; K::RECEIPTS receipts; U primary,witness; };
constexpr bool row(U manifest,U index,const V::ENTRY& e,
 const CHECKPOINT_RECORD& cp,ROW& out) noexcept {
 if(!manifest||index>=Q::MAX_SCAN||e.primary.size>V::LIMIT||
 e.witness.size>V::LIMIT||e.archive.size>V::LIMIT||cp.bytes.size>K::LIMIT)return false;
 ROW r{};auto* p=r.bytes;
 const U values[]{PROTOCOL,manifest,index,e.primary.size,e.witness.size,e.archive.size,
 e.primary_custody,e.witness_custody,e.archive_custody,e.fresh?1ULL:0ULL,
 e.trace.intent,e.trace.log,e.trace.archive_write,e.trace.archive_flush,
 e.trace.archive_readback,e.trace.archive_close,e.trace.state,e.trace.readback,
 e.trace.close,cp.bytes.size};
 for(unsigned i=0;i<20;++i)C::put(p+8*i,values[i]);
 unsigned at=ROW_HEADER;
 for(unsigned i=0;i<e.primary.size;++i)p[at++]=e.primary.bytes[i];
 for(unsigned i=0;i<e.witness.size;++i)p[at++]=e.witness.bytes[i];
 for(unsigned i=0;i<e.archive.size;++i)p[at++]=e.archive.bytes[i];
 for(unsigned i=0;i<cp.bytes.size;++i)p[at++]=cp.bytes.bytes[i];
 r.size=at;out=r;return true;
}
constexpr bool exact(const ROW& a,const ROW& b) noexcept {
 if(a.size<ROW_HEADER||a.size>ROW_LIMIT||a.size!=b.size)return false;
 for(unsigned i=0;i<a.size;++i)if(a.bytes[i]!=b.bytes[i])return false;
 return true;
}
// Checkpoint receipt claims are separately bound to the exact row by
// independent metadata comparison, rather than implicitly inferred.
constexpr bool same_checkpoint_meta(const CHECKPOINT_RECORD& a,const CHECKPOINT_RECORD& b) noexcept {
 return a.primary==b.primary&&a.witness==b.witness&&
 a.receipts.write==b.receipts.write&&a.receipts.flush==b.receipts.flush&&
 a.receipts.readback==b.receipts.readback&&a.receipts.close==b.receipts.close;
}
constexpr bool empty_checkpoint(const CHECKPOINT_RECORD& c) noexcept {
 return !c.bytes.size&&!c.primary&&!c.witness&&!c.receipts.write&&!c.receipts.flush&&
 !c.receipts.readback&&!c.receipts.close;
}
constexpr bool advance(U& watermark,U receipt) noexcept {
 if(!receipt||receipt<=watermark)return false;
 watermark=receipt;return true;
}
// Global chronology includes checkpoint events between transactions.
constexpr bool chronology(U& watermark,const V::TRACE& t,bool tomb,
 const CHECKPOINT_RECORD& cp) noexcept {
 U n=watermark;
 if(!advance(n,t.intent)||!advance(n,t.log))return false;
 if(tomb){
  if(!advance(n,t.archive_write)||!advance(n,t.archive_flush)||
     !advance(n,t.archive_readback)||!advance(n,t.archive_close))return false;
 }else if(t.archive_write||t.archive_flush||t.archive_readback||t.archive_close)return false;
 if(!advance(n,t.state)||!advance(n,t.readback)||!advance(n,t.close))return false;
 if(cp.bytes.size){
  if(!advance(n,cp.receipts.write)||!advance(n,cp.receipts.flush)||
     !advance(n,cp.receipts.readback)||!advance(n,cp.receipts.close))return false;
 }else if(!empty_checkpoint(cp))return false;
 watermark=n;return true;
}
// Manifest providers must be immutable for the whole admission, including
// historical lookups. Distinct labels are not authentication. The external
// expected manifest is the authority, never generated from observed data.
template<class Observed,class Expected,class Frames>
constexpr STATUS admit(const T::HEAD& root,const T::HEAD& endpoint,U manifest,
 U observed_custody,U expected_custody,U final_watermark,
 Observed& observed,Expected& expected,Frames& frames,const J::EVIDENCE& evidence,
 Q::CAPACITY& cap,T::HEAD& out) noexcept {
 if(!manifest||!observed_custody||!expected_custody||
 observed_custody==expected_custody)return STATUS::HOLD;
 if(endpoint.revision>Q::MAX_SCAN)return STATUS::REJECTED;
 U watermark=0;bool incomplete=false;
 for(U i=0;i<endpoint.revision;++i){
  V::ENTRY a{},b{};CHECKPOINT_RECORD ca{},cb{};
  unsigned x=observed(i,a,ca),y=expected(i,b,cb);
  if(x>1||y>1)return STATUS::REJECTED;
  if(!x||!y){incomplete=true;continue;}
  ROW ar{},br{};
  if(!row(manifest,i,a,ca,ar)||!row(manifest,i,b,cb,br)||
     !exact(ar,br)||!same_checkpoint_meta(ca,cb))return STATUS::REJECTED;
  V::REQUEST r{};bool ref=false;
  if(!Q::decode(a.primary,r,ref)||r.tx.revision!=i+1||r.tx.epoch!=root.epoch)
   return STATUS::REJECTED;
  if(!chronology(watermark,a.trace,r.tx.operation==T::OP::OBLITERATION,ca))
   return STATUS::REJECTED;
  if(ca.bytes.size){
   K::CHECKPOINT cp{};
   if(!decode_checkpoint(ca.bytes,cp)||cp.manifest!=manifest||
      cp.revision!=i+1||cp.head.epoch!=root.epoch||
      cp.head.last_receipt!=a.trace.close||!T::same(cp.head.active,r.tx.after))
    return STATUS::REJECTED;
   auto s=K::checkpoint_admit(cp,ca.bytes,cb.bytes,ca.primary,ca.witness,ca.receipts);
   if(s==STATUS::REJECTED)return s;
   if(s!=STATUS::MODEL_ACK)incomplete=true;
  }
 }
 V::ENTRY extra{};CHECKPOINT_RECORD extra_cp{};
 if(observed(endpoint.revision,extra,extra_cp)||expected(endpoint.revision,extra,extra_cp))
  return STATUS::REJECTED;
 if(incomplete)return STATUS::HOLD;
 if(watermark!=final_watermark)return STATUS::REJECTED;
 auto p=[&](U i,V::ENTRY& e) constexpr noexcept ->unsigned {
  CHECKPOINT_RECORD cp{};return observed(i,e,cp);
 };
 auto w=[&](U i,V::WIRE& wire) constexpr noexcept ->unsigned {
  V::ENTRY e{};CHECKPOINT_RECORD cp{};auto s=expected(i,e,cp);
  if(s==1)wire=e.primary;return s;
 };
 T::HEAD candidate{};
 auto s=K::scan(root,endpoint,manifest,p,w,frames,evidence,cap,candidate);
 if(s==STATUS::MODEL_ACK)out=candidate;return s;
}
constexpr bool fixtures() noexcept {
 GENOME g{{1,2,3,4},10,VERSION,0,{}};CELL c{};
 if(!FEARYMID::decode(1,c)||!append(g,g.axis,10,c))return false;
 T::SNAPSHOT a{g,{7,1,{1,2,3},Q::L::LINK_KIND::SYMBOLIC}};
 T::HEAD root{8,0,0,a},h{8,1,5,a};
 K::CHECKPOINT cp{9,1,9,h};K::WIRE wire{};
 if(!K::encode(cp,wire))return false;
 K::CHECKPOINT decoded{};
 if(!decode_checkpoint(wire,decoded)||!K::same_head(decoded.head,h))return false;
 K::RECEIPTS receipts{6,7,8,9};
 for(unsigned i=0;i<wire.size;++i){
  auto cut=wire;cut.size=i;if(decode_checkpoint(cut,decoded))return false;
  for(unsigned bit=0;bit<8;++bit){
   auto bad=wire;bad.bytes[i]^=static_cast<unsigned char>(1u<<bit);
   if(K::checkpoint_admit(cp,bad,wire,4,5,receipts)!=STATUS::REJECTED)return false;
  }
 }
 V::ENTRY e{};T::REQUEST r{T::OP::STASIS,8,1,11,0,a,a};
 if(!V::prepare(root,{r,0},{},e.primary))return false;
 e.witness=e.primary;e.primary_custody=1;e.witness_custody=2;e.fresh=true;
 e.trace.intent=1;e.trace.log=2;e.trace.state=3;e.trace.readback=4;e.trace.close=5;
 CHECKPOINT_RECORD cr{wire,receipts,4,5};U mark=0;
 if(!chronology(mark,e.trace,false,cr)||mark!=9)return false;
 V::TRACE next{6,7,0,0,0,0,8,9,10};CHECKPOINT_RECORD none{};
 if(chronology(mark,next,false,none)||mark!=9)return false;
 ROW row_a{},row_b{};if(!row(9,0,e,cr,row_a))return false;
 for(unsigned i=0;i<row_a.size;++i)for(unsigned bit=0;bit<8;++bit){
  row_b=row_a;row_b.bytes[i]^=static_cast<unsigned char>(1u<<bit);
  if(exact(row_a,row_b))return false;
 }
 auto p=[&](U i,V::ENTRY& out,CHECKPOINT_RECORD& cpo) constexpr noexcept ->unsigned {
  if(i)return 0;out=e;cpo=cr;return 1;
 };
 auto frames=[&](U i,unsigned k,M::FRAME& f) constexpr noexcept ->unsigned {
  if(i||k>=(e.primary.size+63)/64)return 0;
  return Q::fold_block(e.primary,2,1,k,f)?1:2;
 };
 J::EVIDENCE ev{};for(auto& x:ev.lane)x=J::WITNESS::VERIFIED;
 Q::CAPACITY cap{{0,2}};T::HEAD result{};
 return admit(root,h,9,10,11,9,p,p,frames,ev,cap,result)==STATUS::MODEL_ACK;
}
// Callable reference fixture; native build and execution not qualified.
}
