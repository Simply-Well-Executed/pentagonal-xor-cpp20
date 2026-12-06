/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#ifndef SWE_OCEANSTREAM_MOSS_TOPOLOGY_HPP
#define SWE_OCEANSTREAM_MOSS_TOPOLOGY_HPP
#include "OCEANSTREAM_MOSS.hpp"
namespace OCEANSTREAM::MOSS::TOPOLOGY {
using U64=OCEANSTREAM::MOSS::U64;
enum class RESULT:unsigned char { UNKNOWN,HOLD,ACYCLIC,CYCLIC,INVALID };
struct EDGE { unsigned prerequisite{},dependent{}; U64 receipt{}; };
template<unsigned N,unsigned E> struct GRAPH {
    static_assert(N>0u&&E>0u);
    U64 identity[N]{};
    EDGE edges[E]{};
    unsigned used{};
    bool inventory_complete{};
};
template<unsigned N> struct REPORT {
    RESULT state{RESULT::HOLD};
    unsigned order[N]{};
    bool residual[N]{};
    unsigned ordered{},remaining{};
};
template<unsigned N,unsigned E> constexpr REPORT<N> inspect(const GRAPH<N,E>& g) noexcept {
    REPORT<N> r{};
    unsigned incoming[N]{};
    bool emitted[N]{};
    if(g.used>E){r.state=RESULT::INVALID;return r;}
    for(unsigned i=0;i<N;++i){
        if(!g.identity[i]){r.state=RESULT::INVALID;return r;}
        for(unsigned j=0;j<i;++j)
            if(g.identity[i]==g.identity[j]){r.state=RESULT::INVALID;return r;}
    }
    for(unsigned i=0;i<g.used;++i){
        const auto& e=g.edges[i];
        if(e.prerequisite>=N||e.dependent>=N||!e.receipt){
            r.state=RESULT::INVALID;return r;
        }
        for(unsigned j=0;j<i;++j)
            if(g.edges[j].prerequisite==e.prerequisite&&g.edges[j].dependent==e.dependent){
                r.state=RESULT::INVALID;return r;
            }
        ++incoming[e.dependent];
    }
    for(unsigned step=0;step<N;++step){
        unsigned next=N;
        for(unsigned i=0;i<N;++i)
            if(!emitted[i]&&!incoming[i]&&(next==N||g.identity[i]<g.identity[next]))next=i;
        if(next==N)break;
        emitted[next]=true;r.order[r.ordered++]=next;
        for(unsigned i=0;i<g.used;++i)
            if(g.edges[i].prerequisite==next)--incoming[g.edges[i].dependent];
    }
    for(unsigned i=0;i<N;++i){r.residual[i]=!emitted[i];if(r.residual[i])++r.remaining;}
    r.state=r.remaining?RESULT::CYCLIC:g.inventory_complete?RESULT::ACYCLIC:RESULT::HOLD;
    return r;
}
constexpr bool verify_topology() noexcept {
    GRAPH<3,3> g{{3,1,2},{{1,2,1},{2,0,2},{0,1,3}},2,true};
    auto r=inspect(g);
    if(r.state!=RESULT::ACYCLIC||r.order[0]!=1||r.order[1]!=2||r.order[2]!=0)return false;
    g.used=3;
    if(inspect(g).state!=RESULT::CYCLIC)return false;
    g.used=2;g.inventory_complete=false;
    return inspect(g).state==RESULT::HOLD;
}
static_assert(verify_topology());
}
#endif
