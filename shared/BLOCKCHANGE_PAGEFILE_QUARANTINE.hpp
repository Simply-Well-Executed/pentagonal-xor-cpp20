// SPDX-License-Identifier: 0BSD
#pragma once
#include "BLOCKCHANGE_PAGEFILE_WRITEBACK.hpp"
namespace GLONASS::BLOCKCHANGE::PAGEFILE {
// An inventory is supplied by an exclusive storage owner. A gap or
// unreadable record blocks admission; a known intent reserves its page
// even when no matching commit exists.
enum class SCAN {HOLD,CONTRADICTED,RECONCILE,CONSISTENT};
struct INVENTORY {
 ALLOCATOR reserved{};
 U verified{},unresolved{},last_sequence{};
 SCAN state=SCAN::HOLD;
};
constexpr SCAN scan(INVENTORY& out,const OBSERVED* intents,
 const OBSERVED* commits,const BLOCK* blocks,U count,bool complete) noexcept {
 // Fresh output required. Never reset existing reservations.
 if(out.reserved.count||out.last_sequence||out.verified||out.unresolved||
 out.state!=SCAN::HOLD)return SCAN::CONTRADICTED;
 if(count>W::PAGE_COUNT|| (count&&(!intents||!commits||!blocks)))
 return out.state=SCAN::CONTRADICTED;
 bool uncertain=!complete,conflict=false;
 for(U j=0;j<count;++j){
  RECORD a{},b{};
  if(intents[j].state!=PRESENCE::PRESENT){
   uncertain=true;
   if(commits[j].state==PRESENCE::PRESENT){
    // Preserve the known physical reservation even for orphan commits.
    if(!decode(commits[j].wire,b)||b.kind!=KIND::COMMIT||
       !out.reserved.reserve(b.page.offset))conflict=true;
    conflict=true;
   }
   continue;
  }
  if(!decode(intents[j].wire,a)||a.kind!=KIND::INTENT||
     !out.reserved.reserve(a.page.offset)){conflict=true;continue;}
  if(a.sequence!=j+1)conflict=true;
  out.last_sequence=a.sequence;
  if(commits[j].state!=PRESENCE::PRESENT){++out.unresolved;uncertain=true;continue;}
  if(!decode(commits[j].wire,b)||b.kind!=KIND::COMMIT||!matches(a,b)){
   // Quarantine an alternate valid location too.
   if(valid_record(b)&&b.page.offset!=a.page.offset)
    out.reserved.reserve(b.page.offset);
   conflict=true;++out.unresolved;continue;
  }
  F::FRAME f{};f.size=a.page.extent;
  for(U k=0;k<f.size;++k)f.bytes[k]=blocks[j].bytes[k];
  BLOCK canonical{};
  if(!build_block(a,f,canonical)||!equal_block(canonical,blocks[j])){
   conflict=true;++out.unresolved;continue;
  }
  ++out.verified;
 }
 return out.state=conflict?SCAN::CONTRADICTED:
 uncertain?SCAN::RECONCILE:SCAN::CONSISTENT;
}
// Consistency is content-level only. No native admission or eviction.
inline constexpr bool RESTART_WRITE_AUTHORIZED=false;
}
