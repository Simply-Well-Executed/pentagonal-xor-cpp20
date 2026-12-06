/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#ifndef SWE_OCEANSTREAM_PERT_REFERENCE_HPP
#define SWE_OCEANSTREAM_PERT_REFERENCE_HPP
#include "OCEANSTREAM_PERT.hpp"
#include "toolong_ratio.hpp"
#include "THAILONGA.hpp"
namespace OCEANSTREAM::PERT::REFERENCE {
using INTEGER=swe::toolong;using RATIONAL=swe::toolong_ratio;
enum class VERDICT:unsigned char { HOLD,MATCH_EXACT,MATCH_OVERFLOW,MATCH_INVALID,CONTRADICTION };
struct WITNESS { SOURCE original{};EXACT_DURATION bounded{};INTEGER exact_ticks{};RATIONAL exact_cycles{};bool reference_available{};VERDICT verdict{}; };
inline INTEGER lift(U64 v){return INTEGER::from_unsigned(v);}
inline WITNESS OBSERVE(const SOURCE& s){
 WITNESS r{};r.original=s;r.bounded=duration(s);const auto& e=s.estimate;
 if(!s.identity){r.verdict=r.bounded.state==STATE::INVALID?VERDICT::MATCH_INVALID:VERDICT::CONTRADICTION;return r;}
 if(!e.known||!e.revision||!e.receipt){r.verdict=r.bounded.state==STATE::HOLD?VERDICT::HOLD:VERDICT::CONTRADICTION;return r;}
 if(e.optimistic>e.likely||e.likely>e.pessimistic){r.verdict=r.bounded.state==STATE::INVALID?VERDICT::MATCH_INVALID:VERDICT::CONTRADICTION;return r;}
 const auto o=lift(e.optimistic),m=lift(e.likely),p=lift(e.pessimistic);
 r.exact_ticks=o+m+m+m+m+p;r.exact_cycles=RATIONAL{r.exact_ticks,INTEGER{6}};r.reference_available=true;
 if(r.exact_ticks>lift(~U64{0})){r.verdict=r.bounded.state==STATE::OVERFLOW?VERDICT::MATCH_OVERFLOW:VERDICT::CONTRADICTION;return r;}
 if(r.bounded.state!=STATE::EXACT){r.verdict=VERDICT::CONTRADICTION;return r;}
 const auto f=cycles(r.bounded.ticks);
 r.verdict=lift(r.bounded.ticks)==r.exact_ticks&&RATIONAL{lift(f.numerator),lift(f.denominator)}==r.exact_cycles?VERDICT::MATCH_EXACT:VERDICT::CONTRADICTION;return r;
}
using RECEIPT=SWE::THAILONGA<SOURCE,WITNESS>;
inline RECEIPT RECORD(const SOURCE& s){return SWE::AND(s,OBSERVE(s));}
}
#endif
