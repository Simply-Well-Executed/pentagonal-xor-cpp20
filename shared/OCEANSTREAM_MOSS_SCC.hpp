/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#ifndef SWE_OCEANSTREAM_MOSS_SCC_HPP
#define SWE_OCEANSTREAM_MOSS_SCC_HPP
#include "OCEANSTREAM_MOSS_TOPOLOGY.hpp"
namespace OCEANSTREAM::MOSS::SCC {
namespace T=TOPOLOGY;
enum class STATE:unsigned char { UNKNOWN,UNAFFECTED,CYCLIC,DOWNSTREAM };
template<unsigned N> struct REPORT {
    T::RESULT topology{T::RESULT::HOLD};
    T::U64 component[N]{};
    unsigned component_size[N]{};
    STATE state[N]{};
    unsigned components{},cyclic_nodes{},downstream_nodes{},unaffected_nodes{};
};
template<unsigned N,unsigned E> constexpr REPORT<N> inspect(const T::GRAPH<N,E>& graph) noexcept {
    REPORT<N> out{};
    const auto topology=T::inspect(graph);
    out.topology=topology.state;
    if(topology.state==T::RESULT::INVALID)return out;
    bool reach[N][N]{};
    for(unsigned i=0;i<graph.used;++i)
        reach[graph.edges[i].prerequisite][graph.edges[i].dependent]=true;
    for(unsigned k=0;k<N;++k)for(unsigned i=0;i<N;++i)for(unsigned j=0;j<N;++j)
        reach[i][j]=reach[i][j]||(reach[i][k]&&reach[k][j]);
    for(unsigned i=0;i<N;++i){
        T::U64 representative=graph.identity[i];
        unsigned members=0;
        for(unsigned j=0;j<N;++j){
            if(i!=j&&!(reach[i][j]&&reach[j][i]))continue;
            ++members;
            if(graph.identity[j]<representative)representative=graph.identity[j];
        }
        out.component[i]=representative;out.component_size[i]=members;
        if(graph.identity[i]==representative)++out.components;
    }
    for(unsigned i=0;i<N;++i){
        if(reach[i][i]){out.state[i]=STATE::CYCLIC;++out.cyclic_nodes;continue;}
        bool affected=false;
        for(unsigned j=0;j<N;++j)if(reach[j][j]&&reach[j][i]){affected=true;break;}
        if(affected){out.state[i]=STATE::DOWNSTREAM;++out.downstream_nodes;}
        else if(graph.inventory_complete){out.state[i]=STATE::UNAFFECTED;++out.unaffected_nodes;}
    }
    return out;
}
constexpr bool verify_scc() noexcept {
    T::GRAPH<4,3> g{{4,2,3,1},{{0,1,1},{1,0,2},{1,2,3}},3,true};
    const auto r=inspect(g);
    return r.components==3&&r.component[0]==2&&r.component[1]==2&&
       r.cyclic_nodes==2&&r.downstream_nodes==1&&r.unaffected_nodes==1&&
       r.state[2]==STATE::DOWNSTREAM&&r.state[3]==STATE::UNAFFECTED;
}
static_assert(verify_scc());
}
#endif
