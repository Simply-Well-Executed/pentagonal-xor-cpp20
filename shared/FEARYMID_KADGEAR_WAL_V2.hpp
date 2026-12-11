// SPDX-License-Identifier: 0BSD
#pragma once
#include "FEARYMID_KADGEAR_COMPACT_V2.hpp"
#include "FEARYMID_KADGEAR_HISTORY.hpp"
#include "GLONASS_MEMORYGON_CORE_DDR.hpp"
namespace JEWLIESTLONSTAR::LOGGIJEWLA::FEARYMID::KADGEAR::WAL_V2 {
namespace C=CUSTODY;
namespace M=::GLONASS::MEMORYGON;
namespace J=::GLONASS::J3W5LA;
inline constexpr bool RELEASE_HOLD=true,NATIVE_WRITE_ENABLED=false;
constexpr U PROTOCOL=0x4B4457414C000002ULL;
constexpr unsigned HEADER=32,LIMIT=HEADER+V2::LIMIT,BLOCKS=(LIMIT+63)/64;
struct WIRE { unsigned char bytes[LIMIT]{}; unsigned size{}; };
// Allocation-free historical admission; V1 wire is not constructed.
constexpr bool prepare(const C::ACK& a,const GENOME& g,WIRE& out) noexcept {
 if(!HISTORY::extends(a,g))return false;
 V2::WIRE compact{};if(!V2::encode(g,compact))return false;
 WIRE w{};C::put(w.bytes,PROTOCOL);C::put(w.bytes+8,a.epoch);
 C::put(w.bytes+16,a.revision+1);C::put(w.bytes+24,a.cells);
 for(unsigned i=0;i<compact.size;++i)w.bytes[HEADER+i]=compact.bytes[i];
 w.size=HEADER+compact.size;out=w;return true;
}
constexpr C::STATE compare(const WIRE& actual,const WIRE& expected) noexcept {
 if(expected.size<HEADER+V2::HEADER+1||expected.size>LIMIT||
    actual.size>expected.size)return C::STATE::REJECTED;
 for(unsigned i=0;i<actual.size;++i)
  if(actual.bytes[i]!=expected.bytes[i])return C::STATE::REJECTED;
 return actual.size==expected.size?C::STATE::MATCH:C::STATE::HOLD;
}
// Validate against authoritative prior and candidate before returning cells.
constexpr C::STATE recover_prefix(const WIRE& actual,const C::ACK& prior,
 const GENOME& expected,GENOME& out) noexcept {
 WIRE w{};if(!prepare(prior,expected,w))return C::STATE::REJECTED;
 auto status=compare(actual,w);if(status==C::STATE::REJECTED)return status;
 V2::WIRE compact{};
 if(actual.size>=HEADER){
  compact.size=actual.size-HEADER;
  for(unsigned i=0;i<compact.size;++i)compact.bytes[i]=actual.bytes[HEADER+i];
 }
 return V2::recover_prefix(compact,expected,out);
}
constexpr bool shape(const WIRE& w) noexcept {
 if(w.size<HEADER+V2::HEADER+1||w.size>LIMIT||
 C::get(w.bytes)!=PROTOCOL||!C::get(w.bytes+8)||!C::get(w.bytes+16))return false;
 const auto* p=w.bytes+HEADER;
 if(p[0]!=0x4b||p[1]!=0x47||p[2]!=2||p[3])return false;
 const unsigned n=p[44]+256u*p[45];
 if(!n||n>SEGMENT*SEGMENTS||w.size!=HEADER+V2::HEADER+n||
    C::get(w.bytes+24)>=n||!valid_axis({C::get(p+4),C::get(p+12),
    C::get(p+20),C::get(p+28)})||C::get(p+36)>~U{0}-n)return false;
 for(unsigned i=0;i<n;++i)if(p[V2::HEADER+i]>=TOTAL)return false;
 return true;
}
constexpr J::RECORD record(const WIRE& w,unsigned block,bool baseline) noexcept {
 J::RECORD r{};if(w.size>LIMIT||block>=BLOCKS||block*64>=w.size)return r;
 const unsigned start=block*64;
 r.string.length=w.size-start<64?w.size-start:64;
 if(!baseline)for(unsigned i=0;i<r.string.length;++i)r.string.bytes[i]=w.bytes[start+i];
 r.integer.value=block;r.custody={C::get(w.bytes+HEADER+12),
 C::get(w.bytes+16)-(baseline?1:0),PROTOCOL};return r;
}
struct FOLDED { M::FRAME frame[BLOCKS]{}; unsigned count{}; };
constexpr bool fold(const WIRE& w,FOLDED& out) noexcept {
 if(!shape(w))return false;
 FOLDED f{};f.count=(w.size+63)/64;
 for(unsigned i=0;i<f.count;++i){
  auto v=M::FORWARD(record(w,i,true),record(w,i,false));
  if(v.status!=J::STATUS::PASS)return false;
  f.frame[i]=v.frame;
 }
 out=f;return true;
}
// Provider supplies one frame at a time, by canonical block index.
// 0=missing, 1=present, 2=contradiction. Other values reject.
// Scan all expected blocks, even after missing evidence. Caller retains
// immutable expected wire and provider custody throughout the call.
template<class Provider> constexpr J::STATUS verify_stream(
 const WIRE& w,unsigned declared_count,Provider& provider,
 const J::EVIDENCE& evidence) noexcept {
 if(!shape(w)||declared_count!=(w.size+63)/64)return J::STATUS::REJECTED;
 bool complete=true;
 for(unsigned i=0;i<declared_count;++i){
  M::FRAME frame{};
  const unsigned observed=provider(i,frame);
  if(observed==0){complete=false;continue;}
  if(observed!=1)return J::STATUS::REJECTED;
  const auto s=M::VERIFY(record(w,i,true),record(w,i,false),frame,evidence);
  if(s==J::STATUS::REJECTED)return s;
  complete=complete&&s==J::STATUS::PASS;
 }
 const auto gate=J::PENTAGONAL_XAND(evidence);
 if(gate==J::STATUS::REJECTED)return gate;
 return complete&&gate==J::STATUS::PASS?J::STATUS::PASS:J::STATUS::HOLD;
}
constexpr J::STATUS verify_fold(const WIRE& w,const FOLDED& f,
 const J::EVIDENCE& evidence) noexcept {
 auto provider=[&f](unsigned i,M::FRAME& out) constexpr noexcept ->unsigned {
  out=f.frame[i];return 1;
 };
 return verify_stream(w,f.count,provider,evidence);
}
// Separate basename namespace from bare KG2 chromosome objects.
constexpr bool object_name(V2::KEY k,V2::NAME& out) noexcept {
 V2::NAME n{};if(!V2::object_name(k,n))return false;
 n.text[1]=L'w';out=n;return true;
}
struct OBJECT { V2::PRESENCE presence{}; V2::NAME name{}; WIRE bytes{};
 bool fresh_flush_readback{}; U first_receipt{},last_receipt{}; };
// Observations are claims; no native I/O or durable acknowledgement.
constexpr V2::NEXT recover_publication(const C::ACK& a,const GENOME& g,
 const OBJECT (&objects)[3],const FOLDED& f,const J::EVIDENCE& e,
 bool exclusive) noexcept {
 WIRE w{};if(!prepare(a,g,w))return V2::NEXT::REJECTED;
 auto m=verify_fold(w,f,e);
 if(m==J::STATUS::REJECTED)return V2::NEXT::REJECTED;
 V2::OBJECT projected[3]{};
 U receipt=a.last_receipt;bool qualified=true;
 for(unsigned i=0;i<3;++i){
  const auto& o=objects[i];auto& p=projected[i];p.presence=o.presence;
  if(o.presence!=V2::PRESENCE::PRESENT){
   if(o.bytes.size||o.fresh_flush_readback||o.first_receipt||o.last_receipt)
    return V2::NEXT::REJECTED;
   qualified=false;continue;
  }
  V2::KEY key{g.axis,g.first,a.epoch,a.revision+1,static_cast<V2::KIND>(i)};
  V2::NAME name{};if(!object_name(key,name)||!V2::same_name(name,o.name)||
   !V2::object_name(key,p.name))return V2::NEXT::REJECTED;
  const auto s=compare(o.bytes,w);if(s==C::STATE::REJECTED)return V2::NEXT::REJECTED;
  if(o.fresh_flush_readback){
   if(s!=C::STATE::MATCH||!qualified||!o.first_receipt||
      o.first_receipt<=receipt||o.last_receipt<=o.first_receipt)
    return V2::NEXT::REJECTED;
   receipt=o.last_receipt;
  }else{
   if(o.first_receipt||o.last_receipt)return V2::NEXT::REJECTED;
   qualified=false;
  }
  p.fresh_flush_readback=o.fresh_flush_readback;
  if(o.bytes.size>=HEADER){
   p.bytes.size=o.bytes.size-HEADER;
   for(unsigned j=0;j<p.bytes.size;++j)p.bytes.bytes[j]=o.bytes.bytes[HEADER+j];
  }
 }
 return V2::recover_publication(a,g,projected,exclusive&&m==J::STATUS::PASS);
}
constexpr bool fixtures() noexcept {
 GENOME g{{1,2,3,4},10,VERSION,0,{}};CELL c{};
 for(unsigned i=0;i<17;++i)if(!FEARYMID::decode(i,c)||!append(g,g.axis,10+i,c))return false;
 C::ACK a{8,0,g.axis,g.first,0,{},0};WIRE w{};FOLDED f{};
 if(!prepare(a,g,w)||w.size!=95||!fold(w,f)||f.count!=2)return false;
 J::EVIDENCE e{};for(auto& x:e.lane)x=J::WITNESS::VERIFIED;
 if(verify_fold(w,f,e)!=J::STATUS::PASS)return false;
 auto missing=[&f](unsigned i,M::FRAME& out) constexpr noexcept ->unsigned {
  if(!i)return 0;out=f.frame[i];return 1;
 };
 if(verify_stream(w,f.count,missing,e)!=J::STATUS::HOLD||
    verify_stream(w,f.count+1,missing,e)!=J::STATUS::REJECTED)return false;
 auto later_bad=[&f](unsigned i,M::FRAME& out) constexpr noexcept ->unsigned {
  if(!i)return 0;out=f.frame[i];out.r_prime.data[0]^=1;return 1;
 };
 if(verify_stream(w,f.count,later_bad,e)!=J::STATUS::REJECTED)return false;
 auto contradicted=e;contradicted.lane[0]=J::WITNESS::CONTRADICTED;
 auto absent=[](unsigned,M::FRAME&) constexpr noexcept ->unsigned {return 0;};
 if(verify_stream(w,f.count,absent,contradicted)!=J::STATUS::REJECTED)return false;
 for(unsigned i=0;i<w.size;++i){
  WIRE cut=w;cut.size=i;GENOME r{};
  if(recover_prefix(cut,a,g,r)!=C::STATE::HOLD||r.count!=(i>=94?16:0))return false;
  WIRE bad=w;bad.bytes[i]^=1;
  if(recover_prefix(bad,a,g,r)!=C::STATE::REJECTED)return false;
 }
 OBJECT o[3]{};for(auto& x:o)x.presence=V2::PRESENCE::ABSENT;
 if(recover_publication(a,g,o,f,e,true)!=V2::NEXT::CREATE_INTENT)return false;
 for(unsigned i=0;i<3;++i){
  o[i].presence=V2::PRESENCE::PRESENT;o[i].bytes=w;
  if(!object_name({g.axis,g.first,8,1,static_cast<V2::KIND>(i)},o[i].name))return false;
  if(recover_publication(a,g,o,f,e,true)!=V2::NEXT::REQUALIFY)return false;
  o[i].fresh_flush_readback=true;o[i].first_receipt=1+2*i;o[i].last_receipt=2+2*i;
  if(recover_publication(a,g,o,f,e,true)!=(i==0?V2::NEXT::CREATE_LOG:i==1?V2::NEXT::CREATE_STATE:V2::NEXT::MODEL_COMPLETE))return false;
 }
 o[2].first_receipt=1;
 return recover_publication(a,g,o,f,e,true)==V2::NEXT::REJECTED;
}
// Callable fixtures only; no native execution or constexpr qualification.
}
