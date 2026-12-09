// SPDX-License-Identifier: 0BSD
#include "../include/BOOLEANSTAR_CALCI_GOLD_ROUTES.hpp"
namespace G=BOOLEANSTAR::CALCI::GOLD;
int main(){
    constexpr G::U chain[]{1,2,4,8,16};
    constexpr G::U mixed[]{1,2,2,3,4,6,8};
    constexpr G::U scaled[]{3,6,12,24,48};
    constexpr G::U invalid[]{0,1};
    G::Receipt baseline{};
    G::Route first{};
    if(!G::route(1,0,first)||G::run(mixed,7,first,baseline)!=G::Status::exact)return 1;
    // Independent exponent multiplicity oracle for mixed weights.
    int expected[17]{};
    for(auto a:mixed){--expected[a];++expected[2*a];}
    unsigned routes=0;
    for(unsigned d=1;d<=5;++d)for(unsigned k=0;k<G::power3(d);++k){
        G::Route r{};G::Receipt x{},y{},z{};
        if(!G::route(d,k,r))return 2;
        if(G::run(chain,5,r,x)!=G::Status::exact||
           G::run(mixed,7,r,y)!=G::Status::exact||
           G::run(scaled,5,r,z)!=G::Status::exact)return 3;
        if(!G::same(y.canonical,baseline.canonical))return 4;
        unsigned pos=0;
        for(unsigned e=1;e<=16;++e)if(expected[e]){
            if(pos>=y.canonical.count||y.canonical.terms[pos].exponent!=e||
               y.canonical.terms[pos].multiplicity!=expected[e])return 5;
            ++pos;
        }
        if(pos!=y.canonical.count)return 6;
        for(unsigned t=0;t<=100;++t){
            unsigned a=0,b=0;
            for(unsigned mask=0;mask<32;++mask){
                G::U s=0,u=0;for(unsigned i=0;i<5;++i)if(mask&(1u<<i)){s+=chain[i];u+=scaled[i];}
                a+=s==t;b+=u==t;
            }
            auto p=G::extract(x.canonical,t),q=G::extract(z.canonical,t);
            if(p.status!=G::Status::exact||q.status!=G::Status::exact||p.value!=a||q.value!=b)return 7;
        }
        ++routes;
    }
    G::Receipt sentinel{};
    if(routes!=363||G::route(6,0,first)||G::run(invalid,2,first,sentinel)!=G::Status::hold)return 8;
    return 0;
}
