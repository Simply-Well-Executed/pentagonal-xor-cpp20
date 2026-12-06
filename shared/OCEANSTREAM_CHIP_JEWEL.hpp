/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#ifndef SWE_OCEANSTREAM_CHIP_JEWEL_HPP
#define SWE_OCEANSTREAM_CHIP_JEWEL_HPP
#include "OCEANSTREAM_CHIPS.hpp"
#include "OCEANSTREAM_WIDE_RATIO.hpp"
namespace OCEANSTREAM::CHIP_JEWEL {
namespace C=CHIPS;namespace R=WIDE_RATIO;namespace W=R::W;
struct GROWTH{C::STATE state{C::STATE::HOLD};R::WORD value{R::LIFT(0)};};
constexpr GROWTH GROW(const C::NUMBER& s) noexcept{if(!C::VALID(s))return {C::STATE::INVALID};auto v=R::LIFT(0);for(unsigned i=0;i<s.used;++i)v.limb[i/4]|=static_cast<W::u32>(s.limb[i])<<((i%4)*8);v.digest=W::checksum(v);return {C::STATE::EXACT,v};}
constexpr C::RESULT SHRINK(const R::WORD& v,unsigned budget=C::CAPACITY) noexcept{if(!R::VALID(v)||!budget||budget>C::CAPACITY)return {C::STATE::INVALID};C::NUMBER n{};for(unsigned i=0;i<C::CAPACITY;++i)n.limb[i]=static_cast<C::CHIP>((v.limb[i/4]>>((i%4)*8))&255u);n.used=C::CAPACITY;C::SHRINK(n);if(n.used>budget)return {C::STATE::STORAGE_HOLD};return {C::STATE::EXACT,n};}
constexpr bool ROUNDTRIP(const C::NUMBER& s) noexcept{const auto g=GROW(s);if(g.state!=C::STATE::EXACT)return false;const auto n=SHRINK(g.value);return n.state==C::STATE::EXACT&&C::COMPARE(s,n.value)==0;}
static_assert(ROUNDTRIP(C::LIFT(0))&&ROUNDTRIP(C::LIFT(255))&&ROUNDTRIP(C::LIFT(256))&&ROUNDTRIP(C::LIFT(~0ULL)));
}
#endif
