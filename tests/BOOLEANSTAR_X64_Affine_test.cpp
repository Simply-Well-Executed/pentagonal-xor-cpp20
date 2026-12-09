// SPDX-License-Identifier: 0BSD
#include "../include/BOOLEANSTAR_X64_Affine.hpp"
namespace A=BOOLEANSTAR::Affine;
using O=A::Op;using B=A::Base;using S=A::Status;
constexpr bool fixtures() noexcept {
    A::State st{-64,-32,true};A::Range x{},y{};
    constexpr A::Address rsp{B::rsp,24,0,1,8,false,false,true};
    constexpr A::Address rbp{B::rbp,-8,0,1,8,false,false,true};
    if(A::resolve(st,rsp,40,x)!=S::validated||x.begin!=-40||x.end!=-32||
       A::resolve(st,rbp,40,y)!=S::validated||A::alias(x,y)!=A::Alias::identical)return false;
    constexpr A::Address indexed{B::rsp,8,4,4,8,true,true,true};
    if(A::resolve(st,indexed,40,y)!=S::validated||A::alias(x,y)!=A::Alias::identical)return false;
    auto unknown=indexed;unknown.index_exact=false;
    if(A::resolve(st,unknown,40,y)!=S::incomplete)return false;
    unknown=indexed;unknown.index=A::hi;
    if(A::resolve(st,unknown,40,y)!=S::overflow)return false;
    if(A::resolve({-64,0,false},rbp,40,y)!=S::incomplete)return false;
    auto bad=rsp;bad.displacement=64;
    if(A::resolve(st,bad,40,y)!=S::outside)return false;
    bad.displacement=-8;if(A::resolve(st,bad,40,y)!=S::outside)return false;
    bad.displacement=72;if(A::resolve(st,bad,40,y)!=S::validated||y.begin!=8)return false;
    if(A::alias(x,{-36,-28})!=A::Alias::partial||A::alias(x,{-32,-24})!=A::Alias::disjoint)return false;
    constexpr A::Site path[]{
      {O::adjust_rsp,-64,{},0,true},{O::bind_rbp,32,{},0,true},
      {O::access,0,rsp,0,true},{O::access,0,rbp,0,true},
      {O::adjust_rsp,64,{},0,true},{O::forget_rbp,0,{},0,true},{O::exit,0,{},0,true}};
    A::Receipt<16> out{};
    if(A::validate(path,7,64,40,true,out)!=S::validated||out.reachable!=7||
       !out.resolved[2]||!out.resolved[3]||A::alias(out.ranges[2],out.ranges[3])!=A::Alias::identical)return false;
    constexpr A::Site join[]{{O::branch,0,{},2,true},{O::bind_rbp,0,{},0,true},{O::exit,0,{},0,true}};
    if(A::validate(join,3,64,40,true,out)!=S::join_conflict||out.reachable!=7)return false;
    A::I64 v=0;
    return !A::add(A::hi,1,v)&&!A::add(A::lo,-1,v)&&!A::scale(A::lo,2,v)&&A::scale(A::lo,1,v)&&v==A::lo;
}
static_assert(fixtures());
int main(){return fixtures()?0:1;}
