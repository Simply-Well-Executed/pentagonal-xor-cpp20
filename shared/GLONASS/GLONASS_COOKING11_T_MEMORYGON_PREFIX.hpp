/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_COOKING11_T_REEL_RECOVERY.hpp"
namespace GLONASS::COOKING11::T::REEL_TIME::RECOVERY::PREFIX {
namespace V=::GLONASS::COOKING11::T::REEL_TIME::RECOVERY;
namespace T=V::T;
namespace C=V::C;
namespace J=T::J;
using U=V::U;
inline constexpr unsigned FRAME=T::M::SPARSE::CAPACITY;
inline constexpr bool RELEASE_HOLD=true;
enum class TAIL:unsigned { NONE,PARTIAL_MATCH,PARTIAL_CONFLICT,UNEXPECTED };
enum class STATUS:unsigned { HOLD,VERIFIED,REJECTED };
struct REPORT {
 unsigned complete{},verified{},tail_bytes{};
 U verified_lsn{};
 TAIL tail{};
 STATUS status{STATUS::HOLD};
};
// Exact reference manifest is independently supplied, including the intended
// next record if a partial tail is present. No resynchronization or truncation.
template<unsigned N,unsigned B> constexpr REPORT SCAN(
 const J::U8 (&bytes)[B],unsigned length,const V::ITEM (&expected)[N],
 unsigned count,C::CONTEXT c,const T::ESSENCE& e,T::G::CLOCK origin,U base) noexcept {
 REPORT r{};r.verified_lsn=base;
 if(length>B||count>N||!C::VALID(c)){
  r.status=STATUS::REJECTED;return r;
 }
 r.complete=length/FRAME;r.tail_bytes=length%FRAME;
 if(r.complete>count||(r.complete==count&&r.tail_bytes)){
  r.tail=TAIL::UNEXPECTED;r.status=STATUS::REJECTED;return r;
 }
 V::R::JOURNAL<N+2> journal(e,c.binding,origin,c.transaction,base);
 bool missing=false,bad=false;
 for(unsigned i=0;i<r.complete;++i){
  const auto& x=expected[i];
  const auto packed=C::PACK(c,x.expected);
  bool exact=packed.status==J::STATUS::PASS&&packed.wire.length==FRAME;
  for(unsigned k=0;k<FRAME;++k)
   if(bytes[i*FRAME+k]!=packed.wire.bytes[k])exact=false;
  const auto v=J::PENTAGONAL_XAND(x.evidence);
  const auto replay=journal.REPLAY(x.expected);
  if(!exact||v==J::STATUS::REJECTED||replay!=V::R::RESULT::ACCEPTED)bad=true;
  if(v!=J::STATUS::PASS)missing=true;
  if(!bad&&!missing){++r.verified;r.verified_lsn=x.expected.lsn;}
 }
 if(r.tail_bytes){
  const auto& x=expected[r.complete];
  const auto packed=C::PACK(c,x.expected);
  bool exact=packed.status==J::STATUS::PASS&&packed.wire.length==FRAME;
  for(unsigned k=0;k<r.tail_bytes;++k)
   if(bytes[r.complete*FRAME+k]!=packed.wire.bytes[k])exact=false;
  const auto v=J::PENTAGONAL_XAND(x.evidence);
  if(!exact||v==J::STATUS::REJECTED||
     journal.REPLAY(x.expected)!=V::R::RESULT::ACCEPTED){
   r.tail=TAIL::PARTIAL_CONFLICT;bad=true;
  }else r.tail=TAIL::PARTIAL_MATCH;
 }
 r.status=bad?STATUS::REJECTED:
 (!missing&&!r.tail_bytes&&r.complete==count&&count?STATUS::VERIFIED:STATUS::HOLD);
 return r;
}
// Explicit prefix-only reconstruction. A matching torn tail is retained by
// caller; no claim of full recovery or durability. A conflicting tail blocks.
template<unsigned N,unsigned B> constexpr STATUS RECONSTRUCT(
 T::STATE& out,const J::U8 (&bytes)[B],unsigned length,
 const V::ITEM (&expected)[N],unsigned count,C::CONTEXT c,
 const T::ESSENCE& e,T::G::CLOCK origin,U base) noexcept {
 const auto report=SCAN(bytes,length,expected,count,c,e,origin,base);
 if(report.status==STATUS::REJECTED)return STATUS::REJECTED;
 if(!report.verified)return STATUS::HOLD;
 V::R::JOURNAL<N+2> journal(e,c.binding,origin,c.transaction,base);
 for(unsigned i=0;i<report.verified;++i)
  if(journal.REPLAY(expected[i].expected)!=V::R::RESULT::ACCEPTED)return STATUS::REJECTED;
 out=journal.STATE();
 return report.status; // HOLD may publish verified prefix only by explicit API
}
static_assert(FRAME==195);
}
