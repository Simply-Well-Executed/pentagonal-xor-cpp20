/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#ifndef SWE_OCEANSTREAM_CHIP_RATIO_HPP
#define SWE_OCEANSTREAM_CHIP_RATIO_HPP
#include "OCEANSTREAM_CHIPS.hpp"
namespace OCEANSTREAM::CHIPS::RATIO {
struct FRACTION{CHIP numerator{},denominator{1};};
struct DIVISION{STATE state{STATE::HOLD};CHIP quotient{},remainder{};};
constexpr DIVISION DIVIDE(CHIP n,CHIP d) noexcept{if(!d)return {STATE::DIVIDE_BY_ZERO};return {STATE::EXACT,static_cast<CHIP>(n/d),static_cast<CHIP>(n%d)};}
constexpr CHIP GCD(CHIP a,CHIP b) noexcept{while(b){const auto r=static_cast<CHIP>(a%b);a=b;b=r;}return a;}
struct RECEIPT{STATE state{STATE::HOLD};FRACTION original{},reduced{};CHIP divisor{};};
constexpr RECEIPT REDUCE(FRACTION s) noexcept{RECEIPT r{};r.original=s;if(!s.denominator){r.state=STATE::DIVIDE_BY_ZERO;return r;}const auto g=GCD(s.numerator,s.denominator);const auto n=DIVIDE(s.numerator,g),d=DIVIDE(s.denominator,g);if(n.remainder||d.remainder){r.state=STATE::INVALID;return r;}r.reduced={n.quotient,d.quotient};r.divisor=g;r.state=STATE::EXACT;return r;}
struct TEXT{STATE state{STATE::HOLD};char value[8]{};unsigned length{};};
constexpr void APPEND(TEXT& r,CHIP v) noexcept{char rev[3]{};unsigned n=0;do{rev[n++]=static_cast<char>('0'+v%10u);v=static_cast<CHIP>(v/10u);}while(v);while(n)r.value[r.length++]=rev[--n];}
constexpr TEXT RENDER(FRACTION s) noexcept{TEXT r{};const auto x=REDUCE(s);r.state=x.state;if(x.state!=STATE::EXACT)return r;APPEND(r,x.reduced.numerator);if(x.reduced.denominator!=1){r.value[r.length++]='/';APPEND(r,x.reduced.denominator);}return r;}
static_assert(REDUCE({32,6}).reduced.numerator==16&&REDUCE({32,6}).reduced.denominator==3);
static_assert(REDUCE({0,255}).reduced.denominator==1);
static_assert(REDUCE({1,0}).state==STATE::DIVIDE_BY_ZERO);
static_assert(RENDER({32,6}).value[2]=='/');
}
#endif
