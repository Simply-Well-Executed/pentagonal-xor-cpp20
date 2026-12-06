/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#ifndef SWE_OCEANSTREAM_PERT_WIDE_VALIDATION_HPP
#define SWE_OCEANSTREAM_PERT_WIDE_VALIDATION_HPP
#include "OCEANSTREAM_PERT_WIDE_REFERENCE.hpp"
namespace OCEANSTREAM::PERT::WIDE_REFERENCE::VALIDATION {
constexpr SOURCE source(U64 o,U64 m,U64 p) noexcept{return {1,{o,m,p,1,1,true}};}
constexpr bool verify() noexcept{
 constexpr U64 max=~U64{0};
 const auto a=OBSERVE(source(3,5,9)),z=OBSERVE(source(0,0,0)),b=OBSERVE(source(0,0,max)),c=OBSERVE(source(0,1,max-3)),d=OBSERVE(source(max,max,max));
 if(a.verdict!=VERDICT::MATCH_EXACT||!W::same(a.exact_ticks,R::LIFT(32))||z.verdict!=VERDICT::MATCH_EXACT||!R::ZERO(z.exact_ticks)||b.verdict!=VERDICT::MATCH_EXACT||!W::same(b.exact_ticks,R::LIFT(max)))return false;
 if(c.verdict!=VERDICT::MATCH_OVERFLOW||c.exact_ticks.limb[0]||c.exact_ticks.limb[1]||c.exact_ticks.limb[2]!=1||c.exact_ticks.limb[3])return false;
 if(d.verdict!=VERDICT::MATCH_OVERFLOW||d.exact_ticks.limb[0]!=0xfffffffau||d.exact_ticks.limb[1]!=0xffffffffu||d.exact_ticks.limb[2]!=5||d.exact_ticks.limb[3])return false;
 for(const unsigned bits:W::WIDTHS){const auto p=W::project(d.exact_ticks,bits);if(bits<128){if(p.status!=W::Result::REJECT_LOSS)return false;}else{if(p.status!=W::Result::PASS)return false;const auto back=W::project(p.value,128);if(back.status!=W::Result::PASS||!W::same(back.value,d.exact_ticks))return false;}}
 auto bad=R::LIFT(32);bad.limb[0]^=1;auto acc=R::LIFT(0);if(ADD(acc,bad)||!W::same(acc,R::LIFT(0)))return false;
 auto missing=source(3,5,9);missing.estimate.known=false;return OBSERVE(missing).verdict==VERDICT::HOLD&&OBSERVE(source(9,5,3)).verdict==VERDICT::MATCH_INVALID;
}
static_assert(verify());
}
#endif
