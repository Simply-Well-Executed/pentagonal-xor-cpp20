/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#ifndef SWE_OCEANSTREAM_MOSS_DAG_HPP
#define SWE_OCEANSTREAM_MOSS_DAG_HPP
#include "OCEANSTREAM_MOSS_SCC.hpp"
namespace OCEANSTREAM::MOSS::DAG {
namespace T=TOPOLOGY;
using T::U64;
template<unsigned N,unsigned E> struct REPORT {
    bool valid{},inventory_complete{};
    unsigned count{};
    U64 identity[N]{};
    unsigned member_of[N]{};
    bool cyclic[N]{},obstructed[N]{};
    bool adjacency[N][N]{};
    unsigned edge_from[E]{},edge_to[E]{};
    unsigned edge_count{},order[N]{},ordered{};
};
template<unsigned N,unsigned E> constexpr REPORT<N,E> inspect(const T::GRAPH<N,E>& graph) noexcept {
    REPORT<N,E> out{};
    const auto scc=SCC::inspect(graph);
    if(scc.topology==T::RESULT::INVALID)return out;
    out.inventory_complete=graph.inventory_complete;
    for(unsigned i=0;i<N;++i)
        if(graph.identity[i]==scc.component[i])out.identity[out.count++]=scc.component[i];
    for(unsigned i=0;i<out.count;++i)for(unsigned j=i+1;j<out.count;++j)
        if(out.identity[j]<out.identity[i]){
            const U64 tmp=out.identity[i];out.identity[i]=out.identity[j];out.identity[j]=tmp;
        }
    for(unsigned i=0;i<N;++i){
        unsigned c=0;
        while(c<out.count&&out.identity[c]!=scc.component[i])++c;
        if(c==out.count)return out;
        out.member_of[i]=c;
        if(scc.state[i]==SCC::STATE::CYCLIC)out.cyclic[c]=true;
        if(scc.state[i]==SCC::STATE::CYCLIC||scc.state[i]==SCC::STATE::DOWNSTREAM)out.obstructed[c]=true;
    }
    out.edge_count=graph.used;
    for(unsigned i=0;i<graph.used;++i){
        const auto& e=graph.edges[i];
        const unsigned a=out.member_of[e.prerequisite],b=out.member_of[e.dependent];
        out.edge_from[i]=a;out.edge_to[i]=b;
        if(a!=b)out.adjacency[a][b]=true;
    }
    unsigned incoming[N]{};bool emitted[N]{};
    for(unsigned i=0;i<out.count;++i)for(unsigned j=0;j<out.count;++j)
        if(out.adjacency[i][j])++incoming[j];
    for(unsigned step=0;step<out.count;++step){
        unsigned next=out.count;
        for(unsigned i=0;i<out.count;++i)if(!emitted[i]&&!incoming[i]){next=i;break;}
        if(next==out.count)return out;
        emitted[next]=true;out.order[out.ordered++]=next;
        for(unsigned j=0;j<out.count;++j)if(out.adjacency[next][j])--incoming[j];
    }
    out.valid=true;return out;
}
constexpr bool verify_dag() noexcept {
    T::GRAPH<3,4> g{{3,1,2},{{0,1,1},{1,0,2},{0,2,3},{1,2,4}},4,true};
    const auto r=inspect(g);
    return r.valid&&r.count==2&&r.ordered==2&&r.edge_count==4&&
        r.member_of[0]==0&&r.member_of[1]==0&&r.member_of[2]==1&&
        r.cyclic[0]&&!r.cyclic[1]&&r.obstructed[1]&&r.adjacency[0][1]&&
        r.edge_from[0]==r.edge_to[0]&&r.edge_from[2]==r.edge_from[3]&&r.edge_to[2]==r.edge_to[3];
}
static_assert(verify_dag());
}
#endif
