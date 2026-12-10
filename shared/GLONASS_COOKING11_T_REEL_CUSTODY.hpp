/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_COOKING11_T_REEL_TIME.hpp"
namespace GLONASS::COOKING11::T::REEL_TIME::CUSTODY {
namespace R=::GLONASS::COOKING11::T::REEL_TIME;
namespace T=::GLONASS::COOKING11::T;
namespace J=T::J;
namespace M=T::M;
namespace H=T::G::H;
using U=J::U64;
inline constexpr U PROTOCOL=0x52544C4F47000001ULL;
inline constexpr bool RELEASE_HOLD=true;
struct CONTEXT {T::K::BINDING binding{};U journal{},transaction{};};
constexpr bool VALID(CONTEXT c) noexcept {
 return T::K::VALID(c.binding)&&c.journal&&c.transaction;
}
constexpr bool VALID(RECORD r) noexcept {
 if(!r.lsn||!r.transaction||r.before>T::N||r.after>T::N||
 (r.previous&&r.previous>=r.lsn))return false;
 switch(r.op){
 case OP::BEGIN:return !r.previous&&!r.target&&!r.before&&!r.after;
 case OP::STEP:return r.previous&&!r.target&&r.after==r.before+1;
 case OP::SAVEPOINT:return r.previous&&!r.target&&r.before==T::MID&&r.after==T::MID;
 case OP::COMPENSATE:return r.previous&&r.target&&r.target<=r.previous&&r.after==T::MID&&r.before>r.after;
 case OP::COMMIT:return r.previous&&!r.target&&r.before==T::N&&r.after==T::N;
 case OP::ABORT:return r.previous&&r.target&&r.target<=r.previous&&!r.after;
 default:return false;
 }
}
// 64-byte string lane: recipe/revision/protocol/run, previous, transaction,
// target, LSN. Canonical custody tag: journal, LSN, codec protocol.
// Operation in charset; before/after in integer; boolean true; float zero.
constexpr J::RECORD CANONICAL(CONTEXT c,RECORD r) noexcept {
 J::RECORD out{};
 if(!VALID(c)||!VALID(r)||c.transaction!=r.transaction)return out;
 const U words[8]={c.binding.recipe,c.binding.revision,c.binding.protocol,c.binding.run,
 r.previous,r.transaction,r.target,r.lsn};
 out.string.length=64;
 for(unsigned i=0;i<8;++i)for(unsigned j=0;j<8;++j)
  out.string.bytes[i*8+j]=static_cast<J::U8>(words[i]>>(j*8));
 out.charset.scalar=static_cast<unsigned>(r.op);
 out.integer.value=static_cast<J::I64>(r.before*256u+r.after);
 out.custody={c.journal,r.lsn,PROTOCOL};
 return out;
}
constexpr bool DECODE(const J::RECORD& in,CONTEXT c,RECORD& out) noexcept {
 if(!VALID(c)||!J::VALID(in)||in.string.length!=64||!in.boolean.value||
 in.floating.binary64||in.integer.value<0||in.integer.value>65535||
 in.charset.scalar>static_cast<unsigned>(OP::ABORT))return false;
 U w[8]{};for(unsigned i=0;i<8;++i)for(unsigned j=0;j<8;++j)
  w[i]|=U(in.string.bytes[i*8+j])<<(8*j);
 RECORD r{w[7],w[4],w[5],w[6],static_cast<OP>(in.charset.scalar),
 static_cast<unsigned>(in.integer.value)/256u,static_cast<unsigned>(in.integer.value)%256u};
 if(!VALID(r)||!J::SAME(in,CANONICAL(c,r)))return false;
 out=r;return true;
}
constexpr M::SPARSE::RESULT PACK(CONTEXT c,RECORD r) noexcept {
 return M::SPARSE::ENCODE_I(CANONICAL(c,r));
}
constexpr J::STATUS VERIFY(const M::SPARSE::WIRE& wire,CONTEXT c,RECORD expected,
 const J::EVIDENCE& evidence,RECORD& out) noexcept {
 const auto canonical=CANONICAL(c,expected);
 const auto status=M::SPARSE::VERIFY(wire,canonical,evidence);
 if(status!=J::STATUS::PASS)return status;
 const auto decoded=M::SPARSE::RECOVER(wire);
 RECORD next{};
 if(decoded.status!=J::STATUS::PASS||!DECODE(decoded.value,c,next)||!R::SAME(next,expected))
  return J::STATUS::REJECTED;
 out=next;return J::STATUS::PASS;
}
// Read-only durable receipt claim. External trusted backend must verify
// flush and exact readback. Never invokes GAME persistence or grants native ACK.
struct ACK {
 CONTEXT context{};U lsn{},previous{},receipt{};
 H::CLOCK observed{};
 H::SAVE_STATUS status{H::SAVE_STATUS::NATIVE_IO_NOT_IMPLEMENTED};
 J::WITNESS flush{},readback{};
 M::SPARSE::WIRE bytes{};
};
constexpr bool SAME_CONTEXT(CONTEXT a,CONTEXT b) noexcept {
 return T::K::SAME(a.binding,b.binding)&&a.journal==b.journal&&a.transaction==b.transaction;
}
class WATERMARK {
 CONTEXT context_{};U last_{},base_{};bool present_{};
 H::CLOCK time_{};U receipt_{};
public:
 constexpr explicit WATERMARK(CONTEXT c,U base=0) noexcept:context_(c),last_(base),base_(base){}
 constexpr U CLAIMED_LSN()const noexcept{return last_;}
 constexpr bool PRESENT()const noexcept{return present_;}
 constexpr J::STATUS ADMIT(const ACK& a,RECORD expected,const J::EVIDENCE& evidence) noexcept {
  if(!VALID(context_)||!SAME_CONTEXT(a.context,context_)||!VALID(expected)||
  expected.transaction!=context_.transaction||last_==~U{0}||
  a.lsn!=last_+1||a.lsn!=expected.lsn||a.previous!=expected.previous||
  expected.previous!=(present_?last_:0)||(!present_&&expected.op!=OP::BEGIN)||
  !H::VALID(a.observed)||(present_&&H::LESS(a.observed,time_))||
  static_cast<unsigned>(a.flush)>1||static_cast<unsigned>(a.readback)>1||
  static_cast<unsigned>(a.status)>static_cast<unsigned>(H::SAVE_STATUS::NATIVE_ACKNOWLEDGED))
   return J::STATUS::REJECTED;
  RECORD out{};const auto v=VERIFY(a.bytes,context_,expected,evidence,out);
  if(v==J::STATUS::REJECTED)return v;
  if(v!=J::STATUS::PASS||a.status!=H::SAVE_STATUS::NATIVE_ACKNOWLEDGED||
   a.flush!=J::WITNESS::VERIFIED||a.readback!=J::WITNESS::VERIFIED||!a.receipt)
   return J::STATUS::HOLD;
  if(present_&&a.receipt<=receipt_)return J::STATUS::REJECTED;
  last_=a.lsn;present_=true;time_=a.observed;receipt_=a.receipt;
  return J::STATUS::PASS; // structural claim admission only
 }
 constexpr H::SAVE_STATUS NATIVE_PERSISTENCE()const noexcept {
  return H::SAVE_STATUS::NATIVE_IO_NOT_IMPLEMENTED;
 }
};
}
