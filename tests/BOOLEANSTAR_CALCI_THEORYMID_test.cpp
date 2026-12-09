// SPDX-License-Identifier: 0BSD
#include "../include/BOOLEANSTAR_CALCI_THEORYMID.hpp"
namespace C=BOOLEANSTAR::CALCI;
namespace T=C::THEORYMID;
constexpr bool check() noexcept {
    constexpr T::Point p{{1,2,true},{-2,3,true},{3,4,true}};
    for(unsigned i=0;i<4;++i){
        if(!C::equal(T::radius2(T::vertices[i]),{3,1,true}))return false;
        T::Point q{};if(!T::cousin6dam(T::vertices[i],q))return false;
        auto v=T::vertices[i];
        if(!T::equal(q,{{v.z.n,4,true},{v.x.n,4,true},{v.y.n,4,true}}))return false;
        for(unsigned j=i+1;j<4;++j){
            auto w=T::vertices[j];
            T::Point delta{C::add(v.x,C::neg(w.x)),C::add(v.y,C::neg(w.y)),C::add(v.z,C::neg(w.z))};
            if(!C::equal(T::radius2(delta),{8,1,true}))return false;
        }
    }
    T::Point q{};
    return T::tx_route(p,{0,0},q)&&T::equal(p,q)&&!T::tx_route(p,{0,6},q);
}
static_assert(check());
int main(){
    if(!check())return 1;
    constexpr T::Point points[]{
        {{1,2,true},{-2,3,true},{3,4,true}},
        {{3,1,true},{4,1,true},{5,1,true}},
        {{0,1,true},{0,1,true},{0,1,true}},
        {{-1,7,true},{2,5,true},{-3,11,true}}
    };
    unsigned routes=0;
    for(unsigned d=1;d<=5;++d)for(unsigned k=0;k<(1u<<(2*d));++k){
        T::Route r{k,d};unsigned parity=0;
        for(unsigned i=0;i<d;++i)parity^=(k>>(2*i))&3u;
        T::Route reconstructed{};
        for(unsigned i=d;i;--i)if(!T::push(reconstructed,T::Op((k>>(2*(i-1)))&3u)))return 2;
        if(reconstructed.code!=k||reconstructed.depth!=d)return 3;
        for(auto p:points){
            auto expected=p;
            if(parity&2u)expected.x.n=-expected.x.n;
            if(parity&1u)expected.y.n=-expected.y.n;
            if(((parity>>1)^(parity&1u))!=0)expected.z.n=-expected.z.n;
            T::Receipt receipt{};T::Point recovered{};
            if(!T::transmit(p,r,receipt)||!T::equal(receipt.result,expected)||
                receipt.route.code!=k||receipt.route.depth!=d)return 4;
            if(!T::rx_route(receipt.result,receipt.route,recovered)||!T::equal(p,recovered))return 5;
            if(!C::equal(T::pirsquared(p).pi_coefficient,T::pirsquared(receipt.result).pi_coefficient))return 6;
        }
        ++routes;
    }
    T::Route full{1023,5};T::Point sentinel=points[0];
    if(routes!=1364||T::push(full,T::Op::fold)||full.code!=1023||full.depth!=5)return 7;
    if(T::tx(points[0],T::Op(4),sentinel)||!T::equal(sentinel,points[0]))return 8;
    return 0;
}
