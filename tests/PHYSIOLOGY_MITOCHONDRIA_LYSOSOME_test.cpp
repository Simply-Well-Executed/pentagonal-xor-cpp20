// SPDX-License-Identifier: 0BSD
#include "../include/PHYSIOLOGY_MITOCHONDRIA_LYSOSOME.hpp"
namespace P=BOOLEANSTAR::ENGINE::PHYSIOLOGY;
namespace M=P::CELL_METABOLISM;
namespace T=P::T;
using M::SYSTEM;using S=T::STATE;
constexpr bool energy(M::MITOCHONDRIA b,P::U64 a,P::U64 r,P::U64 s) noexcept {
    return b.available==a&&b.reserved==r&&b.spent==s;
}
int main(){
    static M::CELL cell(128,100);
    constexpr T::SPEC key{T::FRAME::I_FRAME,{},{},100};
    T::REF a{},b{};T::TICKET t{},u{};
    if(cell.submit(SYSTEM::NERVOUS,1,key,a)!=S::EXACT||
       cell.submit(SYSTEM::GUTBIOME,2,{T::FRAME::P_FRAME,a,{},100},b)!=S::EXACT)return 1;
    if(cell.admit(SYSTEM::GUTBIOME,b,8,20,u)!=S::HOLD||
       !energy(cell.budget(),100,0,0))return 2;
    if(cell.admit(SYSTEM::NERVOUS,a,128,60,t)!=S::EXACT||
       !energy(cell.budget(),40,60,0)||!cell.audit())return 3;
    if(cell.complete(SYSTEM::NERVOUS,t,61,true,{{64,32},32,0},false)!=S::CONTRADICTED||
       cell.complete(SYSTEM::GUTBIOME,t,20,true,{{64,32},32,0},false)!=S::STALE||
       cell.complete(SYSTEM::NERVOUS,t,20,true,{{64,32},0,32},false)!=S::HOLD||
       !energy(cell.budget(),40,60,0))return 4;
    if(cell.complete(SYSTEM::NERVOUS,t,20,false,{{64,32},32,0},false)!=S::HOLD||
       !energy(cell.budget(),80,0,20)||cell.balance().free!=128||!cell.audit())return 5;
    if(cell.admit(SYSTEM::NERVOUS,a,128,60,t)!=S::EXACT||
       cell.complete(SYSTEM::NERVOUS,t,30,true,{{64,32},32,0},false)!=S::EXACT||
       !energy(cell.budget(),50,0,50)||cell.balance().retained!=32)return 6;
    M::LYSOSOME r{SYSTEM::NERVOUS,a,16,1};
    if(cell.recycle(r,false)!=P::STATE::HOLD||cell.recycle(r,true)!=P::STATE::EXACT||
       cell.recycle(r,true)!=P::STATE::INVALID||cell.balance().retained!=16)return 7;
    r.sequence=2;r.system=SYSTEM::GUTBIOME;
    if(cell.recycle(r,true)!=P::STATE::INVALID)return 8;
    r.system=SYSTEM::NERVOUS;r.ref.generation++;
    if(cell.recycle(r,true)!=P::STATE::INVALID)return 9;
    r.ref=a;
    if(cell.recycle(r,true)!=P::STATE::EXACT||cell.balance().retained||
       !energy(cell.budget(),50,0,50)||!cell.audit())return 10;
    if(cell.admit(SYSTEM::GUTBIOME,b,8,51,u)!=S::HOLD||
       cell.admit(SYSTEM::GUTBIOME,b,8,50,u)!=S::EXACT||
       cell.retry(SYSTEM::GUTBIOME,u,50)!=S::EXACT||
       cell.admit(SYSTEM::GUTBIOME,b,8,1,u)!=S::HOLD||
       !energy(cell.budget(),0,0,100)||!cell.audit())return 11;
    static M::CELL wide(~0ULL,~0ULL);
    if(wide.submit(SYSTEM::MUSCULAR,4094,key,a)!=S::EXACT||
       wide.admit(SYSTEM::MUSCULAR,a,~0ULL,~0ULL,t)!=S::EXACT||
       wide.complete(SYSTEM::MUSCULAR,t,~0ULL,true,{{~0ULL,0},0,0},false)!=S::EXACT||
       !energy(wide.budget(),0,0,~0ULL)||!wide.audit())return 12;
    static M::CELL slots(256,256);
    T::REF refs[129]{};T::TICKET tickets[128]{};
    for(unsigned i=0;i<129;++i)
        if(slots.submit(SYSTEM(i%12),i+1,key,refs[i])!=S::EXACT)return 13;
    for(unsigned i=0;i<128;++i)
        if(slots.admit(SYSTEM(i%12),refs[i],1,1,tickets[i])!=S::EXACT)return 14;
    if(slots.admit(SYSTEM(8),refs[128],1,1,u)!=S::FULL||
       !energy(slots.budget(),128,128,0)||!slots.audit())return 15;
    for(unsigned i=0;i<128;++i)
        if(slots.retry(SYSTEM(i%12),tickets[i],1)!=S::EXACT)return 16;
    if(!energy(slots.budget(),128,0,128)||slots.balance().free!=256||!slots.audit())return 17;
    return 0;
}
