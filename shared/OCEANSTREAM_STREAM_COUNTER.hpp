/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#ifndef SWE_OCEANSTREAM_STREAM_COUNTER_HPP
#define SWE_OCEANSTREAM_STREAM_COUNTER_HPP
#include "OCEANSTREAM_CHIP_JEWEL.hpp"
namespace OCEANSTREAM::STREAM_COUNTER {
namespace C=CHIPS;namespace J=CHIP_JEWEL;namespace W=WIDE_RATIO;
struct COUNTER{
 C::NUMBER exact{C::LIFT(0)};bool valid{true};
 constexpr bool ADD(unsigned long long amount) noexcept{if(!valid)return false;const auto r=C::ADD(exact,C::LIFT(amount));if(r.state!=C::STATE::EXACT){valid=false;return false;}exact=r.value;return true;}
 constexpr bool INCREMENT() noexcept{return ADD(1);}
 constexpr unsigned WIDTH()const noexcept{return valid&&C::VALID(exact)?exact.used:0;}
 constexpr J::GROWTH JEWEL()const noexcept{return valid?J::GROW(exact):J::GROWTH{C::STATE::INVALID,W::LIFT(0)};}
};
constexpr bool SAME(const COUNTER& a,const COUNTER& b) noexcept{return a.valid&&b.valid&&C::VALID(a.exact)&&C::VALID(b.exact)&&C::COMPARE(a.exact,b.exact)==0;}
constexpr bool verify() noexcept{COUNTER c{};if(!c.ADD(255)||c.WIDTH()!=1||!c.INCREMENT()||c.WIDTH()!=2)return false;const auto j=c.JEWEL();return j.state==C::STATE::EXACT&&W::W::same(j.value,W::LIFT(256));}
static_assert(verify());
}
#endif
