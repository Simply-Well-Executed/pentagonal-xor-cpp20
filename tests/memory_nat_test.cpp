// SPDX-License-Identifier: 0BSD
#include "../shared/MEMORY_BGP.hpp"
namespace M=MEMORY_NAT;
constexpr bool exercise() noexcept {
    int a=1,b=2,c=3;
    M::TABLE<2> t{1,1};
    const auto x=t.REGISTER(&a),y=t.REGISTER(&b);
    if(x.status!=M::STATUS::VALID||y.status!=M::STATUS::VALID||t.USED()!=2)return false;
    if(t.REGISTER(&a).handle.generation!=x.handle.generation||t.USED()!=2)return false;
    if(t.REGISTER(&c).status!=M::STATUS::FULL||t.RESOLVE(x.handle)!=&a)return false;
    if(t.WITHDRAW(x.handle)!=M::STATUS::VALID||t.RESOLVE(x.handle)!=nullptr)return false;
    const auto z=t.REGISTER(&c);
    if(z.handle.slot!=x.handle.slot||z.handle.generation==x.handle.generation||t.RESOLVE(x.handle)!=nullptr)return false;
    if(t.RESOLVE(z.handle)!=&c||t.WITHDRAW(x.handle)!=M::STATUS::STALE)return false;
    M::TABLE<2> other{1,2};
    other.REGISTER(&a);
    return other.RESOLVE(x.handle)==nullptr&&t.WITHDRAW(z.handle)==M::STATUS::VALID&&t.WITHDRAW(y.handle)==M::STATUS::VALID&&t.USED()==0;
}
static_assert(exercise());
static_assert(MEMORY_BGP::QUALIFY(MEMORY_BGP::PATH<3>{{1,2,3},3},4)==MEMORY_BGP::STATUS::VALID);
static_assert(MEMORY_BGP::QUALIFY(MEMORY_BGP::PATH<3>{{1,2,1},3},4)==MEMORY_BGP::STATUS::LOOP);
static_assert(MEMORY_BGP::QUALIFY(MEMORY_BGP::PATH<3>{{1,2,3},3},2)==MEMORY_BGP::STATUS::LOOP);
int main(){return exercise()?0:1;}
