// SPDX-License-Identifier: 0BSD
#include "../include/PHYSIOLOGY_WHOLE_BODY_TASKMASTER.hpp"
namespace P=BOOLEANSTAR::ENGINE::PHYSIOLOGY;
namespace W=P::WHOLE_BODY;
namespace T=P::T;
using S=T::STATE;
using W::SYSTEM;
constexpr bool same(P::BALANCE b,P::U64 f,P::U64 a,P::U64 k,P::U64 w) noexcept {
    return b.free==f&&b.active==a&&b.retained==k&&b.released==w;
}
int main(){
    static W::ORGANISM body(256);
    constexpr T::SPEC key{T::FRAME::I_FRAME,{},{},100};
    T::REF refs[129]{};
    T::TICKET tickets[128]{},extra{};
    for(unsigned i=0;i<129;++i)
        if(body.submit(SYSTEM(i%12),i+1,key,refs[i])!=S::EXACT)return 1;
    for(unsigned i=0;i<128;++i)
        if(body.admit(SYSTEM(i%12),refs[i],2,tickets[i])!=S::EXACT)return 2;
    if(!body.audit()||body.alive()!=128||!same(body.balance(),0,256,0,0))return 3;
    for(unsigned s=0;s<12;++s){
        unsigned expected=128/12+(s<128%12?1:0);
        auto a=body.account(SYSTEM(s));
        if(a.leases!=expected||a.active!=2*expected)return 4;
    }
    if(body.admit(SYSTEM(8),refs[128],1,extra)!=S::HOLD)return 5;
    if(body.complete(SYSTEM(1),tickets[0],true,{{2,0},0,0},false)!=S::STALE||
       body.quota(SYSTEM(0),0)!=P::STATE::HOLD)return 6;
    if(body.complete(SYSTEM(0),tickets[0],true,{{1,0},1,0},false)!=S::EXACT||
       body.admit(SYSTEM(8),refs[128],1,extra)!=S::EXACT||
       body.retry(SYSTEM(0),tickets[0])!=S::STALE)return 7;
    for(unsigned i=1;i<128;++i)
        if(body.complete(SYSTEM(i%12),tickets[i],true,{{1,1},0,0},false)!=S::EXACT)return 8;
    if(body.complete(SYSTEM(8),extra,true,{{0,0},0,1},false)!=S::HOLD||
       body.complete(SYSTEM(8),extra,true,{{0,0},0,1},true)!=S::EXACT)return 9;
    if(!body.audit()||!same(body.balance(),254,0,1,1))return 10;
    T::REF update{};
    if(body.submit(SYSTEM(0),1,key,update)!=S::HOLD||
       body.reclaim(SYSTEM(1),refs[0],1,true)!=P::STATE::INVALID||
       body.reclaim(SYSTEM(0),refs[0],1,false)!=P::STATE::HOLD||
       body.reclaim(SYSTEM(0),refs[0],1,true)!=P::STATE::EXACT||
       body.reclaim(SYSTEM(0),refs[0],1,true)!=P::STATE::INVALID)return 11;
    if(body.quota(SYSTEM(0),4)!=P::STATE::EXACT||
       body.submit(SYSTEM(0),1,{T::FRAME::P_FRAME,refs[0],{},100},update)!=S::EXACT||
       body.admit(SYSTEM(0),update,5,extra)!=S::HOLD||
       body.admit(SYSTEM(0),update,4,extra)!=S::EXACT)return 12;
    if(body.complete(SYSTEM(0),extra,false,{{1,1},1,1},true)!=S::HOLD||
       !same(body.balance(),255,0,0,1)||!body.audit())return 13;
    if(body.admit(SYSTEM(0),update,4,extra)!=S::EXACT||
       body.retry(SYSTEM(0),extra)!=S::EXACT||
       body.cancel(SYSTEM(0),update)!=S::EXACT||!body.audit())return 14;
    // Cross-system reference dependency, quota and global slot limit.
    static W::ORGANISM wide(~0ULL);
    T::REF src{},dst{};
    if(wide.submit(SYSTEM::NERVOUS,1,key,src)!=S::EXACT||
       wide.submit(SYSTEM::GUTBIOME,4094,{T::FRAME::P_FRAME,src,{},100},dst)!=S::EXACT||
       wide.admit(SYSTEM::GUTBIOME,dst,1,extra)!=S::HOLD||
       wide.admit(SYSTEM::NERVOUS,src,~0ULL,extra)!=S::EXACT||
       wide.complete(SYSTEM::NERVOUS,extra,true,{{~0ULL,0},0,0},false)!=S::EXACT||
       wide.admit(SYSTEM::GUTBIOME,dst,1,extra)!=S::EXACT||
       wide.complete(SYSTEM::GUTBIOME,extra,true,{{0,1},0,0},false)!=S::EXACT||
       !wide.audit()||!same(wide.balance(),~0ULL,0,0,0))return 15;
    // Isolate slot saturation from capacity exhaustion.
    static W::ORGANISM slots(1024);
    for(unsigned i=0;i<129;++i)
        if(slots.submit(SYSTEM(i%12),i+1,key,refs[i])!=S::EXACT)return 16;
    for(unsigned i=0;i<128;++i)
        if(slots.admit(SYSTEM(i%12),refs[i],1,tickets[i])!=S::EXACT)return 17;
    if(slots.admit(SYSTEM(8),refs[128],1,extra)!=S::FULL||!slots.audit())return 18;
    for(unsigned i=0;i<128;++i)
        if(slots.retry(SYSTEM(i%12),tickets[i])!=S::EXACT)return 19;
    if(!slots.audit()||!same(slots.balance(),1024,0,0,0))return 20;
    return 0;
}
