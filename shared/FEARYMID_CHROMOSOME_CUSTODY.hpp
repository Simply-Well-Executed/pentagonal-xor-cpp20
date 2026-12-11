// SPDX-License-Identifier: 0BSD
#pragma once
#include "FEARYMID_CHROMOSOME.hpp"
namespace JEWLIESTLONSTAR::LOGGIJEWLA::FEARYMID::KADGEAR::CUSTODY {
static_assert(sizeof(U)==8 && static_cast<unsigned char>(256)==0);
constexpr unsigned FRAME=64, HEADER=48, LIMIT=FRAME*SEGMENTS;
struct WIRE { unsigned char bytes[LIMIT]; unsigned size; };
enum class STATE { HOLD, REJECTED, MATCH };
struct PREFIX { STATE state; unsigned frames, cells; };
constexpr void put(unsigned char* p,U v) noexcept {
 for(unsigned i=0;i<8;++i){p[i]=static_cast<unsigned char>(v%256);v/=256;}
}
constexpr U get(const unsigned char* p) noexcept {
 U v=0;for(unsigned i=8;i>0;--i)v=v*256+p[i-1];return v;
}
// Fixed frame: magic/version, segment index/count, reserved zero,
// four axis fields, absolute sequence, sixteen packed bytes.
constexpr bool serialize(const GENOME& g,WIRE& out) noexcept {
 if(!valid(g))return false;
 WIRE w{};
 const unsigned frames=(g.count+SEGMENT-1)/SEGMENT;
 for(unsigned i=0;i<frames;++i){
  auto* p=w.bytes+i*FRAME;
  p[0]=0x4b;p[1]=0x47;p[2]=1;p[3]=static_cast<unsigned char>(i);
  p[4]=static_cast<unsigned char>(g.chromosome[i].count);
  put(p+8,g.axis.protocol);put(p+16,g.axis.source);
  put(p+24,g.axis.lineage);put(p+32,g.axis.generation);
  put(p+40,g.first+i*SEGMENT);
  for(unsigned j=0;j<p[4];++j)p[HEADER+j]=g.chromosome[i].packed[j];
 }
 w.size=frames*FRAME;out=w;return true;
}
// SILVERTHREAD: compare every observed byte against a separately
// supplied expected genome, including partial tails. No digest or trust grant.
constexpr PREFIX verify_prefix(const WIRE& observed,const GENOME& expected) noexcept {
 WIRE canonical{};
 if(!serialize(expected,canonical)||observed.size>LIMIT||
    observed.size>canonical.size)return {STATE::REJECTED,0,0};
 unsigned equal=0;
 while(equal<observed.size&&observed.bytes[equal]==canonical.bytes[equal])++equal;
 const unsigned frames=equal/FRAME;
 unsigned cells=0;
 for(unsigned i=0;i<frames;++i)cells+=expected.chromosome[i].count;
 if(equal!=observed.size)return {STATE::REJECTED,frames,cells};
 return {equal==canonical.size?STATE::MATCH:STATE::HOLD,frames,cells};
}
// MEMORYGON: publish only exact complete verified frames. Never mutate input.
// Expected axis and first sequence are required even for an empty prefix.
constexpr PREFIX recover_prefix(const WIRE& observed,const GENOME& expected,
 GENOME& out) noexcept {
 const auto p=verify_prefix(observed,expected);
 if(p.state==STATE::REJECTED)return p;
 GENOME candidate{expected.axis,expected.first,VERSION,0,{}};
 for(unsigned i=0;i<p.frames;++i){
  const auto* b=observed.bytes+i*FRAME;
  const unsigned n=b[4];
  for(unsigned j=0;j<n;++j){
   CELL c{};const U sequence=get(b+40)+j;
   if(!UNZIP(b[HEADER+j],sequence,c)||
      !append(candidate,expected.axis,sequence,c))
    return {STATE::REJECTED,0,0};
  }
 }
 out=candidate;return p;
}
// THAIZARKEEPERS admission contract: external receipts, not OS calls.
// Receipt IDs and monotonic stage ordering are claims requiring authentication.
struct RECEIPT { U epoch,revision,write,flush,publish,readback,close; };
struct ACK { U epoch,revision; AXIS axis; U first; unsigned cells; GENOME prior; U last_receipt; };
constexpr STATE acknowledge(ACK& a,const GENOME& expected,
 const WIRE& readback,const RECEIPT& r) noexcept {
 const auto p=verify_prefix(readback,expected);
 if(p.state==STATE::REJECTED)return STATE::REJECTED;
 if(!a.epoch||r.epoch!=a.epoch||a.revision==~U{0}||
    r.revision!=a.revision+1||!same_axis(a.axis,expected.axis)||
    a.first!=expected.first||a.cells>expected.count)return STATE::REJECTED;
 if(a.revision){
  if(!valid(a.prior)||a.prior.count!=a.cells||
     !same_axis(a.prior.axis,a.axis)||a.prior.first!=a.first)
   return STATE::REJECTED;
  for(unsigned i=0;i<a.cells;++i){
   CELL before{},after{};
   if(!recover(a.prior,a.axis,a.first+i,before)||
      !recover(expected,a.axis,a.first+i,after)||before.index!=after.index)
    return STATE::REJECTED;
  }
 }else if(a.cells||a.last_receipt)return STATE::REJECTED;
 if(p.state!=STATE::MATCH||!r.write||!r.flush||!r.publish||
    !r.readback||!r.close)return STATE::HOLD;
 if(!(a.last_receipt<r.write&&r.write<r.flush&&r.flush<r.publish&&r.publish<r.readback&&
      r.readback<r.close))return STATE::REJECTED;
 a.revision=r.revision;a.cells=expected.count;a.prior=expected;a.last_receipt=r.close;return STATE::MATCH;
}
constexpr bool fixtures() noexcept {
 GENOME g{{1,2,3,4},10,VERSION,0,{}};
 CELL c{};for(unsigned i=0;i<17;++i)
  if(!decode(i,c)||!append(g,g.axis,10+i,c))return false;
 WIRE w{};if(!serialize(g,w)||w.size!=128)return false;
 for(unsigned n=0;n<=w.size;++n){
  WIRE cut=w;cut.size=n;GENOME recovered{};
  const auto p=recover_prefix(cut,g,recovered);
  if(p.state!=(n==128?STATE::MATCH:STATE::HOLD)||
     recovered.count!=(n==128?17:n>=64?16:0))return false;
  for(unsigned i=0;i<recovered.count;++i)
   if(!recover(recovered,g.axis,10+i,c)||c.index!=i)return false;
 }
 for(unsigned i=0;i<w.size;++i){
  WIRE bad=w;bad.bytes[i]^=1;GENOME untouched=g;
  if(recover_prefix(bad,g,untouched).state!=STATE::REJECTED||
     untouched.count!=17)return false;
 }
 WIRE extra=w;extra.size=129;
 if(verify_prefix(extra,g).state!=STATE::REJECTED)return false;
 ACK a{8,0,g.axis,g.first,0,{},0};RECEIPT r{8,1,1,2,3,4,0};
 if(acknowledge(a,g,w,r)!=STATE::HOLD||a.revision)return false;
 r.close=5;r.flush=3;
 if(acknowledge(a,g,w,r)!=STATE::REJECTED||a.revision)return false;
 r.flush=2;
 if(acknowledge(a,g,w,r)!=STATE::MATCH||a.revision!=1||a.cells!=17)return false;
 if(acknowledge(a,g,w,r)!=STATE::REJECTED)return false;
 GENOME altered=g;altered.chromosome[0].packed[0]=
  static_cast<unsigned char>((altered.chromosome[0].packed[0]+1)%243);
 WIRE changed{};if(!serialize(altered,changed))return false;
 RECEIPT next{8,2,6,7,8,9,10};
 if(acknowledge(a,altered,changed,next)!=STATE::REJECTED||a.revision!=1)return false;
 if(!decode(18,c)||!append(g,g.axis,27,c)||!serialize(g,w))return false;
 return acknowledge(a,g,w,next)==STATE::MATCH&&a.revision==2&&a.cells==18;
}
static_assert(fixtures());
}
