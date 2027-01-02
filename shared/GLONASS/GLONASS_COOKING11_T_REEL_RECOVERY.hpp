/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_COOKING11_T_REEL_CUSTODY.hpp"
namespace GLONASS::COOKING11::T::REEL_TIME::RECOVERY {
namespace R=::GLONASS::COOKING11::T::REEL_TIME;
namespace C=R::CUSTODY;
namespace T=::GLONASS::COOKING11::T;
using U=R::U;
inline constexpr bool RELEASE_HOLD=true;
enum class PHASE:unsigned { EMPTY,ACTIVE,COMMITTED,ABORTED };
enum class STATUS:unsigned { HOLD,READY,REJECTED,COMPLETE };
struct ANALYSIS {
 PHASE phase{};U last{},savepoint{},begin{};unsigned seam{},count{};
 STATUS status{STATUS::HOLD};
};
struct ITEM {R::RECORD expected{};T::M::SPARSE::WIRE wire{};T::J::EVIDENCE evidence{};};
// All prefix records are checked, including later contradictions after a
// missing witness. Independent expected records are required, not inferred.
template<unsigned N> constexpr ANALYSIS ANALYZE(const ITEM (&items)[N],unsigned count,
 C::CONTEXT c,const T::ESSENCE& essence,T::G::CLOCK origin,U base) noexcept {
 ANALYSIS a{};
 if(count>N||!C::VALID(c)){a.status=STATUS::REJECTED;return a;}
 R::JOURNAL<N+2> journal(essence,c.binding,origin,c.transaction,base);
 bool missing=false;
 for(unsigned i=0;i<count;++i){
  R::RECORD decoded{};const auto& item=items[i];
  const auto v=C::VERIFY(item.wire,c,item.expected,item.evidence,decoded);
  if(v==T::J::STATUS::REJECTED||journal.REPLAY(item.expected)!=R::RESULT::ACCEPTED){
   a.status=STATUS::REJECTED;return a;
  }
  missing|=v!=T::J::STATUS::PASS;
  const auto& r=item.expected;
  a.last=r.lsn;a.seam=r.after;++a.count;
  switch(r.op){
   case R::OP::BEGIN:a.begin=r.lsn;a.phase=PHASE::ACTIVE;break;
   case R::OP::SAVEPOINT:a.savepoint=r.lsn;break;
   case R::OP::COMMIT:a.phase=PHASE::COMMITTED;break;
   case R::OP::ABORT:a.phase=PHASE::ABORTED;break;
   default:break;
  }
 }
 a.status=missing||!count?STATUS::HOLD:STATUS::READY;return a;
}
// REDO builds a fresh candidate. Output state is published only after the
// complete prefix is verified. No external effects are replayed.
template<unsigned N> constexpr STATUS REDO(T::STATE& out,const ITEM (&items)[N],unsigned count,
 C::CONTEXT c,const T::ESSENCE& e,T::G::CLOCK origin,U base) noexcept {
 const auto a=ANALYZE(items,count,c,e,origin,base);
 if(a.status!=STATUS::READY)return a.status;
 R::JOURNAL<N+2> j(e,c.binding,origin,c.transaction,base);
 for(unsigned i=0;i<count;++i)
  if(j.REPLAY(items[i].expected)!=R::RESULT::ACCEPTED)return STATUS::REJECTED;
 out=j.STATE();return STATUS::COMPLETE;
}
// Full loser-transaction rollback, not savepoint resume. One append-only
// ABORT record represents exact logical restoration to origin in R01.
template<unsigned N> constexpr STATUS UNDO(R::RECORD& proposed,const ITEM (&items)[N],unsigned count,
 C::CONTEXT c,const T::ESSENCE& e,T::G::CLOCK origin,U base) noexcept {
 const auto a=ANALYZE(items,count,c,e,origin,base);
 if(a.status!=STATUS::READY)return a.status;
 if(a.phase==PHASE::COMMITTED||a.phase==PHASE::ABORTED)return STATUS::COMPLETE;
 if(a.phase!=PHASE::ACTIVE)return STATUS::HOLD;
 R::JOURNAL<N+2> j(e,c.binding,origin,c.transaction,base);
 for(unsigned i=0;i<count;++i)
  if(j.REPLAY(items[i].expected)!=R::RESULT::ACCEPTED)return STATUS::REJECTED;
 const auto r=j.ABORT();
 if(r==R::RESULT::HOLD)return STATUS::HOLD;
 if(r!=R::RESULT::ACCEPTED||!j.READ(count,proposed))return STATUS::REJECTED;
 return STATUS::READY; // proposal, not persisted
}
// Explicit savepoint intent must survive separately from the interrupted
// compensation. Prefix tail is bound by exact LSN and target. A retry after
// the compensation has already been retained returns COMPLETE, no new record.
struct INTENT {C::CONTEXT context{};U tail{},target{};T::J::WITNESS evidence{};};
template<unsigned N> constexpr STATUS RESUME(R::RECORD& proposed,const ITEM (&items)[N],unsigned count,
 C::CONTEXT c,const T::ESSENCE& e,T::G::CLOCK origin,U base,INTENT intent) noexcept {
 const auto a=ANALYZE(items,count,c,e,origin,base);
 if(a.status==STATUS::REJECTED||!C::SAME_CONTEXT(c,intent.context)||
 !intent.tail||!intent.target||intent.target>=intent.tail||
 static_cast<unsigned>(intent.evidence)>1)return STATUS::REJECTED;
 if(a.status!=STATUS::READY||intent.evidence!=T::J::WITNESS::VERIFIED)return STATUS::HOLD;
 if(a.phase!=PHASE::ACTIVE)return STATUS::REJECTED;
 if(a.last!=intent.tail){
  const auto& tail=items[count-1].expected;
  if(tail.op==R::OP::COMPENSATE&&tail.previous==intent.tail&&tail.target==intent.target)
   return STATUS::COMPLETE;
  return STATUS::REJECTED;
 }
 if(a.savepoint!=intent.target||a.seam<=T::MID)return STATUS::REJECTED;
 R::JOURNAL<N+2> j(e,c.binding,origin,c.transaction,base);
 for(unsigned i=0;i<count;++i)
  if(j.REPLAY(items[i].expected)!=R::RESULT::ACCEPTED)return STATUS::REJECTED;
 const auto r=j.ROLLBACK(intent.target);
 if(r==R::RESULT::HOLD)return STATUS::HOLD;
 if(r!=R::RESULT::ACCEPTED||!j.READ(count,proposed))return STATUS::REJECTED;
 return STATUS::READY; // append must be performed and verified by caller
}
}
