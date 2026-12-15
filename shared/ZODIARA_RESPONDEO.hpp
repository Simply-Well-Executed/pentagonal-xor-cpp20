// SPDX-License-Identifier: 0BSD
#pragma once
#include "ZODIARA_QUAERO.hpp"
namespace GLONASS::ZODIARA::RESPONDEO {
// Caller provides trusted snapshot and original query. IDs alone are not
// authentication. Verify completeness, order, source slots and full row data.
template<unsigned N> constexpr bool verify(const QUAERO::SNAPSHOT<N>& db,
 const KERNEL& query,const QUAERO::ANSWER<N>& a) noexcept {
 if(!a.ready||!db.id()||a.snapshot!=db.id()||a.revision!=db.revision()||
 !ZODIARA::verify(query)||!ZODIARA::verify(a.query)||query.length!=a.query.length||
 a.count>N||a.examined>db.size()||a.excluded!=db.size()-a.examined||
 a.count>a.examined||a.unknown>a.examined-a.count)return false;
 for(unsigned i=0;i<query.length;++i)if(query.source[i]!=a.query.source[i])return false;
 unsigned hits=0,unknown=0;
 for(unsigned i=0;i<db.size();++i){
  QUAERO::HIT h{};if(!db.get(i,h))return false;
  const auto t=ZODIARA::evaluate(query,h.row);
  if(t==TRUTH::UNKNOWN)++unknown;
  if(t==TRUTH::TRUE_VALUE){
   if(hits>=a.count)return false;
   const auto& got=a.hit[hits++];
   if(got.sorted!=h.sorted||got.slot!=h.slot||!S::valid(got.row)||!S::equal(got.row,h.row))return false;
  }
 }
 if(hits!=a.count||unknown!=a.unknown)return false;
 // Reconcile claimed route metadata with the deterministic executor.
 // Full scan above is the independent completeness check.
 QUAERO::ANSWER<N> expected{};
 if(!db.execute(query,expected))return false;
 return a.route==expected.route&&a.prefix_dimensions==expected.prefix_dimensions&&
 a.examined==expected.examined&&a.excluded==expected.excluded;
}
}
