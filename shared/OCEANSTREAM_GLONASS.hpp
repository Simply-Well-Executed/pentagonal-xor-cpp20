/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#ifndef SWE_OCEANSTREAM_GLONASS_HPP
#define SWE_OCEANSTREAM_GLONASS_HPP
#include "OCEANSTREAM_MOSS_DAG.hpp"
namespace OCEANSTREAM::GLONASS {
using U64=unsigned long long;
constexpr U64 MAX_TIME=~U64{0};
enum class STATE:unsigned char { HOLD,INVALID,CYCLIC,OVERFLOW,CALCULATED };
struct ESTIMATE { U64 identity{},duration{},revision{},receipt{}; bool known{}; };
struct WINDOW { U64 ES{},EF{},LS{},LF{},FLOAT{}; bool critical{}; };
template<unsigned N> struct REPORT {
    STATE state{STATE::HOLD};
    U64 revision{},finish{};
    unsigned count{};
    U64 identity[N]{};
    WINDOW window[N]{};
    bool critical_edge[N][N]{};
};
// Internal scheduling adapters; not replacements for coordinate traversal.
namespace detail {
struct THEADER {
    template<unsigned N,unsigned E> static constexpr STATE RUN(
        const MOSS::DAG::REPORT<N,E>& dag,const U64 (&duration)[N],REPORT<N>& out) noexcept {
        for(unsigned k=0;k<dag.count;++k){
            const unsigned v=dag.order[k];U64 earliest=0;
            for(unsigned u=0;u<dag.count;++u)
                if(dag.adjacency[u][v]&&out.window[u].EF>earliest)earliest=out.window[u].EF;
            if(duration[v]>MAX_TIME-earliest)return STATE::OVERFLOW;
            auto& w=out.window[v];w.ES=earliest;w.EF=earliest+duration[v];
            if(w.EF>out.finish)out.finish=w.EF;
        }
        return STATE::CALCULATED;
    }
};
struct DESCHEDULER {
    template<unsigned N,unsigned E> static constexpr STATE RUN(
        const MOSS::DAG::REPORT<N,E>& dag,const U64 (&duration)[N],REPORT<N>& out) noexcept {
        for(unsigned k=dag.count;k>0;--k){
            const unsigned v=dag.order[k-1];U64 latest=out.finish;
            for(unsigned u=0;u<dag.count;++u)
                if(dag.adjacency[v][u]&&out.window[u].LS<latest)latest=out.window[u].LS;
            if(latest<duration[v])return STATE::INVALID;
            auto& w=out.window[v];w.LF=latest;w.LS=latest-duration[v];
            if(w.LS<w.ES)return STATE::INVALID;
            w.FLOAT=w.LS-w.ES;w.critical=w.FLOAT==0;
        }
        return STATE::CALCULATED;
    }
};
}
// Finish-to-start, zero lag, common origin, unlimited parallel resources.
// Caller binds graph, estimates and receipt handles to one revision externally.
// Recalculation is pure; no dispatch authorization or historical mutation.
template<unsigned N,unsigned E> constexpr REPORT<N> CALCULATE(
    const MOSS::TOPOLOGY::GRAPH<N,E>& graph,const ESTIMATE (&estimates)[N],U64 revision) noexcept {
    REPORT<N> out{};out.revision=revision;
    if(!revision){out.state=STATE::INVALID;return out;}
    const auto dag=MOSS::DAG::inspect(graph);
    if(!dag.valid||dag.ordered!=dag.count){out.state=STATE::INVALID;return out;}
    for(unsigned i=0;i<dag.count;++i)
        if(dag.cyclic[i]){out.state=STATE::CYCLIC;return out;}
    if(!dag.inventory_complete)return out;
    if(dag.count!=N){out.state=STATE::INVALID;return out;}
    U64 duration[N]{};bool matched[N]{};
    for(unsigned i=0;i<N;++i){
        const auto& e=estimates[i];
        if(!e.known||!e.receipt||e.revision!=revision)return out;
        unsigned c=0;while(c<dag.count&&dag.identity[c]!=e.identity)++c;
        if(c==dag.count||matched[c]){out.state=STATE::INVALID;return out;}
        matched[c]=true;duration[c]=e.duration;
    }
    out.count=dag.count;
    for(unsigned i=0;i<out.count;++i)out.identity[i]=dag.identity[i];
    auto state=detail::THEADER::RUN(dag,duration,out);
    if(state==STATE::CALCULATED)state=detail::DESCHEDULER::RUN(dag,duration,out);
    if(state!=STATE::CALCULATED){
        REPORT<N> rejected{};rejected.revision=revision;rejected.state=state;return rejected;
    }
    for(unsigned u=0;u<out.count;++u)for(unsigned v=0;v<out.count;++v)
        out.critical_edge[u][v]=dag.adjacency[u][v]&&out.window[u].critical&&
            out.window[v].critical&&out.window[u].EF==out.window[v].ES;
    out.state=STATE::CALCULATED;return out;
}
constexpr bool verify_glonass() noexcept {
    MOSS::TOPOLOGY::GRAPH<4,5> g{{1,2,3,4},{{0,1,1},{0,2,2},{1,3,3},{2,3,4},{3,0,5}},4,true};
    ESTIMATE e[4]{{4,1,7,1,true},{2,3,7,2,true},{1,2,7,3,true},{3,3,7,4,true}};
    auto r=CALCULATE(g,e,7);
    if(r.state!=STATE::CALCULATED||r.finish!=6||!r.critical_edge[0][1]||
       !r.critical_edge[0][2]||!r.critical_edge[1][3]||!r.critical_edge[2][3])return false;
    e[3].duration=1;r=CALCULATE(g,e,7);
    if(r.finish!=6||r.window[2].FLOAT!=2||r.critical_edge[0][2])return false;
    e[3].known=false;if(CALCULATE(g,e,7).state!=STATE::HOLD)return false;
    e[3].known=true;g.used=5;if(CALCULATE(g,e,7).state!=STATE::CYCLIC)return false;
    g.used=4;e[2].duration=MAX_TIME;
    return CALCULATE(g,e,7).state==STATE::OVERFLOW;
}
static_assert(verify_glonass());
}
#endif
