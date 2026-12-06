/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#ifndef SWE_OCEANSTREAM_PERT_WIDE_REFERENCE_HPP
#define SWE_OCEANSTREAM_PERT_WIDE_REFERENCE_HPP
#include "OCEANSTREAM_PERT.hpp"
#include "OCEANSTREAM_WIDE_RATIO.hpp"
#include "THAILONGA.hpp"
namespace OCEANSTREAM::PERT::WIDE_REFERENCE {
namespace R=WIDE_RATIO;namespace W=R::W;
enum class VERDICT:unsigned char{HOLD,MATCH_EXACT,MATCH_OVERFLOW,MATCH_INVALID,GUARD_FAILURE,CONTRADICTION};
struct WITNESS{SOURCE original{};EXACT_DURATION bounded{};R::WORD exact_ticks{R::LIFT(0)};bool reference_available{};VERDICT verdict{};};
constexpr bool ADD(R::WORD& a,const R::WORD& b) noexcept {
 if(!R::VALID(a)||!R::VALID(b))return false;
 const auto s=W::add(a,b);if(s.status!=W::Result::PASS||s.carry_or_borrow||!R::VALID(s.value))return false;a=s.value;return true;
}
constexpr WITNESS OBSERVE(const SOURCE& s) noexcept {
 WITNESS r{};r.original=s;r.bounded=duration(s);const auto& e=s.estimate;
 if(!s.identity){r.verdict=r.bounded.state==STATE::INVALID?VERDICT::MATCH_INVALID:VERDICT::CONTRADICTION;return r;}
 if(!e.known||!e.revision||!e.receipt){r.verdict=r.bounded.state==STATE::HOLD?VERDICT::HOLD:VERDICT::CONTRADICTION;return r;}
 if(e.optimistic>e.likely||e.likely>e.pessimistic){r.verdict=r.bounded.state==STATE::INVALID?VERDICT::MATCH_INVALID:VERDICT::CONTRADICTION;return r;}
 auto n=R::LIFT(e.optimistic);for(unsigned i=0;i<4;++i)if(!ADD(n,R::LIFT(e.likely))){r.verdict=VERDICT::GUARD_FAILURE;return r;}
 if(!ADD(n,R::LIFT(e.pessimistic))){r.verdict=VERDICT::GUARD_FAILURE;return r;}
 r.exact_ticks=n;r.reference_available=true;const auto p=W::project(n,64);
 if(p.status==W::Result::REJECT_LOSS){r.verdict=r.bounded.state==STATE::OVERFLOW?VERDICT::MATCH_OVERFLOW:VERDICT::CONTRADICTION;return r;}
 if(p.status!=W::Result::PASS){r.verdict=VERDICT::GUARD_FAILURE;return r;}
 r.verdict=r.bounded.state==STATE::EXACT&&W::same(n,R::LIFT(r.bounded.ticks))?VERDICT::MATCH_EXACT:VERDICT::CONTRADICTION;return r;
}
using RECEIPT=SWE::THAILONGA<SOURCE,WITNESS>;
constexpr RECEIPT RECORD(const SOURCE& s) noexcept{return SWE::AND(s,OBSERVE(s));}
}
#endif
