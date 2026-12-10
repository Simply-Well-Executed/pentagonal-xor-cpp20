/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_COOKING11_T_FUDGEMEAL_WAL.hpp"
namespace GLONASS::COOKING11::T::FUDGEMEAL::WAL::NATIVE_CONTRACT {
namespace W=::GLONASS::COOKING11::T::FUDGEMEAL::WAL;
using U=W::U;
inline constexpr bool RELEASE_HOLD=true;
enum class STAGE:unsigned { CREATE,WRITE,FLUSH,CLOSE,REOPEN,SIZE,READBACK,COMPARE,FINAL_CLOSE };
enum class STATUS:unsigned { HOLD,REJECTED,SEQUENCE_COMPLETE };
struct EVENT {STAGE stage{};bool success{};U count{};unsigned error{};};
struct REPORT {STATUS status{STATUS::HOLD};unsigned accepted{};bool durable{false};};
template<unsigned Size> constexpr REPORT REVIEW(const EVENT (&events)[9],unsigned count,
 const W::J::U8 (&expected)[Size],const W::J::U8 (&observed)[Size]) noexcept {
 REPORT r{};
 if(count>9){r.status=STATUS::REJECTED;return r;}
 for(unsigned i=0;i<count;++i){
  const auto& e=events[i];
  if(e.stage!=static_cast<STAGE>(i)){r.status=STATUS::REJECTED;return r;}
  if(!e.success){if(i+1!=count)r.status=STATUS::REJECTED;return r;}
  if(e.error){r.status=STATUS::REJECTED;return r;}
  const bool sized=i==1||i==5||i==6||i==7;
  if(e.count!=(sized?Size:0)){r.status=STATUS::REJECTED;return r;}
  if(i==7)for(unsigned k=0;k<Size;++k)if(expected[k]!=observed[k]){
   r.status=STATUS::REJECTED;return r;
  }
  ++r.accepted;
 }
 if(count==9)r.status=STATUS::SEQUENCE_COMPLETE;
 return r; // trace agreement never proves physical durability
}
enum class KIND:unsigned { INTENT,LOG,STATE };
struct KEY {W::C::CONTEXT context{};KIND kind{};U identity{};};
constexpr bool VALID(KEY k) noexcept {
 return W::C::VALID(k.context)&&k.identity&&static_cast<unsigned>(k.kind)<=2;
}
// Immutable object names must encode every context component and kind.
// Native adapter is intentionally not enabled until qualification and a
// separately authorized backend policy. No bypass of WAL native-write HOLD.
inline constexpr bool NATIVE_WRITE_ENABLED=false;
inline constexpr W::D::H::SAVE_STATUS NATIVE_PERSISTENCE=
 W::D::H::SAVE_STATUS::NATIVE_IO_NOT_IMPLEMENTED;
}
