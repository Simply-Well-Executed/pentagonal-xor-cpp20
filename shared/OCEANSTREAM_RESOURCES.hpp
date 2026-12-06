/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#ifndef SWE_OCEANSTREAM_RESOURCES_HPP
#define SWE_OCEANSTREAM_RESOURCES_HPP
#include "OCEANSTREAM_GLONASS.hpp"
namespace OCEANSTREAM::RESOURCES {
using U64=unsigned long long;
constexpr U64 MAX=~U64{0};
enum class RESOURCE:unsigned { COMPUTE,MEMORY,NATIVE,RESEARCH,REVIEW,CUSTODY,COUNT };
constexpr unsigned WIDTH=static_cast<unsigned>(RESOURCE::COUNT);
enum class STATE:unsigned char { HOLD,INVALID,OVERFLOW,AVAILABLE,CONSTRAINED };
struct ESTIMATE { U64 optimistic{},likely{},pessimistic{},revision{},receipt{};bool known{}; };
struct DURATION { U64 numerator{},denominator{6};STATE state{STATE::HOLD}; };
constexpr DURATION estimate(const ESTIMATE& e) noexcept {
    if(!e.known||!e.revision||!e.receipt)return {};
    if(e.optimistic>e.likely||e.likely>e.pessimistic)return {0,6,STATE::INVALID};
    if(e.likely>MAX/4u)return {0,6,STATE::OVERFLOW};
    const U64 weighted=e.likely*4u;
    if(e.optimistic>MAX-weighted)return {0,6,STATE::OVERFLOW};
    const U64 partial=e.optimistic+weighted;
    if(e.pessimistic>MAX-partial)return {0,6,STATE::OVERFLOW};
    return {partial+e.pessimistic,6,STATE::AVAILABLE};
}
struct VECTOR { U64 units[WIDTH]{}; };
struct ALLOCATION { STATE state{STATE::HOLD};VECTOR before{},after{},missing{}; };
constexpr ALLOCATION inspect(const VECTOR& available,const VECTOR& demand) noexcept {
    ALLOCATION out{};out.before=available;out.after=available;bool fits=true;
    for(unsigned i=0;i<WIDTH;++i)if(demand.units[i]>available.units[i]){
        out.missing.units[i]=demand.units[i]-available.units[i];fits=false;
    }
    if(!fits){out.state=STATE::CONSTRAINED;return out;}
    for(unsigned i=0;i<WIDTH;++i)out.after.units[i]=available.units[i]-demand.units[i];
    out.state=STATE::AVAILABLE;return out;
}
static_assert(inspect(VECTOR{{1}},VECTOR{{2}}).after.units[0]==1);
static_assert(inspect(VECTOR{{2}},VECTOR{{1}}).after.units[0]==1);
}
#endif
