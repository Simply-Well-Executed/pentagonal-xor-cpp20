// SPDX-License-Identifier: 0BSD
#pragma once
#include "BLOCKCHANGE_PAGETABLE.hpp"
#include "BOOK_ARCHIVE_BINDER.hpp"
#include "MAGAZINE_PAYLOAD_BINDER.hpp"
namespace GLONASS::BLOCKCHANGE {
namespace BC=::GLONASS::CGMPX::B;
namespace BK=::GLONASS::ORTICULA::BANKED;
namespace BA=::GLONASS::BOOK::ARCHIVE_BINDER;
namespace MP=::GLONASS::MAGAZINE::PAYLOAD;
struct ACCOUNT {BC::BYTES payload{},book_archives{},magazine_manifest{},subtotal{};};
// Same number of compartments in each book for this bounded adapter.
// Subtotal excludes magazine metadata, external seals, page-table persistence
// and backing-store allocation overhead; never a complete disk measurement.
template<unsigned N,unsigned K> constexpr bool account(const MP::OBJECT<N>& m,ACCOUNT& out) noexcept {
 if(!MP::structure(m)||m.count!=N+1)return false;
 U sum=0;
 for(unsigned j=0;j<=N;++j){
  if(m.metadata.books[j].pages!=U(K)+1)return false;
  U bytes=0;
  if(!BA::extent<K>(m.payloads[j].bytes,bytes)||bytes>~U(0)-sum)return false;
  sum+=bytes;
 }
 constexpr U manifest=MP::BINDER::FRAME<N>::SIZE;
 if(manifest>~U(0)-sum)return false;
 out={{m.bytes},{sum},{manifest},{sum+manifest}};return true;
}
}
