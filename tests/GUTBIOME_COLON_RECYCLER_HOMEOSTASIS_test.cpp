// SPDX-License-Identifier: 0BSD
#include "../include/GUTBIOME_COLON_RECYCLER_HOMEOSTASIS.hpp"
namespace P=BOOLEANSTAR::ENGINE::PHYSIOLOGY;
namespace T=P::T;
using S=T::STATE;
constexpr bool same(P::BALANCE b,P::U64 f,P::U64 a,P::U64 k,P::U64 w) noexcept {
    return b.free==f&&b.active==a&&b.retained==k&&b.released==w;
}
int main(){
    // Independent small-domain sum oracle; no overflow within fixture domain.
    unsigned cases=0;
    for(unsigned n=0;n<=8;++n)
    for(unsigned a=0;a<=8;++a)
    for(unsigned b=0;b<=8;++b)
    for(unsigned k=0;k<=8;++k)
    for(unsigned w=0;w<=8;++w){
        unsigned sum=a+b+k+w;
        auto expected=sum==n?P::STATE::EXACT:sum>n?P::STATE::CONTRADICTED:P::STATE::HOLD;
        if(P::INTEGRITY(n,{{a,b},k,w})!=expected)return 1;
        if(P::HOMEOSTASIS(n,{a,b,k,w})!=(sum==n))return 2;
        ++cases;
    }
    if(cases!=59049)return 3;
    static P::BODY body(128);
    T::REF refs[129]{};
    T::TICKET tickets[128]{},extra{};
    const T::SPEC key{T::FRAME::I_FRAME,{},{},100};
    for(unsigned i=0;i<129;++i)
        if(body.submit(i+1,key,refs[i])!=S::EXACT)return 4;
    for(unsigned i=0;i<128;++i)
        if(body.admit(refs[i],1,tickets[i])!=S::EXACT)return 5;
    if(!body.audit()||body.alive()!=128||!same(body.balance(),0,128,0,0))return 6;
    if(body.admit(refs[128],1,extra)!=S::HOLD)return 7;
    if(body.complete(tickets[0],true,{{1,1},0,0},true)!=S::CONTRADICTED||
       body.complete(tickets[0],true,{{0,0},0,1},false)!=S::HOLD||
       !same(body.balance(),0,128,0,0))return 8;
    if(body.complete(tickets[0],true,{{0,1},0,0},false)!=S::EXACT||
       body.admit(refs[128],1,extra)!=S::EXACT||
       body.complete(tickets[0],true,{{1,0},0,0},false)!=S::STALE)return 9;
    for(unsigned i=1;i<128;++i)
        if(body.complete(tickets[i],true,{{1,0},0,0},false)!=S::EXACT)return 10;
    if(body.complete(extra,true,{{0,0},1,0},false)!=S::EXACT||
       !same(body.balance(),127,0,1,0)||!body.audit())return 11;
    if(body.reclaim(1,false)!=P::STATE::HOLD||body.reclaim(1,true)!=P::STATE::EXACT)return 12;
    T::REF update{};
    if(body.submit(1,{T::FRAME::P_FRAME,refs[0],{},100},update)!=S::EXACT||
       body.admit(update,128,extra)!=S::EXACT)return 13;
    if(body.complete(extra,false,{{64,32},16,16},true)!=S::HOLD||
       !same(body.balance(),128,0,0,0)||body.committed_generation(1)!=refs[0].generation)return 14;
    if(body.admit(update,128,extra)!=S::EXACT||
       body.complete(extra,true,{{64,32},16,16},true)!=S::EXACT||
       !same(body.balance(),96,0,16,16)||!body.audit())return 15;
    if(body.reclaim(16,true)!=P::STATE::EXACT||!same(body.balance(),112,0,0,16))return 16;
    static P::BODY wide(~0ULL);
    T::REF w{};T::TICKET t{};
    if(wide.submit(4094,key,w)!=S::EXACT||wide.admit(w,~0ULL,t)!=S::EXACT||
       wide.complete(t,true,{{~0ULL-1,1},0,0},false)!=S::EXACT||
       !same(wide.balance(),~0ULL,0,0,0)||!wide.audit())return 17;
    if(wide.submit(1,key,w)!=S::EXACT||wide.admit(w,1,t)!=S::EXACT||
       wide.retry(t)!=S::EXACT||wide.cancel(w)!=S::EXACT||!wide.audit())return 18;
    return 0;
}
