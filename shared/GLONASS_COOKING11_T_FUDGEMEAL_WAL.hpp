/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_COOKING11_T_RECOVERY_COORDINATOR.hpp"
namespace GLONASS::COOKING11::T::FUDGEMEAL::WAL {
namespace Q=::GLONASS::COOKING11::T::REEL_TIME::RECOVERY::COORDINATOR;
namespace T=Q::T;namespace C=Q::C;namespace D=Q::D;namespace R=Q::R;namespace J=Q::J;
using U=Q::U;
inline constexpr bool RELEASE_HOLD=true;
enum class STATUS:unsigned { HOLD,REJECTED,MODEL_READY };
struct REQUEST {
 C::CONTEXT context{};U required_lsn{};
 T::FUDGEMEAL::WRAPPER midpoint{};
};
struct REPORT {
 STATUS status{STATUS::HOLD};U claimed{};
 bool native_write_permitted{false};
};
// Recompute from observed bytes and ordered receipts on every admission.
// The only admitted write candidate is the midpoint after retained compensation.
// No actual native write permission is issued by this model.
template<unsigned N,unsigned B,unsigned A> constexpr REPORT ADMIT(
 const REQUEST& write,const J::U8 (&bytes)[B],unsigned length,
 const Q::V::ITEM (&manifest)[N],unsigned count,const C::ACK (&acks)[A],
 unsigned ack_count,C::CONTEXT context,const T::ESSENCE& essence,
 T::G::CLOCK origin,U base,D::REQUEST request,const D::RECEIPT& intent,
 const J::EVIDENCE& evidence) noexcept {
 REPORT r{};r.claimed=base;
 if(!C::SAME_CONTEXT(write.context,context)||!D::VALID(request)||
 !C::SAME_CONTEXT(request.context,context)||write.required_lsn!=request.tail+1||
 write.required_lsn<=base){r.status=STATUS::REJECTED;return r;}
 // Independently validate requested bytes even when log admission is incomplete.
 T::STATE candidate{};
 const auto decoded=T::FUDGEMEAL::REVEAL(candidate,write.midpoint,essence,
 context.binding,origin,evidence);
 if(decoded==T::K::STATUS::REJECTED){r.status=STATUS::REJECTED;return r;}
 Q::OUTPUT out{};
 const auto q=Q::COORDINATE(out,bytes,length,manifest,count,acks,ack_count,
 context,essence,origin,base,request,intent,evidence);
 r.claimed=q.claimed;
 if(q.status==Q::STATUS::REJECTED){r.status=STATUS::REJECTED;return r;}
 if(q.status!=Q::STATUS::RECONCILED||decoded!=T::K::STATUS::PASS||
 r.claimed<write.required_lsn)return r;
 if(r.claimed!=write.required_lsn||out.has_proposal||out.state.seam!=T::MID||
 candidate.seam!=T::MID||!T::SAME_CLOCK(candidate.clock,out.state.clock)){
  r.status=STATUS::REJECTED;return r;
 }
 for(unsigned i=0;i<T::FUDGEMEAL::SIZE;++i)
  if(write.midpoint.bytes[i]!=out.midpoint.bytes[i]){
   r.status=STATUS::REJECTED;return r;
  }
 r.status=STATUS::MODEL_READY;return r;
}
inline constexpr D::H::SAVE_STATUS NATIVE_PERSISTENCE=D::H::SAVE_STATUS::NATIVE_IO_NOT_IMPLEMENTED;
}
