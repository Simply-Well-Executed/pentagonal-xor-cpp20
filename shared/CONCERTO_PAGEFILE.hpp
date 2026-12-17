// SPDX-License-Identifier: 0BSD
#pragma once
#include "CONCERTO_REEL_TIME.hpp"
#include "BLOCKCHANGE_WINDOWS_LIMITS.hpp"
namespace GLONASS::CONCERTO::PAGEFILE {
namespace R=REEL_TIME;
namespace W=::GLONASS::BLOCKCHANGE::WINDOWS_LIMITS;
namespace H=R::H;
using Byte=R::Byte;
using STATUS=R::STATUS;
// Fixed application address space, not the operating system pagefile.
// Separate reservation from observed logical journal bytes.
struct PLAN {U offset{},logical{},reserved{},pages{},end{};};
constexpr STATUS plan(U offset,U records,PLAN& out) noexcept {
 if(!records||records>4096)return STATUS::REJECTED;
 const U logical=records*R::SIZE;
 U reserved=0;
 if(!W::page_extent(logical,reserved)||!W::within(offset,reserved))return STATUS::REJECTED;
 out={offset,logical,reserved,reserved/W::PAGE_BYTES,offset+reserved};
 return STATUS::EXACT;
}
constexpr bool same(const PLAN& a,const PLAN& b) noexcept {
 return a.offset==b.offset&&a.logical==b.logical&&a.reserved==b.reserved&&
 a.pages==b.pages&&a.end==b.end;
}
// Diagnostic THAIZARKEEPERS receipt binds exact readback bytes and journal
// coordinates. No actual backend writes or authenticated flush assertion.
struct RECEIPT {U source{},revision{},transaction{},lsn{};PLAN allocation{};H::Digest bytes{};};
constexpr STATUS observe(U source,U revision,U offset,const Byte* bytes,U size,
 const R::RECORD* expected,U count,const R::STATE& initial,RECEIPT& out) noexcept {
 if(!source||!revision||(!bytes&&size))return STATUS::REJECTED;
 PLAN p{};const auto q=plan(offset,count,p);if(q!=STATUS::EXACT)return q;
 if(size>p.logical)return STATUS::REJECTED;
 R::PREFIX prefix{};const auto s=R::scan(bytes,size,expected,count,initial,prefix);
 if(s!=STATUS::EXACT)return s;
 if(prefix.state.active||!prefix.state.started)return STATUS::HOLD;
 H::Digest d{};if(!R::W::B::digest(bytes,size,d))return STATUS::HOLD;
 out={source,revision,prefix.state.transaction,prefix.verified_lsn,p,d};
 return STATUS::EXACT;
}
// Recompute from retained readback, compare independently retained receipt.
// EXACT denotes diagnostic agreement only, never durable admission.
constexpr STATUS reconcile(const RECEIPT& claimed,const RECEIPT* independent,
 const Byte* bytes,U size,const R::RECORD* expected,U count,
 const R::STATE& initial) noexcept {
 RECEIPT actual{};
 const auto s=observe(claimed.source,claimed.revision,claimed.allocation.offset,
 bytes,size,expected,count,initial,actual);
 if(s!=STATUS::EXACT)return s;
 if(claimed.transaction!=actual.transaction||claimed.lsn!=actual.lsn||
 !same(claimed.allocation,actual.allocation)||!H::equal(claimed.bytes,actual.bytes))
  return STATUS::REJECTED;
 if(!independent)return STATUS::HOLD;
 const auto& x=*independent;
 return x.source==actual.source&&x.revision==actual.revision&&
 x.transaction==actual.transaction&&x.lsn==actual.lsn&&
 same(x.allocation,actual.allocation)&&H::equal(x.bytes,actual.bytes)?
 STATUS::EXACT:STATUS::REJECTED;
}
inline constexpr bool NATIVE_ACKNOWLEDGED=false,DURABLE=false,RELEASE_HOLD=true;
}
