// SPDX-License-Identifier: 0BSD
#include "../include/BOOLEANSTAR_X64_RegisterIntegrity.hpp"
namespace R=BOOLEANSTAR::RegisterIntegrity;
using O=R::Op;using S=R::Status;using G=R::Reg;
constexpr bool fixtures() noexcept {
    constexpr R::Range a{40,8,true},b{48,16,true},home{0,32,true};
    if(R::alias(a,b)!=R::Alias::disjoint||R::alias(a,a)!=R::Alias::identical||
       R::alias(a,{44,8,true})!=R::Alias::partial||
       R::alias(a,{0,8,false})!=R::Alias::unknown||
       R::alias(a,{~R::U64(0),2,true})!=R::Alias::unknown)return false;
    constexpr R::Site good[]{{O::save,G::rbx,a,0,true,false},
        {O::save,G::xmm6,b,0,true,false},{O::clobber,G::rbx,{},0,true,false},
        {O::clobber,G::xmm6,{},0,true,false},{O::call,G::rbx,home,0,true,true},
        {O::restore,G::xmm6,b,0,true,false},{O::restore,G::rbx,a,0,true,false},
        {O::ret,G::rbx,{},0,true,false}};
    R::Receipt out{};
    if(R::validate(good,8,64,true,out)!=S::validated||out.calls!=1||out.exits!=1)return false;
    constexpr R::Site bad[]{{O::save,G::rbx,a,0,true,false},
        {O::write,G::rbx,{44,1,true},0,true,false},{O::ret,G::rbx,{},0,true,false}};
    if(R::validate(bad,3,64,true,out)!=S::alias_conflict||out.reachable!=8)return false;
    constexpr R::Site lost[]{{O::clobber,G::r12,{},0,true,false},{O::ret,G::rbx,{},0,true,false}};
    if(R::validate(lost,2,64,true,out)!=S::unpreserved)return false;
    constexpr R::Site join[]{{O::branch,G::rbx,{},2,true,false},
        {O::clobber,G::rbx,{},0,true,false},{O::ret,G::rbx,{},0,true,false}};
    if(R::validate(join,3,64,true,out)!=S::join_conflict)return false;
    constexpr R::Site unknown[]{{O::write,G::rbx,{0,8,false},0,true,false},{O::ret,G::rbx,{},0,true,false}};
    if(R::validate(unknown,2,64,true,out)!=S::incomplete)return false;
    constexpr R::Site tail[]{{O::tail,G::rbx,{},0,true,true}};
    return R::validate(tail,1,0,true,out)==S::validated;
}
static_assert(fixtures());
int main(){return fixtures()?0:1;}
