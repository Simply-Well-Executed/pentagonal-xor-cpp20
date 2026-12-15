// SPDX-License-Identifier: 0BSD
#pragma once
#include "BLOCKCHANGE_DIMEPIECE_RECEIPT.hpp"
#include "BLOCKCHANGE_INTEGRITY.hpp"
namespace GLONASS::BLOCKCHANGE::PAGEFILE::PERSISTENCE::COREAO {
namespace C=CUSTODY;
namespace D=C::D;
namespace A=ARCHIVE;
// Detached review against original scan and separately retained custody seal.
// No test execution or authentication is inferred from a reference.
struct REPORT {STATUS state=STATUS::HOLD;bool accounting=false,custody=false;};
constexpr REPORT review(const OBSERVATION& o,const BATCH_SCAN& scan,
 bool complete,const C::BINDING& binding,const D::RECORD& record,
 const D::RECORD* prior,const H::Digest* independent,
 const D::T::WITNESS (&w)[7],D::T::FOLD fold) noexcept {
 REPORT r{};
 ACCOUNTING::LEDGER ledger{};
 if(!A::valid(o)||!ACCOUNTING::derive(scan,complete,ledger)){
  r.state=STATUS::CONTRADICTED;return r;
 }
 const auto& a=ledger.account;const auto& b=o.ledger.account;
 if(a.observed!=b.observed||a.accepted!=b.accepted||
 a.quarentines!=b.quarentines||a.quagmires!=b.quagmires||a.quandries!=b.quandries||
 ledger.reserved_bytes!=o.ledger.reserved_bytes||
 ledger.verified_prefix!=o.ledger.verified_prefix||
 ledger.complete!=o.ledger.complete||scan.result(complete)!=o.receipt.inventory){
  r.state=STATUS::CONTRADICTED;return r;
 }
 r.accounting=true;
 const auto s=C::inspect(o,binding,record,prior,independent,w,fold);
 if(s==D::STATUS::CONTRADICTED||o.qualification==STATUS::CONTRADICTED){
  r.state=STATUS::CONTRADICTED;return r;
 }
 r.custody=s==D::STATUS::INTEGRITY_READY;
 return r;
}
inline constexpr bool RELEASE_HOLD=true;
}
