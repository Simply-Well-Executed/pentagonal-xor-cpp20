/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#ifndef SWE_OCEANSTREAM_WIDE_RATIO_VALIDATION_HPP
#define SWE_OCEANSTREAM_WIDE_RATIO_VALIDATION_HPP
#include "OCEANSTREAM_WIDE_RENDER.hpp"
namespace OCEANSTREAM::WIDE_RATIO::VALIDATION {
constexpr bool same_text(const char* a,const char* b) noexcept{unsigned i=0;while(a[i]&&b[i]){if(a[i]!=b[i])return false;++i;}return a[i]==b[i];}
constexpr WORD maximum() noexcept{auto r=LIFT(0);for(unsigned i=0;i<4;++i)r.limb[i]=0xffffffffu;r.digest=W::checksum(r);return r;}
constexpr bool division() noexcept{const auto r=DIVIDE(LIFT(32),LIFT(6));return r.state==STATE::EXACT&&W::same(r.quotient,LIFT(5))&&W::same(r.remainder,LIFT(2));}
constexpr bool reduction() noexcept{const auto r=REDUCE({LIFT(32),LIFT(6)});return r.state==STATE::EXACT&&W::same(r.divisor,LIFT(2))&&W::same(r.reduced.numerator,LIFT(16))&&W::same(r.reduced.denominator,LIFT(3))&&W::same(r.original.numerator,LIFT(32));}
constexpr bool zero() noexcept{const auto r=REDUCE({LIFT(0),maximum()});return r.state==STATE::EXACT&&ZERO(r.reduced.numerator)&&W::same(r.reduced.denominator,LIFT(1));}
constexpr bool max_division() noexcept{const auto r=DIVIDE(maximum(),maximum());return r.state==STATE::EXACT&&W::same(r.quotient,LIFT(1))&&ZERO(r.remainder);}
constexpr bool guard() noexcept{auto bad=LIFT(32);bad.limb[0]^=1;return REDUCE({bad,LIFT(6)}).state==STATE::GUARD_FAILURE&&RENDER(bad).state==STATE::GUARD_FAILURE;}
static_assert(division());static_assert(reduction());static_assert(zero());static_assert(max_division());
static_assert(REDUCE({LIFT(32),LIFT(0)}).state==STATE::DIVIDE_BY_ZERO);
static_assert(same_text(RENDER(maximum()).text,"340282366920938463463374607431768211455"));
static_assert(same_text(RENDER_FRACTION({LIFT(32),LIFT(6)}).text,"16/3"));
static_assert(guard());
}
#endif
