// SPDX-License-Identifier: 0BSD
#pragma once
#include "BOOLEANSTAR_CALCI_THEORYMID.hpp"
#include "BOOLEANSTAR_CALCI_GOLD_ROUTES.hpp"
// THEORYMID/GOLD/P3/1. Separate from frozen GOLD/ROUTE/1.
namespace BOOLEANSTAR::CALCI::THEORYMID::Integrated {
namespace G=CALCI::GOLD;
using U=G::U;
inline constexpr unsigned P=3u;
struct Work {G::Metrics symbolic{};U pair_scores{},score_comparisons{},ledger_copies{},peak_live_terms{},geometry_steps{},selection_tests{},selection_writes{},reconcile_terms{},cache_reads{},cache_writes{};};
struct Choice {unsigned first{},second{};};
struct Schedule {Choice pairs[32]{};unsigned count{},source_count{};};
struct Receipt {THEORYMID::Receipt geometry{};G::Ledger canonical{};Work work{};unsigned remaining{};Schedule schedules[5]{};};
constexpr U score(const G::Ledger& a,const G::Ledger& b,Work& w) noexcept {
    U s=0;unsigned i=0,j=0;
    while(i<a.count&&j<b.count){
        ++w.score_comparisons;
        auto x=a.terms[i],y=b.terms[j];
        if(x.exponent<y.exponent)++i;
        else if(x.exponent>y.exponent)++j;
        else {
            if((x.multiplicity<0)!=(y.multiplicity<0)){
                unsigned p=unsigned(x.multiplicity<0?-x.multiplicity:x.multiplicity);
                unsigned q=unsigned(y.multiplicity<0?-y.multiplicity:y.multiplicity);
                s+=p<q?p:q;
            }
            ++i;++j;
        }
    }
    return s;
}
// Source ledgers remain immutable throughout a level. Cache each unordered
// pair exactly once; consumed indices are masked, never rescored.
// Internal domain: canonical ledgers produced by run(), at most 64.
constexpr unsigned pair_index(unsigned i,unsigned j) noexcept {
    return j*(j-1u)/2u+i; // 0 <= i < j < 64
}
constexpr bool schedule(const G::Ledger* bank,unsigned count,Schedule& out,Work& w) noexcept {
    if(!bank||!count||count>64)return false;
    U cache[2016]{};
    bool used[64]{};
    Schedule result{};result.source_count=count;
    for(unsigned i=0;i<count;++i)for(unsigned j=i+1;j<count;++j){
        cache[pair_index(i,j)]=score(bank[i],bank[j],w);
        ++w.pair_scores;++w.cache_writes;
    }
    for(unsigned left=count;left;){
        unsigned a=count,b=count;U best=0;
        for(unsigned i=0;i<count;++i){
            ++w.selection_tests;if(used[i])continue;
            if(a==count)a=i;
            for(unsigned j=i+1;j<count;++j){
                ++w.selection_tests;if(used[j])continue;
                U value=cache[pair_index(i,j)];++w.cache_reads;
                if(b==count||value>best){a=i;b=j;best=value;}
            }
        }
        if(a==count||result.count>=32)return false;
        result.pairs[result.count++]={a,b};
        used[a]=true;++w.selection_writes;--left;
        if(b!=count){used[b]=true;++w.selection_writes;--left;}
    }
    out=result;return true;
}
constexpr bool merge(G::Ledger& dst,const G::Ledger& src,Work& w) noexcept {
    for(unsigned i=0;i<src.count;++i)if(!G::insert(dst,src.terms[i],w.symbolic))return false;
    return true;
}
inline G::Status run(const U* weights,unsigned n,Route route,Point point,Receipt& out) noexcept {
    if(!weights||!n||n>64||!THEORYMID::valid(route)||!route.depth)return G::Status::invalid;
    Receipt r{};if(!transmit(point,route,r.geometry))return G::Status::hold;
    Point recovered{};if(!rx_route(r.geometry.result,route,recovered)||!THEORYMID::equal(point,recovered))return G::Status::hold;
    r.work.geometry_steps=2*route.depth;
    G::Ledger bank[64]{},next[64]{};
    for(unsigned i=0;i<n;++i){
        if(!weights[i]||weights[i]>~U(0)/2)return G::Status::hold;
        if(!G::insert(bank[i],{weights[i],-1},r.work.symbolic)||
           !G::insert(bank[i],{2*weights[i],1},r.work.symbolic))return G::Status::hold;
    }
    unsigned count=n;r.work.peak_live_terms=2*n;
    for(unsigned level=route.depth;level;--level){
        unsigned op=(route.code>>(2*(level-1)))&3u;
        unsigned dest=0;U source_terms=0,output_terms=0;
        for(unsigned i=0;i<count;++i)source_terms+=bank[i].count;
        if(op==3){
            Schedule plan{};
            if(!schedule(bank,count,plan,r.work))return G::Status::invalid;
            r.schedules[route.depth-level]=plan;
            for(unsigned k=0;k<plan.count;++k){
                auto pair=plan.pairs[k];
                next[dest].count=0;
                if(!merge(next[dest],bank[pair.first],r.work))return G::Status::hold;
                if(pair.second!=count){
                    if(!merge(next[dest],bank[pair.second],r.work))return G::Status::hold;
                    ++r.work.symbolic.merges;
                }
                output_terms+=next[dest++].count;
            }
        }else{
            unsigned group=op==1?3:2;
            for(unsigned k=0;k<count;){
                next[dest].count=0;unsigned members=0;
                for(;members<group&&k<count;++members,++k){
                    unsigned src=G::order(G::Op(op),count,k);
                    if(src>=count||!merge(next[dest],bank[src],r.work))return G::Status::hold;
                }
                r.work.symbolic.merges+=members-1;output_terms+=next[dest++].count;
            }
        }
        // Conservative live-record bound includes transient insertions.
        if(2*source_terms>r.work.peak_live_terms)r.work.peak_live_terms=2*source_terms;
        for(unsigned i=0;i<dest;++i){bank[i]=next[i];++r.work.ledger_copies;}
        count=dest;
    }
    U source_terms=0;
    for(unsigned i=0;i<count;++i){source_terms+=bank[i].count;r.work.reconcile_terms+=bank[i].count;if(!merge(r.canonical,bank[i],r.work))return G::Status::hold;}
    if(2*source_terms>r.work.peak_live_terms)r.work.peak_live_terms=2*source_terms;
    r.remaining=count;out=r;return G::Status::exact;
}
}
