// SPDX-License-Identifier: 0BSD
#include "../include/BOOLEANSTAR_X64_RSP.hpp"
namespace R=BOOLEANSTAR::RSP;
using O=R::Op;
using S=R::Status;
constexpr bool fixtures() noexcept {
    R::Result<16> out{};
    // All instruction sizes are synthetic decoded-record fixtures.
    constexpr R::Site good[]{
        {100,0,40,4,O::reserve,true},
        {104,110,0,2,O::branch,true},
        {106,200,0,4,O::call,true},
        {110,0,40,4,O::release,true},
        {114,0,0,1,O::ret,true}};
    if(R::validate(good,5,100,115,40,true,out)!=S::validated||
       out.peak!=40||out.reachable!=5||out.transfers!=1||out.exits!=1||
       out.edges[0].site!=106||out.edges[0].target!=200||out.edges[0].live_delta!=40)return false;
    constexpr R::Site tail[]{{100,0,40,4,O::reserve,true},{104,0,40,4,O::release,true},
        {108,200,0,5,O::tail,true}};
    if(R::validate(tail,3,100,113,40,true,out)!=S::validated||
       out.transfers!=1||out.edges[0].live_delta!=0||
       out.edges[0].kind!=BOOLEANSTAR::CallStack::Transfer::tail)return false;
    constexpr R::Site join[]{{100,106,0,2,O::branch,true},{102,0,8,4,O::reserve,true},
        {106,0,0,1,O::ret,true}};
    if(R::validate(join,3,100,107,8,true,out)!=S::join_conflict)return false;
    constexpr R::Site loop[]{{100,0,40,4,O::reserve,true},{104,104,0,2,O::branch,true},
        {106,0,40,4,O::release,true},{110,0,0,1,O::ret,true}};
    if(R::validate(loop,4,100,111,40,true,out)!=S::validated)return false;
    constexpr R::Site growing[]{{100,0,8,4,O::reserve,true},{104,100,0,2,O::branch,true},
        {106,0,8,4,O::release,true},{110,0,0,1,O::ret,true}};
    if(R::validate(growing,4,100,111,8,true,out)!=S::join_conflict)return false;
    constexpr R::Site badabi[]{{100,0,32,4,O::reserve,true},{104,200,0,5,O::call,true},
        {109,0,32,4,O::release,true},{113,0,0,1,O::ret,true}};
    if(R::validate(badabi,4,100,114,32,true,out)!=S::abi_violation)return false;
    constexpr R::Site under[]{{100,0,8,4,O::release,true},{104,0,0,1,O::ret,true}};
    if(R::validate(under,2,100,105,8,true,out)!=S::underflow)return false;
    constexpr R::Site unrestored[]{{100,0,8,4,O::reserve,true},{104,200,0,5,O::tail,true}};
    if(R::validate(unrestored,2,100,109,8,true,out)!=S::unrestored)return false;
    constexpr R::Site unknown[]{{100,0,0,1,O::ret,false}};
    if(R::validate(unknown,1,100,101,0,true,out)!=S::incomplete)return false;
    if(R::validate(good,5,100,115,48,true,out)!=S::frame_mismatch)return false;
    if(R::validate(good,5,100,115,40,false,out)!=S::incomplete)return false;
    constexpr R::Site badtarget[]{{100,101,0,2,O::jump,true},{102,0,0,1,O::ret,true}};
    if(R::validate(badtarget,2,100,103,0,true,out)!=S::invalid)return false;
    return out.peak==40&&out.reachable==4;
}
static_assert(fixtures());
int main(){return fixtures()?0:1;}
