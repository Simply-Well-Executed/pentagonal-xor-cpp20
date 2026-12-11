// SPDX-License-Identifier: 0BSD
#pragma once
#include "FEARYMID_KADGEAR_MONKEY_GRIP_LEDGER.hpp"
#include "FEARYMID_KADGEAR_VAULT_WIRE_REGRESSION.hpp"
namespace JEWLIESTLONSTAR::LOGGIJEWLA::FEARYMID::KADGEAR::MONKEY_GRIP_REGRESSION {
namespace G=MONKEY_GRIP;namespace P=G::P;namespace T=G::T;
constexpr bool fixtures() noexcept {
 P::FIXTURE f{};if(!f.init())return false;
 G::OBJECT o{};auto& x=o.value;x.key={9,8,0,1};
 x.segment.manifest=9;x.segment.count=1;
 auto& row=x.segment.rows[0];row.present=f.get(0,row.entry,row.checkpoint)==1;
 f.boundary(0,1,x.boundary);
 G::R01::WIRE legacy{},stream{};
 if(!G::R01::encode(o,legacy))return false;
 auto sink=[&](unsigned at,const unsigned char* p,unsigned n) constexpr noexcept {
  if(at!=stream.size||n>G::LIMIT-at)return false;
  for(unsigned i=0;i<n;++i)stream.bytes[at+i]=p[i];stream.size+=n;return true;
 };
 unsigned size=0;if(!G::encode_stream(o,sink,size)||
 G::R01::compare(stream,legacy)!=G::C::STATE::MATCH)return false;
 unsigned available=size;
 auto source=[&](unsigned at,unsigned char* p,unsigned n) constexpr noexcept ->unsigned {
  if(at>available||n>available-at)return 0;
  for(unsigned i=0;i<n;++i)p[i]=stream.bytes[at+i];return 1;
 };
 G::OBJECT decoded{};
 if(G::decode_stream(source,size,decoded)!=G::STATUS::MATCH||!P::same_object(x,decoded.value))return false;
 G::LEDGER l{};if(!G::initial(9,f.head(0),l))return false;
 for(unsigned i=0;i<=size;++i){
  available=i;G::PENDING pending{x.key,0,6,i,true};
  if(G::continuation(l,o,pending,i,false,true,true,source)!=
    (i<size?G::NEXT::APPEND_PENDING:G::NEXT::FLUSH_PENDING))return false;
  if(i<size&&G::continuation(l,o,pending,i,true,true,true,source)!=G::NEXT::REJECTED)return false;
 }
 available=size;G::PENDING pending{x.key,0,6,size,true};
 if(G::continuation(l,o,pending,size,true,true,true,source)!=G::NEXT::REQUALIFY)return false;
 if(G::continuation(l,o,pending,size,false,false,true,source)!=G::NEXT::HOLD)return false;
 stream.bytes[0]^=1;
 if(G::continuation(l,o,pending,size,false,true,true,source)!=G::NEXT::REJECTED)return false;
 stream.bytes[0]^=1;
 G::RECORD r{x.key,0,5,size,{6,7,8,9,10,11,12}};
 G::JOURNAL journal{};if(!G::journal_encode(r,journal))return false;
 bool corrupt=false;
 auto catalog=[&](U i,G::JOURNAL& a,G::JOURNAL& b) constexpr noexcept ->unsigned {
  if(i)return 0;a=journal;b=journal;if(corrupt)b.bytes[0]^=1;return 1;
 };
 auto open=[&](U i,unsigned at,unsigned char* p,unsigned n) constexpr noexcept ->unsigned {
  return i?2:source(at,p,n);
 };
 if(G::recover(f.head(0),9,1,1,12,catalog,open,open,4,5,l)!=G::STATUS::MATCH||
 l.next!=1||l.watermark!=12)return false;
 corrupt=true;
 return G::recover(f.head(0),9,1,1,12,catalog,open,open,4,5,l)==G::STATUS::REJECTED;
}
}
