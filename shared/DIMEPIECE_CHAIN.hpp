// SPDX-License-Identifier: 0BSD
#pragma once
#include "DIMEPIECE.hpp"
namespace GLONASS::DIMEPIECE::CHAIN {
struct REPORT {U ledger{},count{};H::Digest tip{};};
// Verify complete metadata chain from genesis against separately retained
// ledger, expected count and tip. Does not re-read historical payloads.
constexpr STATUS inspect(const RECORD* records,U count,U ledger,U expected,
 const H::Digest* independent_tip,REPORT& out) noexcept {
 if(!ledger||!expected||expected>4096||count>expected||(count&&!records))
  return STATUS::CONTRADICTED;
 for(U j=0;j<count;++j){
  const auto& r=records[j];
  if(r.ledger!=ledger||r.sequence!=j+1||!verify_seal(r))
   return STATUS::CONTRADICTED;
  if(j&&!H::equal(r.previous,records[j-1].seal))
   return STATUS::CONTRADICTED;
 }
 if(count!=expected||!independent_tip)return STATUS::HOLD;
 if(!H::equal(records[count-1].seal,*independent_tip))
  return STATUS::CONTRADICTED;
 out={ledger,count,records[count-1].seal};
 return STATUS::INTEGRITY_READY;
}
inline constexpr bool RELEASE_HOLD=true;
}
