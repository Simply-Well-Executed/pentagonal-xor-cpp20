/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_COOKING11_T_MEMORYGON_PREFIX.hpp"
namespace GLONASS::COOKING11::T::REEL_TIME::RECOVERY::DURABLE_INTENT {
namespace V=::GLONASS::COOKING11::T::REEL_TIME::RECOVERY;
namespace T=V::T;
namespace C=V::C;
namespace R=V::R;
namespace J=T::J;
namespace H=C::H;
namespace M=T::M;
using U=V::U;
inline constexpr U PROTOCOL=0x5254494E54000001ULL;
inline constexpr bool RELEASE_HOLD=true;
struct REQUEST {C::CONTEXT context{};U identity{},tail{},target{};};
constexpr bool VALID(REQUEST r) noexcept {
 return C::VALID(r.context)&&r.identity&&r.target&&r.target<r.tail&&r.tail!=~U{0};
}
constexpr J::RECORD CANONICAL(REQUEST r) noexcept {
 J::RECORD out{};if(!VALID(r))return out;
 const auto b=r.context.binding;
 const U words[8]={b.recipe,b.revision,b.protocol,b.run,r.context.transaction,r.identity,r.tail,r.target};
 out.string.length=64;
 for(unsigned i=0;i<8;++i)for(unsigned k=0;k<8;++k)
  out.string.bytes[i*8+k]=static_cast<J::U8>(words[i]>>(8*k));
 out.charset.scalar=0x49;out.custody={r.context.journal,r.identity,PROTOCOL};
 return out;
}
constexpr bool DECODE(const J::RECORD& in,REQUEST& out) noexcept {
 if(!J::VALID(in)||in.string.length!=64)return false;
 U w[8]{};
 for(unsigned i=0;i<8;++i)for(unsigned k=0;k<8;++k)
  w[i]|=U(in.string.bytes[i*8+k])<<(8*k);
 REQUEST next{{{w[0],w[1],w[2],w[3]},in.custody.source,w[4]},w[5],w[6],w[7]};
 if(!VALID(next)||!J::SAME(in,CANONICAL(next)))return false;
 out=next;return true;
}
constexpr M::SPARSE::RESULT PACK(REQUEST r) noexcept {
 return M::SPARSE::ENCODE_I(CANONICAL(r));
}
constexpr J::STATUS VERIFY(const M::SPARSE::WIRE& bytes,REQUEST expected,
 const J::EVIDENCE& evidence) noexcept {
 if(!VALID(expected))return J::STATUS::REJECTED;
 const auto s=M::SPARSE::VERIFY(bytes,CANONICAL(expected),evidence);
 if(s!=J::STATUS::PASS)return s;
 const auto d=M::SPARSE::RECOVER(bytes);REQUEST next{};
 return d.status==J::STATUS::PASS&&DECODE(d.value,next)&&
 J::SAME(CANONICAL(next),CANONICAL(expected))?J::STATUS::PASS:J::STATUS::REJECTED;
}
// Receipt is an externally supplied claim, never a native disk acknowledgement.
struct RECEIPT {
 REQUEST request{};U receipt{};H::CLOCK observed{};
 H::SAVE_STATUS status{H::SAVE_STATUS::NATIVE_IO_NOT_IMPLEMENTED};
 J::WITNESS flush{},readback{};M::SPARSE::WIRE bytes{};
};
constexpr J::STATUS ADMIT(const RECEIPT& a,REQUEST expected,const J::EVIDENCE& e) noexcept {
 if(!VALID(a.request)||!VALID(expected)||!J::SAME(CANONICAL(a.request),CANONICAL(expected))||
 !H::VALID(a.observed)||static_cast<unsigned>(a.flush)>1||static_cast<unsigned>(a.readback)>1||
 static_cast<unsigned>(a.status)>static_cast<unsigned>(H::SAVE_STATUS::NATIVE_ACKNOWLEDGED))
  return J::STATUS::REJECTED;
 const auto s=VERIFY(a.bytes,expected,e);
 if(s==J::STATUS::REJECTED)return s;
 if(s!=J::STATUS::PASS||!a.receipt||a.status!=H::SAVE_STATUS::NATIVE_ACKNOWLEDGED||
 a.flush!=J::WITNESS::VERIFIED||a.readback!=J::WITNESS::VERIFIED)return J::STATUS::HOLD;
 return J::STATUS::PASS;
}
enum class STATUS:unsigned { HOLD,PROPOSED,REJECTED,RECONCILED };
// Journal prefix and intent are separate evidence lanes. Caller supplies
// independently verified journal records and the claimed durable watermark.
// No native I/O; RECONCILED is structural only, not release or durable completion.
template<unsigned N> constexpr STATUS RESUME(R::RECORD& out,const V::ITEM (&items)[N],
 unsigned count,C::CONTEXT context,const T::ESSENCE& essence,T::G::CLOCK origin,U base,
 REQUEST expected,const RECEIPT& receipt,const J::EVIDENCE& evidence,
 U claimed_watermark,J::WITNESS watermark_evidence) noexcept {
 const auto a=V::ANALYZE(items,count,context,essence,origin,base);
 const auto gate=ADMIT(receipt,expected,evidence);
 if(a.status==V::STATUS::REJECTED||gate==J::STATUS::REJECTED||
 !C::SAME_CONTEXT(expected.context,context)||expected.tail<=base||
 static_cast<unsigned>(watermark_evidence)>1||
 (watermark_evidence==J::WITNESS::VERIFIED&&claimed_watermark>(count?a.last:base)))
  return STATUS::REJECTED;
 if(a.status!=V::STATUS::READY)return STATUS::HOLD;
 R::RECORD proposed{};
 const auto s=V::RESUME(proposed,items,count,context,essence,origin,base,
 {context,expected.tail,expected.target,J::WITNESS::VERIFIED});
 if(s==V::STATUS::REJECTED)return STATUS::REJECTED;
 if(gate!=J::STATUS::PASS||watermark_evidence!=J::WITNESS::VERIFIED||
 claimed_watermark!=a.last)return STATUS::HOLD;
 if(s==V::STATUS::COMPLETE)return STATUS::RECONCILED;
 if(s!=V::STATUS::READY)return STATUS::HOLD;
 out=proposed;return STATUS::PROPOSED;
}
inline constexpr H::SAVE_STATUS NATIVE_PERSISTENCE=H::SAVE_STATUS::NATIVE_IO_NOT_IMPLEMENTED;
}
