// SPDX-License-Identifier: 0BSD
#pragma once
#include "FEARYMID_CHROMOSOME_CUSTODY.hpp"
namespace JEWLIESTLONSTAR::LOGGIJEWLA::FEARYMID::KADGEAR::V2 {
namespace C=CUSTODY;
constexpr unsigned HEADER=46,LIMIT=HEADER+SEGMENT*SEGMENTS;
struct WIRE { unsigned char bytes[LIMIT]{}; unsigned size{}; };
// Shared axis once; exact packed cells follow. Segment boundaries derived.
constexpr bool encode(const GENOME& g,WIRE& out) noexcept {
 if(!valid(g))return false;
 WIRE w{};w.bytes[0]=0x4b;w.bytes[1]=0x47;w.bytes[2]=2;
 C::put(w.bytes+4,g.axis.protocol);C::put(w.bytes+12,g.axis.source);
 C::put(w.bytes+20,g.axis.lineage);C::put(w.bytes+28,g.axis.generation);
 C::put(w.bytes+36,g.first);
 w.bytes[44]=static_cast<unsigned char>(g.count%256);
 w.bytes[45]=static_cast<unsigned char>(g.count/256);
 for(unsigned i=0;i<g.count;++i)
  w.bytes[HEADER+i]=g.chromosome[i/SEGMENT].packed[i%SEGMENT];
 w.size=HEADER+g.count;out=w;return true;
}
constexpr bool decode_wire(const WIRE& w,GENOME& out) noexcept {
 if(w.size<HEADER||w.size>LIMIT||w.bytes[0]!=0x4b||
 w.bytes[1]!=0x47||w.bytes[2]!=2||w.bytes[3])return false;
 const unsigned n=w.bytes[44]+256u*w.bytes[45];
 if(n>256||w.size!=HEADER+n)return false;
 GENOME g{{C::get(w.bytes+4),C::get(w.bytes+12),C::get(w.bytes+20),
 C::get(w.bytes+28)},C::get(w.bytes+36),VERSION,0,{}};
 if(!valid(g)||g.first>~U{0}-n)return false;
 for(unsigned i=0;i<n;++i){
  CELL c{};if(!UNZIP(w.bytes[HEADER+i],g.first+i,c)||
   !append(g,g.axis,g.first+i,c))return false;
 }
 out=g;return true;
}
constexpr C::STATE compare(const WIRE& observed,const WIRE& expected) noexcept {
 if(expected.size<HEADER||expected.size>LIMIT||observed.size>expected.size)
  return C::STATE::REJECTED;
 for(unsigned i=0;i<observed.size;++i)
  if(observed.bytes[i]!=expected.bytes[i])return C::STATE::REJECTED;
 return observed.size==expected.size?C::STATE::MATCH:C::STATE::HOLD;
}
// Recover only complete logical chromosomes; an incomplete final segment
// remains unacknowledged. Expected manifest must be independently retained.
constexpr C::STATE recover_prefix(const WIRE& observed,const GENOME& expected,
 GENOME& out) noexcept {
 WIRE w{};if(!encode(expected,w))return C::STATE::REJECTED;
 const auto s=compare(observed,w);if(s==C::STATE::REJECTED)return s;
 GENOME g{expected.axis,expected.first,VERSION,0,{}};
 unsigned n=observed.size<HEADER?0:observed.size-HEADER;
 if(s!=C::STATE::MATCH)n=(n/SEGMENT)*SEGMENT;
 for(unsigned i=0;i<n;++i){
  CELL c{};if(!UNZIP(observed.bytes[HEADER+i],g.first+i,c)||
   !append(g,g.axis,g.first+i,c))return C::STATE::REJECTED;
 }
 out=g;return s;
}
enum class KIND:unsigned { INTENT, LOG, STATE };
struct KEY { AXIS axis; U first,epoch,revision; KIND kind; };
struct NAME { wchar_t text[160]{}; };
constexpr bool valid_key(KEY k) noexcept {
 return valid_axis(k.axis)&&k.epoch&&k.revision&&static_cast<unsigned>(k.kind)<3;
}
constexpr bool object_name(KEY k,NAME& out) noexcept {
 if(!valid_key(k))return false;
 NAME n{};unsigned at=0;
 for(wchar_t c:L"kg2-")if(c)n.text[at++]=c;
 const U v[]{k.axis.protocol,k.axis.source,k.axis.lineage,k.axis.generation,
 k.first,k.epoch,k.revision,static_cast<unsigned>(k.kind)};
 for(unsigned j=0;j<8;++j){
  for(unsigned i=0;i<16;++i)
   n.text[at++]=L"0123456789abcdef"[(v[j]>>(60-4*i))&15];
  if(j!=7)n.text[at++]=L'-';
 }
 n.text[at]=0;out=n;return true;
}
constexpr bool same_name(const NAME& a,const NAME& b) noexcept {
 for(unsigned i=0;i<160;++i)if(a.text[i]!=b.text[i])return false;
 return true;
}
// Observation is an external claim. No native I/O or permission issued.
enum class PRESENCE { UNKNOWN, ABSENT, PRESENT };
struct OBJECT { PRESENCE presence{}; NAME name{}; WIRE bytes{}; bool fresh_flush_readback{}; };
enum class NEXT { HOLD, REJECTED, CREATE_INTENT, CREATE_LOG, CREATE_STATE, REQUALIFY, MODEL_COMPLETE };
constexpr NEXT recover_publication(const C::ACK& prior,const GENOME& expected,
 const OBJECT (&objects)[3],bool exclusive) noexcept {
 if(!valid(expected)||!expected.count||!prior.epoch||prior.revision==~U{0}||
 !same_axis(prior.axis,expected.axis)||prior.first!=expected.first||
 prior.cells>=expected.count)return NEXT::REJECTED;
 if(prior.revision){
  if(!valid(prior.prior)||prior.prior.count!=prior.cells||
    !same_axis(prior.prior.axis,prior.axis)||prior.prior.first!=prior.first)
   return NEXT::REJECTED;
  for(unsigned i=0;i<prior.cells;++i){
   CELL a{},b{};if(!recover(prior.prior,prior.axis,prior.first+i,a)||
    !recover(expected,prior.axis,prior.first+i,b)||a.index!=b.index)
    return NEXT::REJECTED;
  }
 }else if(prior.cells||prior.last_receipt)return NEXT::REJECTED;
 WIRE w{};if(!encode(expected,w))return NEXT::REJECTED;
 bool absent=false,unknown=false,partial=false,unqualified=false;
 unsigned missing=3;
 for(unsigned i=0;i<3;++i){
  const auto& o=objects[i];
  if(o.presence==PRESENCE::UNKNOWN){unknown=true;continue;}
  if(o.presence==PRESENCE::ABSENT){
   if(o.bytes.size||o.fresh_flush_readback)return NEXT::REJECTED;
   absent=true;if(missing==3)missing=i;continue;
  }
  if(o.presence!=PRESENCE::PRESENT||absent)return NEXT::REJECTED;
  NAME name{};if(!object_name({expected.axis,expected.first,prior.epoch,
   prior.revision+1,static_cast<KIND>(i)},name)||!same_name(name,o.name))
   return NEXT::REJECTED;
  const auto status=compare(o.bytes,w);
  if(status==C::STATE::REJECTED)return NEXT::REJECTED;
  if(status==C::STATE::HOLD){
   if(o.fresh_flush_readback)return NEXT::REJECTED;
   partial=true;
  }else if(!o.fresh_flush_readback)unqualified=true;
 }
 if(!exclusive||unknown||partial)return NEXT::HOLD;
 if(unqualified)return NEXT::REQUALIFY;
 if(missing==0)return NEXT::CREATE_INTENT;
 if(missing==1)return NEXT::CREATE_LOG;
 if(missing==2)return NEXT::CREATE_STATE;
 return NEXT::MODEL_COMPLETE;
}
inline constexpr bool NATIVE_WRITE_ENABLED=false;
constexpr bool fixtures() noexcept {
 GENOME g{{1,2,3,4},10,VERSION,0,{}};CELL c{};
 for(unsigned i=0;i<17;++i)if(!FEARYMID::decode(i,c)||!append(g,g.axis,10+i,c))return false;
 WIRE w{};if(!encode(g,w)||w.size!=63)return false;
 GENOME r{};if(!decode_wire(w,r)||r.count!=17)return false;
 for(unsigned i=0;i<w.size;++i){
  WIRE cut=w;cut.size=i;
  if(recover_prefix(cut,g,r)!=C::STATE::HOLD||r.count!=(i>=62?16:0))return false;
  WIRE bad=w;bad.bytes[i]^=1;
  if(recover_prefix(bad,g,r)!=C::STATE::REJECTED)return false;
 }
 C::ACK a{8,0,g.axis,g.first,0,{},0};OBJECT o[3]{};
 for(auto& x:o)x.presence=PRESENCE::ABSENT;
 if(recover_publication(a,g,o,true)!=NEXT::CREATE_INTENT)return false;
 for(unsigned i=0;i<3;++i){
  o[i].presence=PRESENCE::PRESENT;o[i].bytes=w;
  if(!object_name({g.axis,g.first,8,1,static_cast<KIND>(i)},o[i].name))return false;
  if(recover_publication(a,g,o,true)!=NEXT::REQUALIFY)return false;
  o[i].fresh_flush_readback=true;
  if(recover_publication(a,g,o,true)!=(i==0?NEXT::CREATE_LOG:i==1?NEXT::CREATE_STATE:NEXT::MODEL_COMPLETE))return false;
 }
 o[0].bytes.bytes[HEADER]^=1;
 return recover_publication(a,g,o,true)==NEXT::REJECTED;
}
// Callable fixture; native constexpr and runtime limits remain unqualified.
}
