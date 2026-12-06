/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#ifndef SWE_OCEANSTREAM_PERT_VALIDATION_HPP
#define SWE_OCEANSTREAM_PERT_VALIDATION_HPP
#include "OCEANSTREAM_PERT.hpp"
namespace OCEANSTREAM::PERT::VALIDATION {
using U64=unsigned long long;
constexpr U64 MAX=~U64{0};
constexpr SOURCE source(U64 id,U64 o,U64 m,U64 p) noexcept {
    return {id,{o,m,p,1,1,true}};
}
constexpr bool exactness() noexcept {
    const auto d=duration(source(1,3,5,9));const auto f=cycles(d.ticks);
    return d.state==STATE::EXACT&&d.ticks==32&&f.numerator==16&&f.denominator==3;
}
constexpr bool boundary() noexcept {
    const auto z=duration(source(1,0,0,0)),m=duration(source(1,0,0,MAX));
    return z.state==STATE::EXACT&&z.ticks==0&&cycles(0).numerator==0&&
        cycles(0).denominator==1&&m.state==STATE::EXACT&&m.ticks==MAX;
}
constexpr bool overflow() noexcept {
    return duration(source(1,0,MAX/4+1,MAX/4+1)).state==STATE::OVERFLOW&&
        duration(source(1,MAX/4,MAX/4,MAX/4)).state==STATE::OVERFLOW&&
        duration(source(1,0,1,MAX)).state==STATE::OVERFLOW;
}
constexpr auto diamond() noexcept {
    return MOSS::TOPOLOGY::GRAPH<4,5>{{1,2,3,4},{{0,1,1},{0,2,2},{1,3,3},{2,3,4},{3,0,5}},4,true};
}
constexpr bool traversal() noexcept {
    const SOURCE e[4]{source(4,0,1,1),source(2,1,2,4),source(1,1,1,2),source(3,1,2,4)};
    const auto r=CALCULATE(diamond(),e,1);
    if(r.state!=STATE::EXACT||r.schedule.finish!=25)return false;
    constexpr U64 es[4]{0,7,7,20},ef[4]{7,20,20,25};
    for(unsigned i=0;i<4;++i){
        const auto& w=r.schedule.window[i];
        if(w.ES!=es[i]||w.EF!=ef[i]||w.LS!=es[i]||w.LF!=ef[i]||w.FLOAT||!w.critical)return false;
    }
    return true;
}
constexpr bool topology() noexcept {
    auto g=diamond();
    SOURCE e[4]{source(1,1,1,2),source(2,1,2,4),source(3,1,2,4),source(4,0,1,1)};
    auto r=CALCULATE(g,e,1);
    if(r.state!=STATE::EXACT||!r.schedule.critical_edge[0][1]||!r.schedule.critical_edge[0][2]||
       !r.schedule.critical_edge[1][3]||!r.schedule.critical_edge[2][3])return false;
    e[2]=source(3,1,1,2);r=CALCULATE(g,e,1);
    if(r.state!=STATE::EXACT||r.schedule.finish!=25||r.schedule.window[2].FLOAT!=6||
       r.schedule.window[2].critical)return false;
    g.used=5;r=CALCULATE(g,e,1);
    return r.state==STATE::HOLD&&r.schedule.state==GLONASS::STATE::CYCLIC;
}
constexpr bool integrity() noexcept {
    const auto g=diamond();
    SOURCE e[4]{source(1,1,1,2),source(2,1,2,4),source(3,1,2,4),source(4,0,1,1)};
    const auto r=CALCULATE(g,e,1);
    if(r.state!=STATE::EXACT)return false;
    for(unsigned i=0;i<4;++i){
        const auto& a=r.original[i];const auto& b=e[i];
        if(a.identity!=b.identity||a.estimate.optimistic!=b.estimate.optimistic||
           a.estimate.likely!=b.estimate.likely||a.estimate.pessimistic!=b.estimate.pessimistic||
           a.estimate.revision!=b.estimate.revision||a.estimate.receipt!=b.estimate.receipt||
           a.estimate.known!=b.estimate.known)return false;
    }
    e[0].estimate.known=false;if(CALCULATE(g,e,1).state!=STATE::HOLD)return false;
    e[0].estimate.known=true;e[0].estimate.receipt=0;if(CALCULATE(g,e,1).state!=STATE::HOLD)return false;
    e[0].estimate.receipt=1;e[0].estimate.revision=2;if(CALCULATE(g,e,1).state!=STATE::HOLD)return false;
    e[0].estimate.revision=1;e[0].identity=2;
    return CALCULATE(g,e,1).state==STATE::INVALID;
}
constexpr bool schedule_overflow() noexcept {
    const MOSS::TOPOLOGY::GRAPH<2,1> g{{1,2},{{0,1,1}},1,true};
    const SOURCE e[2]{source(1,0,0,MAX),source(2,0,0,1)};
    const auto r=CALCULATE(g,e,1);
    return r.state==STATE::OVERFLOW&&r.schedule.state==GLONASS::STATE::OVERFLOW&&r.schedule.count==0;
}
static_assert(exactness());static_assert(boundary());static_assert(overflow());
static_assert(traversal());static_assert(topology());static_assert(integrity());static_assert(schedule_overflow());
}
#endif
