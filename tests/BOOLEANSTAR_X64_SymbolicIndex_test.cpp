// SPDX-License-Identifier: 0BSD
#include "../include/BOOLEANSTAR_X64_SymbolicIndex.hpp"
namespace S=BOOLEANSTAR::SymbolicIndex;
using O=S::Op;using V=S::Status;
constexpr bool fixtures() noexcept {
    constexpr S::Access access{BOOLEANSTAR::Affine::Base::rsp,8,8,8,true};
    S::Footprint f{};
    if(S::resolve({-64,0,false},{0,3,true},access,40,f)!=V::validated||
       f.first!=-56||f.last!=-32||f.bytes!=8)return false;
    if(S::alias(f,{-24,-24,8,true})!=S::Alias::disjoint||
       S::alias(f,{-40,-40,8,true})!=S::Alias::may_overlap||
       S::alias({-40,-39,8,true},{-38,-37,8,true})!=S::Alias::must_overlap||
       S::alias({-40,-40,8,true},{-40,-40,8,true})!=S::Alias::identical||
       S::alias(f,{})!=S::Alias::unknown)return false;
    if(S::resolve({-64,0,false},{},access,40,f)!=V::incomplete||
       S::resolve({-64,0,false},{0,7,true},access,40,f)!=V::outside||
       S::resolve({-64,0,false},{0,BOOLEANSTAR::Affine::hi,true},access,40,f)!=V::overflow)return false;
    // Two branches establish distinct bounds; access sees their hull.
    constexpr S::Site graph[]{
      {O::adjust_rsp,0,0,-64,{},{},true},
      {O::branch,0,4,0,{},{},true},
      {O::set_index,0,0,0,{0,1,true},{},true},
      {O::jump,0,5,0,{},{},true},
      {O::set_index,0,0,0,{2,3,true},{},true},
      {O::access,0,0,0,{},access,true},
      {O::adjust_rsp,0,0,64,{},{},true},
      {O::exit,0,0,0,{},{},true}};
    S::Receipt<16> r{};
    if(S::validate(graph,8,64,40,true,r)!=V::validated||
       r.accesses[5].first!=-56||r.accesses[5].last!=-32||r.reachable!=8)return false;
    constexpr S::Site growing[]{
      {O::set_index,0,0,0,{0,0,true},{},true},
      {O::add_index,0,0,1,{},{},true},
      {O::branch,0,1,0,{},{},true},
      {O::exit,0,0,0,{},{},true}};
    if(S::validate<16,4>(growing,4,64,40,true,r)!=V::budget||r.reachable!=8)return false;
    constexpr S::Site unknown[]{
      {O::adjust_rsp,0,0,-64,{},{},true},
      {O::access,0,0,0,{},access,true},
      {O::adjust_rsp,0,0,64,{},{},true},
      {O::exit,0,0,0,{},{},true}};
    return S::validate(unknown,4,64,40,true,r)==V::incomplete;
}
static_assert(fixtures());
int main(){return fixtures()?0:1;}
