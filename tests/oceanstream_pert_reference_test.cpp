/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../shared/OCEANSTREAM_PERT_REFERENCE.hpp"
#include "../shared/OCEANSTREAM_PERT_WIDE_REFERENCE.hpp"
#include "../shared/OCEANSTREAM_WIDE_RENDER.hpp"
namespace P=OCEANSTREAM::PERT;namespace R=P::REFERENCE;namespace W=P::WIDE_REFERENCE;namespace Q=OCEANSTREAM::WIDE_RATIO;
constexpr P::U64 max=~P::U64{0};
constexpr P::SOURCE source(P::U64 o,P::U64 m,P::U64 p){return {1,{o,m,p,1,1,true}};}
int main(){
 const P::SOURCE cases[]{source(3,5,9),source(0,0,0),source(0,0,max),source(0,1,max-3),source(max,max,max)};
 const char* ticks[]{"32","0","18446744073709551615","18446744073709551616","110680464442257309690"};
 const char* fractions[]{"16/3","0","6148914691236517205/2","9223372036854775808/3","18446744073709551615"};
 for(unsigned i=0;i<5;++i){const auto a=R::OBSERVE(cases[i]);const auto b=W::OBSERVE(cases[i]);if(!a.reference_available||!b.reference_available||a.exact_ticks.str()!=ticks[i]||a.exact_cycles.str()!=fractions[i])return static_cast<int>(i+1);
 if(a.verdict!=(i<3?R::VERDICT::MATCH_EXACT:R::VERDICT::MATCH_OVERFLOW)||b.verdict!=(i<3?W::VERDICT::MATCH_EXACT:W::VERDICT::MATCH_OVERFLOW))return static_cast<int>(i+11);
 const auto t=Q::RENDER(b.exact_ticks);const auto f=Q::RENDER_FRACTION({b.exact_ticks,Q::LIFT(6)});if(t.state!=Q::STATE::EXACT||f.state!=Q::STATE::EXACT||a.exact_ticks.str()!=t.text||a.exact_cycles.str()!=f.text)return static_cast<int>(i+21);}
 if(R::OBSERVE(source(9,5,3)).verdict!=R::VERDICT::MATCH_INVALID)return 6;
 auto missing=source(3,5,9);missing.estimate.receipt=0;if(R::OBSERVE(missing).verdict!=R::VERDICT::HOLD)return 7;return 0;
}
