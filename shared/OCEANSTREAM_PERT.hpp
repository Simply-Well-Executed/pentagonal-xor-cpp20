/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#ifndef SWE_OCEANSTREAM_PERT_HPP
#define SWE_OCEANSTREAM_PERT_HPP
#include "OCEANSTREAM_RESOURCES.hpp"
namespace OCEANSTREAM::PERT {
using U64=unsigned long long;
constexpr U64 TICKS_PER_CYCLE=6;
enum class STATE:unsigned char { HOLD,INVALID,OVERFLOW,EXACT };
struct SOURCE { U64 identity{};RESOURCES::ESTIMATE estimate{}; };
struct EXACT_DURATION { STATE state{STATE::HOLD};U64 ticks{}; };
struct FRACTION { U64 numerator{},denominator{1}; };
constexpr U64 gcd(U64 a,U64 b) noexcept {while(b){const U64 r=a%b;a=b;b=r;}return a;}
constexpr FRACTION cycles(U64 ticks) noexcept {
    const U64 d=gcd(ticks,TICKS_PER_CYCLE);return {ticks/d,TICKS_PER_CYCLE/d};
}
constexpr EXACT_DURATION duration(const SOURCE& source) noexcept {
    if(!source.identity)return {STATE::INVALID,0};
    const auto r=RESOURCES::estimate(source.estimate);
    switch(r.state){
        case RESOURCES::STATE::AVAILABLE:return r.denominator==TICKS_PER_CYCLE?EXACT_DURATION{STATE::EXACT,r.numerator}:EXACT_DURATION{STATE::INVALID,0};
        case RESOURCES::STATE::INVALID:return {STATE::INVALID,0};
        case RESOURCES::STATE::OVERFLOW:return {STATE::OVERFLOW,0};
        default:return {};
    }
}
template<unsigned N> struct REPORT {
    STATE state{STATE::HOLD};U64 ticks_per_cycle{TICKS_PER_CYCLE};
    SOURCE original[N]{};GLONASS::REPORT<N> schedule{};
};
template<unsigned N,unsigned E> constexpr REPORT<N> CALCULATE(
 const MOSS::TOPOLOGY::GRAPH<N,E>& graph,const SOURCE (&sources)[N],U64 revision) noexcept {
    REPORT<N> out{};
    for(unsigned i=0;i<N;++i)out.original[i]=sources[i];
    if(!revision){out.state=STATE::INVALID;return out;}
    GLONASS::ESTIMATE exact[N]{};
    for(unsigned i=0;i<N;++i){
        const auto& s=sources[i];const auto& e=s.estimate;
        if(e.revision!=revision)return out;
        const auto d=duration(s);
        if(d.state!=STATE::EXACT){out.state=d.state;return out;}
        exact[i]={s.identity,d.ticks,e.revision,e.receipt,true};
    }
    out.schedule=GLONASS::CALCULATE(graph,exact,revision);
    switch(out.schedule.state){
        case GLONASS::STATE::CALCULATED:out.state=STATE::EXACT;break;
        case GLONASS::STATE::OVERFLOW:out.state=STATE::OVERFLOW;break;
        case GLONASS::STATE::INVALID:out.state=STATE::INVALID;break;
        default:out.state=STATE::HOLD;break;
    }
    return out;
}
static_assert(cycles(32).numerator==16&&cycles(32).denominator==3);
static_assert(cycles(276).numerator==46&&cycles(276).denominator==1);
}
#endif
