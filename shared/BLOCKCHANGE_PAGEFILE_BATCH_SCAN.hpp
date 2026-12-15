// SPDX-License-Identifier: 0BSD
#pragma once
#include "BLOCKCHANGE_PAGEFILE_NATIVE_BATCH.hpp"
namespace GLONASS::BLOCKCHANGE::PAGEFILE {
struct BATCH_SCAN {
 ALLOCATOR reserved{};
 KEY keys[NATIVE::BATCH_LIMIT]{};
 U key_count{},verified{},prefix{},seen{};
 bool uncertain=false,conflict=false;
 constexpr void reserve_key(const RECORD& r) noexcept {
  if(!reserved.reserve(r.page.offset))conflict=true;
  for(U j=0;j<key_count;++j)if(T::same(keys[j],r.page.key)){conflict=true;return;}
  if(key_count==NATIVE::BATCH_LIMIT){conflict=true;return;}
  keys[key_count++]=r.page.key;
 }
 // One observation per sequence, including gaps. Continue after failures.
 constexpr void observe(U sequence,const OBSERVED& i,const OBSERVED& c,
 const BLOCK* block) noexcept {
  if(seen>=NATIVE::BATCH_LIMIT||sequence!=seen+1){conflict=true;return;}
  ++seen;
  RECORD a{},b{};
  const bool ai=i.state==PRESENCE::PRESENT&&decode(i.wire,a)&&a.kind==KIND::INTENT;
  const bool bc=c.state==PRESENCE::PRESENT&&decode(c.wire,b)&&b.kind==KIND::COMMIT;
  if(ai)reserve_key(a);
  if(bc&&(!ai||!matches(a,b))){
   if(!ai||a.page.offset!=b.page.offset)reserve_key(b);
   conflict=true;
  }
  if((i.state==PRESENCE::PRESENT&&!ai)||(c.state==PRESENCE::PRESENT&&!bc))conflict=true;
  if((ai&&a.sequence!=sequence)||(bc&&b.sequence!=sequence))conflict=true;
  if(!ai||!bc||!block){uncertain=true;return;}
  if(!matches(a,b))return;
  F::FRAME f{};f.size=a.page.extent;
  for(U j=0;j<f.size;++j)f.bytes[j]=block->bytes[j];
  BLOCK expected{};
  if(!build_block(a,f,expected)||!equal_block(expected,*block)){conflict=true;return;}
  ++verified;
  if(!conflict&&!uncertain&&prefix+1==sequence)++prefix;
 }
 constexpr SCAN result(bool complete) const noexcept {
  return conflict?SCAN::CONTRADICTED:
   (!complete||uncertain||!seen)?SCAN::RECONCILE:SCAN::CONSISTENT;
 }
};
}
