/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_COOKING11_KITCHEN.hpp"
namespace GLONASS::COOKING11::MEMORY {
namespace K=::GLONASS::COOKING11::KITCHEN;
namespace M=::GLONASS::MEMORYGON;
namespace J=M::J;
// Exact bounded summary, not a complete recipe serialization.
constexpr J::RECORD RECORD(K::BINDING b,K::STATUS status,K::U retained) noexcept {
 J::RECORD r{};if(!K::VALID(b)||retained>0x7FFFFFFFFFFFFFFFULL||
 static_cast<unsigned>(status)>2)return r;
 r.custody={b.recipe,b.revision,b.protocol};
 r.string.length=8;for(unsigned i=0;i<8;++i)r.string.bytes[i]=static_cast<J::U8>(b.run>>(8*i));
 r.integer.value=static_cast<J::I64>(retained);
 r.charset.scalar=static_cast<unsigned>(status);
 r.boolean.value=status==K::STATUS::PASS;
 return r;
}
constexpr M::SPARSE::RESULT PACK(K::BINDING b,K::STATUS status,K::U retained) noexcept {
 return M::SPARSE::ENCODE_I(RECORD(b,status,retained));
}
constexpr K::STATUS VERIFY(const M::SPARSE::WIRE& w,K::BINDING b,K::STATUS status,K::U retained,const J::EVIDENCE& e) noexcept {
 const auto v=M::SPARSE::VERIFY(w,RECORD(b,status,retained),e);
 return v==J::STATUS::PASS?K::STATUS::PASS:v==J::STATUS::HOLD?K::STATUS::HOLD:K::STATUS::REJECTED;
}
constexpr bool FIXTURES() noexcept {
 constexpr K::BINDING b{1,2,3,4};
 const auto p=PACK(b,K::STATUS::PASS,83);
 J::EVIDENCE e{};for(auto& x:e.lane)x=J::WITNESS::VERIFIED;
 if(p.status!=J::STATUS::PASS||VERIFY(p.wire,b,K::STATUS::PASS,83,e)!=K::STATUS::PASS)return false;
 if(VERIFY(p.wire,{1,2,3,5},K::STATUS::PASS,83,e)!=K::STATUS::REJECTED)return false;
 e.lane[0]=J::WITNESS::MISSING;
 return VERIFY(p.wire,b,K::STATUS::PASS,83,e)==K::STATUS::HOLD&&
 VERIFY(p.wire,b,K::STATUS::PASS,84,e)==K::STATUS::REJECTED;
}
static_assert(FIXTURES());
inline constexpr bool RELEASE_HOLD=true;
}
