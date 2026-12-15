// SPDX-License-Identifier: 0BSD
#pragma once
#include "BLOCKCHANGE_PAGEFILE_NATIVE_BATCH.hpp"
namespace GLONASS::BLOCKCHANGE::PAGEFILE {
enum class ROW_STATE {MISSING,UNRESOLVED,CONTRADICTED,VERIFIED};
struct BATCH_SCAN {
 ALLOCATOR reserved{};
 KEY keys[NATIVE::BATCH_LIMIT]{};
 ROW_STATE rows[NATIVE::BATCH_LIMIT]{};
 U key_count{},verified{},prefix{},seen{};
 bool uncertain=false,conflict=false;
 constexpr bool reserve_key(const RECORD& r) noexcept {
  bool ok=reserved.reserve(r.page.offset);
  for(U j=0;j<key_count;++j)if(T::same(keys[j],r.page.key)){conflict=true;return false;}
  if(key_count==NATIVE::BATCH_LIMIT){conflict=true;return false;}
  keys[key_count++]=r.page.key;
  if(!ok)conflict=true;
  return ok;
 }
 // One observation per sequence, including gaps. Continue after failures.
 constexpr void observe(U sequence,const OBSERVED& i,const OBSERVED& c,
 const BLOCK* block) noexcept {
  if(seen>=NATIVE::BATCH_LIMIT||sequence!=seen+1){conflict=true;return;}
  auto& row=rows[seen++];
  RECORD a{},b{};
  const bool ai=i.state==PRESENCE::PRESENT&&decode(i.wire,a)&&a.kind==KIND::INTENT;
  const bool bc=c.state==PRESENCE::PRESENT&&decode(c.wire,b)&&b.kind==KIND::COMMIT;
  bool bad=false;
  if(ai&&!reserve_key(a))bad=true;
  if(bc&&(!ai||!matches(a,b))){
   if(!ai||a.page.offset!=b.page.offset)reserve_key(b);
   bad=true;
  }
  if((i.state==PRESENCE::PRESENT&&!ai)||(c.state==PRESENCE::PRESENT&&!bc))bad=true;
  if((ai&&a.sequence!=sequence)||(bc&&b.sequence!=sequence))bad=true;
  if(bad){row=ROW_STATE::CONTRADICTED;conflict=true;return;}
  if(!ai||!bc||!block){
   row=ai&&c.state==PRESENCE::MISSING?ROW_STATE::UNRESOLVED:ROW_STATE::MISSING;
   uncertain=true;return;
  }
  F::FRAME f{};f.size=a.page.extent;
  for(U j=0;j<f.size;++j)f.bytes[j]=block->bytes[j];
  BLOCK expected{};
  if(!build_block(a,f,expected)||!equal_block(expected,*block)){
   row=ROW_STATE::CONTRADICTED;conflict=true;return;
  }
  row=ROW_STATE::VERIFIED;++verified;
  if(!conflict&&!uncertain&&prefix+1==sequence)++prefix;
 }
 constexpr SCAN result(bool complete) const noexcept {
  return conflict?SCAN::CONTRADICTED:
   (!complete||uncertain||!seen)?SCAN::RECONCILE:SCAN::CONSISTENT;
 }
};
}
