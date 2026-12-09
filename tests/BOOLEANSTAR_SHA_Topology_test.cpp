// SPDX-License-Identifier: 0BSD
#include "../include/BOOLEANSTAR_SHA256.hpp"
#include "../include/BOOLEANSTAR_SHA512.hpp"
namespace T=BOOLEANSTAR::Topology;
using W32=unsigned int;
using W64=unsigned long long;
template<class W> constexpr bool rotations() noexcept {
    constexpr unsigned width=sizeof(W)*8;
    for(unsigned i=0;i<width;++i){
        const W x=W(1)<<i;
        for(unsigned j=0;j<width;++j)
            if(T::rotr(x,j)!=(W(1)<<((i+width-j)%width)))return false;
    }
    return T::rotr(W(1),width)==W(1);
}
// Verify recurrence at every generated word, not merely final digest.
template<class P> bool schedule() noexcept {
    using W=typename P::Word;
    W full[P::rounds]{},ring[16]{};
    for(unsigned seed=0;seed<16;++seed){
        for(unsigned i=0;i<16;++i)full[i]=ring[i]=W(~W(0)/W(i+1))^W(seed*37u+i);
        for(unsigned i=16;i<P::rounds;++i){
            full[i]=full[i-16]+P::small0(full[i-15])+full[i-7]+P::small1(full[i-2]);
            unsigned j=i&15u;
            ring[j]=ring[j]+P::small0(ring[(i-15)&15u])+ring[(i-7)&15u]+P::small1(ring[(i-2)&15u]);
            for(unsigned k=i-15;k<=i;++k)if(ring[k&15u]!=full[k])return false;
        }
    }
    return true;
}
int main(){
    if(!rotations<W32>()||!rotations<W64>())return 1;
    if(!schedule<BOOLEANSTAR::SHA256::Parameters>())return 2;
    if(!schedule<BOOLEANSTAR::SHA512::Parameters>())return 3;
    return 0;
}
