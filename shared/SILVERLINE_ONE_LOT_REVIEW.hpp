// SPDX-License-Identifier: 0BSD
#pragma once
#include "SILVERLINE_ONE_LOT.hpp"
#include "BLOCKCHANGE_PRECISION_EVIDENCE.hpp"
namespace GLONASS::SILVERLINE::ONE_LOT::REVIEW {
namespace Q=::GLONASS::BLOCKCHANGE::PRECISION;
struct WITNESS {
 P::U pr{},lot{};
 Q::GIT_ID head{};
 Q::H::Digest receipt{};
};
struct REPORT {unsigned planned{},matched{},missing{},contradicted{};};
constexpr bool review(const Q::GIT_ID (&expected)[N+1],
 const WITNESS* records,unsigned count,REPORT& out) noexcept {
 if(count>N+1||(count&&!records))return false;
 bool seen[N+1]{};
 REPORT r{};r.planned=N+1;
 for(unsigned j=0;j<count;++j){
  const auto& w=records[j];unsigned index=0;
  if(!lookup(w.pr,w.lot,index)||seen[index])return false;
  seen[index]=true;
  if(!Q::present(expected[index])||!Q::present(w.head)||!Q::present(w.receipt))++r.missing;
  else if(!Q::same(expected[index],w.head))++r.contradicted;
  else ++r.matched;
 }
 r.missing+=N+1-count;
 out=r;return true;
}
inline constexpr bool RELEASE_HOLD=true;
}
