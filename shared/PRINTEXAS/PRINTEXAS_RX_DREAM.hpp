/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "PRINTEXAS_COREAO_MIRROR.hpp"
#include "../OCEANSTREAM_DREAM_RESUMABLE.hpp"
namespace PRINTEXAS::RX_DREAM {
namespace D=::OCEANSTREAM::DREAM_RESUMABLE;
namespace B=::OCEANSTREAM::BYLIGHT;
namespace C=::OCEANSTREAM::STREAM_COUNTER;
using U8=unsigned char;using U64=unsigned long long;
struct PAGE {U64 acquisition{},revision{},protocol{},calibration{},width{},height{};};
constexpr bool VALID(PAGE p) noexcept{return p.acquisition&&p.revision&&p.protocol&&p.calibration&&p.width&&p.height&&p.width<=(~U64{0}/3)/p.height;}
constexpr U64 BYTES(PAGE p) noexcept{return VALID(p)?p.width*p.height*3:0;}
struct REFERENCE {U64 receipt{},acquisition{},revision{},protocol{},offset{};U8 value{};};
enum class COMPARISON:unsigned char {UNESTABLISHED,MATCH,DIFFERENCE,CONTRADICTION};
struct RESIDUAL {REFERENCE reference{};U8 observed{};int difference{};COMPARISON state{};};
constexpr RESIDUAL RECONCILE(PAGE p,U64 offset,U8 observed,REFERENCE r) noexcept {
 RESIDUAL w{r,observed,0,COMPARISON::UNESTABLISHED};
 if(!r.receipt)return w;
 if(!VALID(p)||offset>=BYTES(p)||r.acquisition!=p.acquisition||r.revision!=p.revision||r.protocol!=p.protocol||r.offset!=offset){w.state=COMPARISON::CONTRADICTION;return w;}
 w.difference=int(observed)-int(r.value);w.state=w.difference?COMPARISON::DIFFERENCE:COMPARISON::MATCH;return w;
}
// STORAGE must implement synchronous atomic byte acceptance, with no effect on false.
// Input to DREAM STAGE is interleaved digital CMY, not raw sensor RGB.
template<class STORAGE>struct DESTINATION {
 PAGE original{};STORAGE& storage;U64 accepted{};bool contradiction{};
 constexpr D::RESPONSE WRITE(const U8* encoded,unsigned count,const D::SEGMENT& segment,const C::COUNTER& offset) noexcept {
  C::COUNTER expected{},total{};
  if(contradiction||!VALID(original)||accepted>BYTES(original)||(!encoded&&count)||
   segment.reservation.source_receipt!=original.acquisition||segment.reservation.revision!=original.revision||
   segment.reservation.protocol!=original.protocol||segment.light>=256||count>BYTES(original)-accepted||
   !total.ADD(BYTES(original))||!C::SAME(total,segment.reservation.measured)||
   !expected.ADD(accepted)||!C::SAME(expected,offset)){contradiction=true;return {D::IO::FAILED,0};}
  unsigned done=0;
  for(;done<count;++done){const unsigned pigment=B::RX_WORD(encoded[done],segment.light);
   if(pigment>=256){contradiction=true;return {D::IO::FAILED,done};}
   if(!storage.WRITE_BYTE(accepted,static_cast<U8>(255-pigment)))return {D::IO::WOULD_BLOCK,done};
   ++accepted;
  }return {D::IO::ACCEPTED,done};
 }
 constexpr bool COMPLETE()const noexcept{return VALID(original)&&!contradiction&&accepted==BYTES(original);}
};
static_assert(BYTES({1,1,1,1,3,3})==27);
static_assert(!VALID({1,1,1,1,~U64{0},2}));
static_assert(RECONCILE({1,1,1,1,3,3},0,10,{2,1,1,1,0,9}).difference==1);
inline constexpr bool SOURCE_AUTHENTICATION_ESTABLISHED=false,PHYSICAL_SCANNER_IMPLEMENTED=false,PDF_PUBLICATION_AUTHORIZED=false;
}
