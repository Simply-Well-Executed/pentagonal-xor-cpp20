/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#ifndef SWE_OCEANSTREAM_WIDE_RENDER_HPP
#define SWE_OCEANSTREAM_WIDE_RENDER_HPP
#include "OCEANSTREAM_WIDE_RATIO.hpp"
namespace OCEANSTREAM::WIDE_RATIO {
struct DECIMAL{STATE state{STATE::HOLD};char text[40]{};unsigned length{};};
constexpr DECIMAL RENDER(WORD v) noexcept {
 DECIMAL r{};if(!VALID(v)){r.state=STATE::GUARD_FAILURE;return r;}char reverse[39]{};unsigned n=0;
 // Base-2^32 limb division by ten; remainder retained at each step.
 do {U64 rem=0;for(unsigned i=4;i;--i){const U64 x=(rem<<32)|v.limb[i-1];v.limb[i-1]=static_cast<W::u32>(x/10);rem=x%10;}if(n==39){r.state=STATE::INVALID;return r;}reverse[n++]=static_cast<char>('0'+rem);v.digest=W::checksum(v);}while(!ZERO(v));
 for(unsigned i=0;i<n;++i)r.text[i]=reverse[n-1-i];r.length=n;r.state=STATE::EXACT;return r;
}
struct FRACTION_TEXT{STATE state{STATE::HOLD};char text[80]{};unsigned length{};};
constexpr FRACTION_TEXT RENDER_FRACTION(const RATIO& source) noexcept {
 FRACTION_TEXT out{};const auto r=REDUCE(source);out.state=r.state;if(r.state!=STATE::EXACT)return out;
 const auto n=RENDER(r.reduced.numerator),d=RENDER(r.reduced.denominator);
 if(n.state!=STATE::EXACT||d.state!=STATE::EXACT){out.state=STATE::INVALID;return out;}
 for(unsigned i=0;i<n.length;++i)out.text[out.length++]=n.text[i];
 if(COMPARE(r.reduced.denominator,LIFT(1))!=0){out.text[out.length++]='/';for(unsigned i=0;i<d.length;++i)out.text[out.length++]=d.text[i];}return out;
}
}
#endif
