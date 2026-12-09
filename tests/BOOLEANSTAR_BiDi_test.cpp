// SPDX-License-Identifier: 0BSD
#include "../include/BOOLEANSTAR_BiDi.hpp"
namespace B=BOOLEANSTAR::BiDi;
template<B::U64 N> bool exhaustive() noexcept {
    constexpr unsigned limit=1u<<N;
    for(unsigned x=0;x<limit;++x)for(unsigned k=0;k<limit;++k)
        for(unsigned r=0;r<N;++r){
            B::Lane<N> a{},key{},y{},z{},q{},back{};
            a.data[0]=B::Byte(x);key.data[0]=B::Byte(k);
            const unsigned mask=limit-1;
            const unsigned v=x^k;
            const unsigned expected=((v<<r)|(v>>(N-r)))&mask;
            if(B::TX(a,key,r,y)!=B::Status::transformed||y.data[0]!=expected||
               B::RX(y,key,r,z)!=B::Status::transformed||!B::equal(a,z)||
               B::RX(a,key,r,q)!=B::Status::transformed||
               B::TX(q,key,r,back)!=B::Status::transformed||!B::equal(a,back))return false;
        }
    return true;
}
template<B::U64 N> bool boundary() noexcept {
    B::Lane<N> x{},key{},y{},z{};
    for(B::U64 i=0;i<N;++i){x.set(i,i%3==0);key.set(i,i%5==0);}
    constexpr B::U64 rotations[]{0,1,N-1,N,N+1,~B::U64(0)};
    for(auto r:rotations){
        if(B::TX(x,key,r,y)!=B::Status::transformed||!y.canonical()||
           B::RX(y,key,r,z)!=B::Status::transformed||!B::equal(x,z))return false;
        for(B::U64 i=0;i<N;++i)
            if(y.get((i+r%N)%N)!=(x.get(i)!=key.get(i)))return false;
    }
    return true;
}
constexpr bool rejects() noexcept {
    B::Lane<13> a{},k{},out{};out.data[0]=77;auto original=out;
    if(B::TX(a,k,0,a)!=B::Status::invalid||B::TX(a,k,0,k)!=B::Status::invalid)return false;
    if(B::transform(static_cast<B::Direction>(9),a,k,0,out)!=B::Status::invalid||!B::equal(out,original))return false;
    a.data[1]=0x80;
    if(B::TX(a,k,0,out)!=B::Status::noncanonical||!B::equal(out,original))return false;
    a.data[1]=0;k.data[1]=0x80;
    return B::RX(a,k,0,out)==B::Status::noncanonical&&B::equal(out,original)&&!out.set(13,true);
}
static_assert(rejects());
int main(){
    if(!B::origin_witness()||!rejects())return 1;
    if(!exhaustive<1>()||!exhaustive<2>()||!exhaustive<3>()||!exhaustive<4>()||
       !exhaustive<5>()||!exhaustive<6>()||!exhaustive<7>()||!exhaustive<8>())return 2;
    if(!boundary<9>()||!boundary<13>()||!boundary<31>()||!boundary<32>()||!boundary<33>()||
       !boundary<63>()||!boundary<64>()||!boundary<65>()||!boundary<127>()||!boundary<128>()||
       !boundary<129>()||!boundary<255>()||!boundary<256>()||!boundary<257>()||!boundary<511>()||
       !boundary<512>()||!boundary<513>()||!boundary<1025>())return 3;
    return 0;
}
