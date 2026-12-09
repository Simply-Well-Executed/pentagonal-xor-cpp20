// SPDX-License-Identifier: 0BSD
#pragma once
// Closed-world fixed-stack call graph accounting. Not a disassembler.
// All nodes and edges must be independently reconciled to one linked image.
#include "BOOLEANSTAR_X64_Unwind.hpp"
namespace BOOLEANSTAR::CallStack {
using U64=Unwind::U64;
enum class Transfer:unsigned {call,tail};
enum class Status:unsigned {invalid, incomplete, cycle, overflow, bounded};
struct Node {
    U64 begin{},end{},fixed_delta{};
    bool frame_verified{},body_verified{},edges_complete{};
};
struct Edge {
    unsigned from{},to{};
    U64 site{},live_delta{};
    Transfer transfer{};
    bool verified{};
};
struct Bound {U64 bytes{};unsigned nodes{},edges{};};
constexpr bool sum(U64 a,U64 b,U64& out) noexcept {
    if(b>~U64(0)-a)return false;out=a+b;return true;
}
// Cap graph size for predictable workspace. Caller supplies a complete graph,
// including external helpers or independently qualified summaries.
// body_verified means no unmodeled RSP changes, exceptions, callbacks,
// indirect targets, recursion, or stack switching; every call-site live
// delta is independently verified and no greater than fixed_delta.
// Tail edges require proven restoration to entry RSP before transfer.
// Root entry RSP is the origin; root incoming return address is excluded.
template<unsigned MaxNodes=256,unsigned MaxEdges=4096>
constexpr Status account(const Node* nodes,unsigned n,const Edge* edges,
    unsigned m,unsigned root,Bound& output) noexcept {
    static_assert(MaxNodes>0&&MaxEdges>0);
    if(!nodes||!n||n>MaxNodes||m>MaxEdges||(!edges&&m)||root>=n)return Status::invalid;
    for(unsigned i=0;i<n;++i){
        const auto& v=nodes[i];
        if(v.begin>=v.end||(i&&nodes[i-1].end>v.begin)||v.fixed_delta%8)return Status::invalid;
        if(!v.frame_verified||!v.body_verified||!v.edges_complete)return Status::incomplete;
    }
    for(unsigned i=0;i<m;++i){
        const auto& e=edges[i];
        if(e.from>=n||e.to>=n)return Status::invalid;
        const auto& v=nodes[e.from];
        if(e.site<v.begin||e.site>=v.end||e.live_delta>v.fixed_delta||e.live_delta%8)return Status::invalid;
        if(e.transfer!=Transfer::call&&e.transfer!=Transfer::tail)return Status::invalid;
        if(!e.verified||(e.transfer==Transfer::tail&&e.live_delta!=0))return Status::incomplete;
        for(unsigned j=0;j<i;++j)
            if(edges[j].from==e.from&&edges[j].site==e.site&&edges[j].to==e.to)return Status::invalid;
    }
    // Bottom-up DAG relaxation: all successors must be solved first.
    // Reject cycles even if disconnected, so no unqualified graph is admitted.
    bool done[MaxNodes]{};U64 peak[MaxNodes]{};
    unsigned remaining=n;
    while(remaining){
        bool progress=false;
        for(unsigned i=0;i<n;++i){
            if(done[i])continue;
            bool ready=true;U64 high=nodes[i].fixed_delta;
            for(unsigned j=0;j<m;++j){
                const auto& e=edges[j];if(e.from!=i)continue;
                if(!done[e.to]){ready=false;break;}
                U64 base=e.live_delta,depth=0;
                if(e.transfer==Transfer::call&&!sum(base,8,base))return Status::overflow;
                if(!sum(base,peak[e.to],depth))return Status::overflow;
                if(depth>high)high=depth;
            }
            if(ready){done[i]=true;peak[i]=high;--remaining;progress=true;}
        }
        if(!progress)return Status::cycle;
    }
    output={peak[root],n,m};return Status::bounded;
}
}
