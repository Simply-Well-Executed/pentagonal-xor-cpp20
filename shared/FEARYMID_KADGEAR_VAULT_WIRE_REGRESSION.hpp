// SPDX-License-Identifier: 0BSD
#pragma once
#include "FEARYMID_KADGEAR_VAULT_WIRE.hpp"
namespace JEWLIESTLONSTAR::LOGGIJEWLA::FEARYMID::KADGEAR::VAULT_WIRE_REGRESSION {
namespace W=VAULT_WIRE;namespace P=W::P;namespace T=W::T;
constexpr bool fixtures() noexcept {
 P::FIXTURE f{};if(!f.init())return false;
 W::LEDGER l{};l.manifest=9;l.epoch=8;l.head=f.head(0);
 for(U i=0;i<3;++i){
  W::OBJECT o{};auto& x=o.value;
  x.key={9,8,i,1};x.segment.manifest=9;x.segment.first=i;x.segment.count=1;
  auto& s=x.segment.rows[0];s.present=f.get(i,s.entry,s.checkpoint)==1;
  if(!s.present)return false;
  o.predecessor_watermark=l.watermark;
  U n=l.watermark;
  s.entry.trace={++n,++n,0,0,0,0,++n,++n,++n};
  x.boundary={9,i,1,n,l.head,{8,i+1,n,f.at(i+1)}};
  W::WIRE bytes{};W::NAME name{};
  if(!W::encode(o,bytes)||!W::name(x.key,name))return false;
  W::OBJECT decoded{};
  if(!W::decode(bytes,decoded)||!P::same_object(x,decoded.value))return false;
  auto badname=name;badname.text[0]=L'x';
  if(W::admit(l,o,P::PRESENCE::PRESENT,badname,bytes,bytes,1,2,{},true)!=W::RESULT::REJECTED)return false;
  for(unsigned j=0;j<7;++j){
   U ids[7]{};for(unsigned k=0;k<j;++k)ids[k]=n+k+1;
   P::RECEIPTS r{ids[0],ids[1],ids[2],ids[3],ids[4],ids[5],ids[6]};
   if(W::admit(l,o,P::PRESENCE::PRESENT,name,bytes,bytes,1,2,r,true)!=W::RESULT::HOLD||
      l.next!=i||l.watermark!=o.predecessor_watermark)return false;
  }
  for(unsigned j=0;j<bytes.size;++j)for(unsigned bit=0;bit<8;++bit){
   auto bad=bytes;bad.bytes[j]^=static_cast<unsigned char>(1u<<bit);
   if(W::compare(bad,bytes)!=W::C::STATE::REJECTED)return false;
  }
  if(W::admit(l,o,P::PRESENCE::PRESENT,name,bytes,bytes,1,2,
   {n+1,n+2,n+3,n+4,n+5,n+6,n+7},true)!=W::RESULT::MODEL_PUBLISHED||
   l.next!=i+1||l.watermark!=n+7)return false;
 }
 W::OBJECT gap{};auto& x=gap.value;x.key={9,8,4,1};
 x.segment.manifest=9;x.segment.first=4;x.segment.count=1;
 auto& s=x.segment.rows[0];s.present=f.get(4,s.entry,s.checkpoint)==1;
 f.boundary(4,1,x.boundary);gap.predecessor_watermark=x.boundary.before.last_receipt;
 return W::admit(l,gap,P::PRESENCE::ABSENT,{}, {}, {},1,2,{},true)==W::RESULT::HOLD;
}
// Authored reference fixtures only.
}
