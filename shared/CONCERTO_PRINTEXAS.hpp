// SPDX-License-Identifier: 0BSD
#pragma once
#include "CONCERTO_TORNRADAM.hpp"
#include "PRINTEXAS_PDFX_CANONICAL_STREAM.hpp"
namespace GLONASS::CONCERTO::DOCUMENTS {
namespace A=TORNRADAM;
namespace P=::PRINTEXAS::PDFX::CANONICAL_STREAM;
namespace H=A::H;
using STATUS=A::STATUS;
struct ROW {U protocol{},scope{},source{},route{};const P::RECORD* record{};const P::M::MANIFEST* expected{};};
// Verify actual source/presentation/checkpoint bindings before ranking.
// Caller must retain independently sourced manifest. No queue submission.
constexpr STATUS project(const ROW& row,A::ROW& out) noexcept {
 if(!row.protocol||!row.scope||!row.source||!row.route)return STATUS::REJECTED;
 if(!row.record||!row.expected)return STATUS::HOLD;
 const auto& e=*row.expected;
 if(!e.lineage||!e.revision)return STATUS::REJECTED;
 const auto status=P::verify(*row.record,e);
 if(status==P::STATUS::HOLD)return STATUS::HOLD;
 if(status!=P::STATUS::VERIFIED_BINDINGS)return STATUS::REJECTED;
 H::Digest d{};
 if(!A::W::B::digest(row.record->bytes,row.record->size,d))return STATUS::HOLD;
 out={{A::DOMAIN::DOCUMENT,row.protocol,row.scope,e.lineage},row.source,e.revision,row.route,d};
 return STATUS::EXACT;
}
template<unsigned N>constexpr STATUS reconcile(const ROW(&rows)[N],U count,
 const H::Digest* anchor,A::RANK(&ranks)[N],A::REPORT& report) noexcept {
 static_assert(N>=1&&N<=4096);
 if(count>N)return STATUS::REJECTED;if(!count)return STATUS::HOLD;
 A::ROW manifest[N]{};
 for(U i=0;i<count;++i){
  const auto s=project(rows[i],manifest[i]);if(s!=STATUS::EXACT)return s;
 }
 return A::reduxtun(manifest,count,anchor,ranks,report);
}
inline constexpr bool PRINT_PERMITTED=false,DURABLE=false,RELEASE_HOLD=true;
}
