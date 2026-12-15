// SPDX-License-Identifier: 0BSD
#pragma once
#include "BLOCKCHANGE_PAGEFILE_BATCH_SCAN.hpp"
#include "ALLISEE_QJECTS.hpp"
namespace GLONASS::BLOCKCHANGE::PAGEFILE::ACCOUNTING {
namespace Q=::GLONASS::ALLISEE::ODBD::LOT21::QJECTS;
struct ROW {U ordinal{};Q::CLASS classification=Q::CLASS::QUARENTINE;};
struct LEDGER {
 Q::ACCOUNT account{};
 U reserved_bytes{},verified_prefix{};
 bool complete=false;
};
// Classify explicit observations, not absent capacity. A consistent batch
// establishes content agreement only. Contradicted/incomplete inventories
// cannot be promoted by accounting.
constexpr Q::CLASS classify(PRESENCE intent,PRESENCE commit,bool conflict,
 bool verified) noexcept {
 if(conflict)return Q::CLASS::QUANDRY;
 if(intent!=PRESENCE::PRESENT||commit==PRESENCE::UNREADABLE)return Q::CLASS::QUARENTINE;
 if(commit==PRESENCE::MISSING)return Q::CLASS::QUAGMIRE;
 return verified?Q::CLASS::ACCEPTED:Q::CLASS::QUARENTINE;
}
constexpr bool reconcile(const BATCH_SCAN& scan,const ROW* rows,U count,
 bool complete,LEDGER& out) noexcept {
 if(count!=scan.seen||count>NATIVE::BATCH_LIMIT||(count&&!rows)||
 scan.reserved.count>W::PAGE_COUNT||scan.prefix>scan.verified||
 scan.verified>count)return false;
 LEDGER l{};
 for(U j=0;j<count;++j)
  if(rows[j].ordinal!=j+1||!l.account.add(rows[j].classification))return false;
 if(!l.account.conserved()||l.account.accepted!=scan.verified)return false;
 if(scan.conflict&&!l.account.quandries)return false;
 if(scan.uncertain&&l.account.accepted==count)return false;
 l.reserved_bytes=scan.reserved.count*W::PAGE_BYTES;
 l.verified_prefix=scan.prefix;
 l.complete=complete&&count!=0;
 if(scan.result(complete)==SCAN::CONSISTENT&&l.account.accepted!=count)return false;
 out=l;return true;
}
// Canonical projection from scanner-derived row outcomes. The caller cannot
// supply a classification independently of the observation.
constexpr Q::CLASS classify(ROW_STATE state) noexcept {
 switch(state){
 case ROW_STATE::VERIFIED:return Q::CLASS::ACCEPTED;
 case ROW_STATE::UNRESOLVED:return Q::CLASS::QUAGMIRE;
 case ROW_STATE::CONTRADICTED:return Q::CLASS::QUANDRY;
 default:return Q::CLASS::QUARENTINE;
 }
}
constexpr bool derive(const BATCH_SCAN& scan,bool complete,LEDGER& out) noexcept {
 if(scan.seen>NATIVE::BATCH_LIMIT)return false;
 ROW rows[NATIVE::BATCH_LIMIT]{};
 for(U j=0;j<scan.seen;++j)rows[j]={j+1,classify(scan.rows[j])};
 return reconcile(scan,rows,scan.seen,complete,out);
}
inline constexpr bool RELEASE_HOLD=true;
}
