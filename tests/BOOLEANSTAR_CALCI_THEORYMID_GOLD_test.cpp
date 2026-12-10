// SPDX-License-Identifier: 0BSD
#include "../include/BOOLEANSTAR_CALCI_GOLD_PREFLIGHT.hpp"
namespace T=BOOLEANSTAR::CALCI::THEORYMID;
namespace I=T::Integrated;
namespace P=T::Preflight;
namespace G=BOOLEANSTAR::CALCI::GOLD;
// Independent score: Cartesian comparison, not the production merge walk.
static G::U reference_score(const G::Ledger& a,const G::Ledger& b){
    G::U s=0;
    for(unsigned i=0;i<a.count;++i)for(unsigned j=0;j<b.count;++j){
        auto x=a.terms[i],y=b.terms[j];
        if(x.exponent!=y.exponent||(x.multiplicity<0)==(y.multiplicity<0))continue;
        unsigned p=unsigned(x.multiplicity<0?-x.multiplicity:x.multiplicity);
        unsigned q=unsigned(y.multiplicity<0?-y.multiplicity:y.multiplicity);
        s+=p<q?p:q;
    }
    return s;
}
static bool verify_plan(const G::Ledger* bank,unsigned n,const I::Schedule& plan){
    bool used[64]{};
    if(plan.source_count!=n||plan.count!=(n+1)/2)return false;
    for(unsigned k=0;k<plan.count;++k){
        unsigned a=n,b=n;G::U best=0;
        for(unsigned i=0;i<n;++i)if(!used[i]){
            if(a==n)a=i;
            for(unsigned j=i+1;j<n;++j)if(!used[j]){
                auto value=reference_score(bank[i],bank[j]);
                if(b==n||value>best){a=i;b=j;best=value;}
            }
        }
        if(plan.pairs[k].first!=a||plan.pairs[k].second!=b)return false;
        used[a]=true;if(b!=n)used[b]=true;
    }
    return true;
}
static bool verify_route(const G::U* weights,unsigned n,T::Route route,const I::Receipt& r){
    G::Ledger bank[64]{},next[64]{};G::Metrics m{};
    for(unsigned i=0;i<n;++i){
        if(!G::insert(bank[i],{weights[i],-1},m)||!G::insert(bank[i],{2*weights[i],1},m))return false;
    }
    G::U expected_scores=0;unsigned count=n;
    for(unsigned level=0;level<route.depth;++level){
        unsigned op=(route.code>>(2*(route.depth-level-1)))&3u;
        unsigned dest=0;
        if(op==3){
            const auto& plan=r.schedules[level];
            if(!verify_plan(bank,count,plan))return false;
            expected_scores+=G::U(count)*(count-1)/2;
            for(unsigned k=0;k<plan.count;++k){
                next[dest].count=0;
                auto p=plan.pairs[k];
                for(unsigned i=0;i<bank[p.first].count;++i)
                    if(!G::insert(next[dest],bank[p.first].terms[i],m))return false;
                if(p.second!=count)for(unsigned i=0;i<bank[p.second].count;++i)
                    if(!G::insert(next[dest],bank[p.second].terms[i],m))return false;
                ++dest;
            }
        }else{
            if(r.schedules[level].count)return false;
            unsigned width=op==1?3:2;
            for(unsigned k=0;k<count;){
                next[dest].count=0;
                for(unsigned j=0;j<width&&k<count;++j,++k){
                    unsigned src=G::order(G::Op(op),count,k);
                    for(unsigned i=0;i<bank[src].count;++i)
                        if(!G::insert(next[dest],bank[src].terms[i],m))return false;
                }
                ++dest;
            }
        }
        for(unsigned i=0;i<dest;++i)bank[i]=next[i];
        count=dest;
    }
    return r.work.pair_scores==expected_scores&&r.work.cache_writes==expected_scores;
}
static bool cache_boundaries(){
    bool seen[2016]{};
    for(unsigned i=0;i<64;++i)for(unsigned j=i+1;j<64;++j){
        unsigned k=I::pair_index(i,j);
        if(k>=2016||seen[k])return false;seen[k]=true;
    }
    for(bool v:seen)if(!v)return false;
    G::Ledger bank[64]{};
    for(unsigned n=1;n<=64;++n){
        I::Schedule plan{};I::Work w{};
        if(!I::schedule(bank,n,plan,w)||!verify_plan(bank,n,plan)||
           w.pair_scores!=G::U(n)*(n-1)/2||w.cache_writes!=w.pair_scores)return false;
    }
    return true;
}
int main(){
    if(!cache_boundaries())return 7;
    constexpr T::Point origin{{1,2,true},{-2,3,true},{3,4,true}};
    constexpr G::U weights[]{1,2,2,3,4,6,8};
    constexpr G::U chain[]{3,6,12,24,48};
    constexpr G::U dense[]{1,1,1,1,1,1,1,1};
    constexpr G::U parity[]{6,10,14,18,22};
    constexpr G::U collision[]{99,100,101,102};
    int expected[17]{};
    for(auto a:weights){--expected[a];++expected[2*a];}
    unsigned routes=0;
    for(unsigned d=1;d<=5;++d)for(unsigned k=0;k<(1u<<(2*d));++k){
        T::Route route{k,d};I::Receipt x{};
        if(I::run(weights,7,route,origin,x)!=G::Status::exact)return 1;
        unsigned pos=0;
        for(unsigned e=1;e<=16;++e)if(expected[e]){
            if(pos>=x.canonical.count||x.canonical.terms[pos].exponent!=e||
               x.canonical.terms[pos].multiplicity!=expected[e])return 2;
            ++pos;
        }
        if(!verify_route(weights,7,route,x))return 8;
        if(pos!=x.canonical.count||x.geometry.route.code!=k||x.geometry.route.depth!=d)return 3;
        auto a=P::subset(chain,5,69,route,origin);
        auto b=P::subset(dense,8,4,route,origin);
        auto c=P::subset(parity,5,35,route,origin);
        auto h=P::subset(parity,5,2,route,origin);
        auto f=P::subset(collision,4,201,route,origin,true);
        if(a.state!=P::State::exact||a.count!=1||!a.symbolic_complete||
           b.state!=P::State::exact||b.count!=70||
           c.state!=P::State::unsat||h.state!=P::State::hold||
           f.state!=P::State::exact||f.count!=2||f.enumeration_nodes!=16)return 4;
        ++routes;
    }
    constexpr G::U zero[]{0,0};
    auto z=P::subset(zero,2,0,{0,1},origin);
    if(z.state!=P::State::exact||z.count!=4||z.symbolic_complete)return 5;
    return routes==1364?0:6;
}
