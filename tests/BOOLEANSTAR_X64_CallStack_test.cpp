// SPDX-License-Identifier: 0BSD
#include "../include/BOOLEANSTAR_X64_CallStack.hpp"
namespace C=BOOLEANSTAR::CallStack;
constexpr bool fixtures() noexcept {
    constexpr C::Node n[]{{100,120,64,true,true,true},{200,220,128,true,true,true},{300,320,256,true,true,true},{400,420,512,true,true,true}};
    constexpr C::Edge e[]{{0,1,110,64,C::Transfer::call,true},{1,2,210,128,C::Transfer::call,true},{0,3,115,64,C::Transfer::call,true}};
    C::Bound b{};
    if(C::account(n,4,e,3,0,b)!=C::Status::bounded||b.bytes!=584)return false;
    constexpr C::Edge tail[]{{0,1,110,0,C::Transfer::tail,true},{1,2,210,128,C::Transfer::call,true}};
    if(C::account(n,4,tail,2,0,b)!=C::Status::bounded||b.bytes!=392)return false;
    constexpr C::Edge cycle[]{{0,1,110,64,C::Transfer::call,true},{1,0,210,128,C::Transfer::call,true}};
    if(C::account(n,4,cycle,2,0,b)!=C::Status::cycle||b.bytes!=392)return false;
    constexpr C::Edge badtail[]{{0,1,110,8,C::Transfer::tail,true}};
    if(C::account(n,4,badtail,1,0,b)!=C::Status::incomplete)return false;
    constexpr C::Edge unverified[]{{0,1,110,64,C::Transfer::call,false}};
    if(C::account(n,4,unverified,1,0,b)!=C::Status::incomplete)return false;
    constexpr C::Node missing[]{{100,120,64,true,false,true}};
    if(C::account(missing,1,nullptr,0,0,b)!=C::Status::incomplete)return false;
    constexpr C::Node huge[]{{100,120,~C::U64(0)-7,true,true,true},{200,220,8,true,true,true}};
    constexpr C::Edge over[]{{0,1,110,~C::U64(0)-7,C::Transfer::call,true}};
    if(C::account(huge,2,over,1,0,b)!=C::Status::overflow)return false;
    return C::account(n,4,nullptr,0,0,b)==C::Status::bounded&&b.bytes==64;
}
static_assert(fixtures());
int main(){return fixtures()?0:1;}
