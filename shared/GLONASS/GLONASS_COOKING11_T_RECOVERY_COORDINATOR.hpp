/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_COOKING11_T_ROLLBACK_INTENT.hpp"
namespace GLONASS::COOKING11::T::REEL_TIME::RECOVERY::COORDINATOR {
namespace D=::GLONASS::COOKING11::T::REEL_TIME::RECOVERY::DURABLE_INTENT;
namespace P=::GLONASS::COOKING11::T::REEL_TIME::RECOVERY::PREFIX;
namespace T=D::T;namespace V=D::V;namespace C=D::C;namespace R=D::R;namespace J=D::J;
using U=D::U;
inline constexpr bool RELEASE_HOLD=true;
enum class STATUS:unsigned { HOLD,PROPOSED,REJECTED,RECONCILED };
struct REPORT {STATUS status{STATUS::HOLD};P::REPORT prefix{};U claimed{};};
struct OUTPUT {T::STATE state{};R::RECORD proposal{};T::FUDGEMEAL::WRAPPER midpoint{};bool has_proposal{};};
template<unsigned N,unsigned B,unsigned A> constexpr REPORT COORDINATE(
 OUTPUT& out,const J::U8 (&bytes)[B],unsigned length,const V::ITEM (&manifest)[N],
 unsigned count,const C::ACK (&acks)[A],unsigned ack_count,C::CONTEXT context,
 const T::ESSENCE& essence,T::G::CLOCK origin,U base,D::REQUEST request,
 const D::RECEIPT& intent,const J::EVIDENCE& evidence) noexcept {
 REPORT r{};r.claimed=base;
 r.prefix=P::SCAN(bytes,length,manifest,count,context,essence,origin,base);
 const auto gate=D::ADMIT(intent,request,evidence);
 if(r.prefix.status==P::STATUS::REJECTED||gate==J::STATUS::REJECTED||
 !C::SAME_CONTEXT(request.context,context)||ack_count>A||ack_count>r.prefix.complete||
 request.tail<=base){r.status=STATUS::REJECTED;return r;}
 C::WATERMARK watermark(context,base);
 bool gap=false;
 // Check all observed ACKs with an independent structural chain. A missing
 // claim stops the admitted watermark, but cannot hide a later contradiction.
 U previous_receipt=0;D::H::CLOCK previous_time{};bool have_time=false;
 for(unsigned i=0;i<ack_count;++i){
  const auto& a=acks[i];const auto& item=manifest[i];
  R::RECORD decoded{};
  const auto v=C::VERIFY(a.bytes,context,item.expected,item.evidence,decoded);
  if(v==J::STATUS::REJECTED||!C::SAME_CONTEXT(a.context,context)||
   a.lsn!=item.expected.lsn||a.previous!=item.expected.previous||
   !D::H::VALID(a.observed)||(have_time&&D::H::LESS(a.observed,previous_time))||
   (a.receipt&&a.receipt<=previous_receipt)||
   static_cast<unsigned>(a.flush)>1||static_cast<unsigned>(a.readback)>1||
   static_cast<unsigned>(a.status)>static_cast<unsigned>(D::H::SAVE_STATUS::NATIVE_ACKNOWLEDGED)){
    r.status=STATUS::REJECTED;return r;
  }
  if(a.receipt)previous_receipt=a.receipt;
  previous_time=a.observed;have_time=true;
  if(!gap){
   const auto s=watermark.ADMIT(a,item.expected,item.evidence);
   if(s==J::STATUS::REJECTED){r.status=STATUS::REJECTED;return r;}
   gap=s!=J::STATUS::PASS;
  }
 }
 r.claimed=watermark.CLAIMED_LSN();
 // Validate semantic recovery from the observed complete prefix, not from
 // absent manifest suffixes. No output publication on HOLD or REJECTED.
 if(!r.prefix.complete)return r;
 R::RECORD proposal{};
 const auto s=D::RESUME(proposal,manifest,r.prefix.complete,context,essence,origin,base,
 request,intent,evidence,r.claimed,J::WITNESS::VERIFIED);
 if(s==D::STATUS::REJECTED){r.status=STATUS::REJECTED;return r;}
 if(r.prefix.status!=P::STATUS::VERIFIED||gap||ack_count!=count||
 gate!=J::STATUS::PASS||s==D::STATUS::HOLD)return r;
 OUTPUT next{};
 if(P::RECONSTRUCT(next.state,bytes,length,manifest,count,context,essence,origin,base)
 !=P::STATUS::VERIFIED){r.status=STATUS::REJECTED;return r;}
 auto midpoint=next.state;
 if(!T::SUPERPINE(midpoint,essence,context.binding)||
 !T::FUDGEMEAL::WRAP(next.midpoint,midpoint,essence,context.binding)){
  r.status=STATUS::REJECTED;return r;
 }
 if(s==D::STATUS::PROPOSED){next.proposal=proposal;next.has_proposal=true;r.status=STATUS::PROPOSED;}
 else if(s==D::STATUS::RECONCILED&&next.state.seam==T::MID)r.status=STATUS::RECONCILED;
 else {r.status=STATUS::REJECTED;return r;}
 out=next;return r;
}
inline constexpr D::H::SAVE_STATUS NATIVE_PERSISTENCE=D::H::SAVE_STATUS::NATIVE_IO_NOT_IMPLEMENTED;
}
