// SPDX-License-Identifier: 0BSD
#include "../include/BOOLEANSTAR_Instruction_Accounting.hpp"
namespace B=BOOLEANSTAR::Instruction;
constexpr bool fixtures() noexcept {
    constexpr B::Site s[]{{100,3,"mov"},{103,3,"ror"},{106,2,"xor"},{108,3,"add"},{111,2,"jne"}};
    constexpr B::Hit h[]{{100,1},{103,64},{106,64},{108,64},{111,64}};
    B::Totals t{};
    if(B::account(s,5,100,113,true,nullptr,0,false,t)!=B::Status::static_only||
       t.sites!=5||t.bytes!=13||!t.static_complete||t.dynamic_complete)return false;
    if(B::account(s,5,100,113,true,h,5,true,t)!=B::Status::counted||
       t.executions!=257||!t.dynamic_complete||
       t.dynamic_kind[static_cast<unsigned>(B::Kind::rotate_shift)]!=64)return false;
    constexpr B::Hit wrong[]{{101,1},{103,64},{106,64},{108,64},{111,64}};
    if(B::account(s,5,100,113,true,wrong,5,true,t)!=B::Status::trace_mismatch||t.executions!=257)return false;
    constexpr B::Site overlap[]{{100,4,"mov"},{103,3,"ror"}};
    if(B::account(overlap,2,100,113,true,nullptr,0,false,t)!=B::Status::overlapping)return false;
    constexpr B::Site unknown[]{{100,1,"unknown"}};
    if(B::account(unknown,1,100,113,true,nullptr,0,false,t)!=B::Status::unknown_mnemonic)return false;
    constexpr B::Hit overflow[]{{100,~B::U64(0)},{103,1},{106,0},{108,0},{111,0}};
    if(B::account(s,5,100,113,true,overflow,5,true,t)!=B::Status::overflow)return false;
    if(B::account(s,5,100,113,false,nullptr,0,false,t)!=B::Status::invalid)return false;
    if(B::account(s,5,100,113,true,h,5,false,t)!=B::Status::invalid)return false;
    if(B::account(s,5,100,113,true,h,4,true,t)!=B::Status::invalid)return false;
    constexpr B::Hit zero[]{{100,0},{103,0},{106,0},{108,0},{111,0}};
    if(B::account(s,5,100,113,true,zero,5,true,t)!=B::Status::counted||t.executions!=0||!t.dynamic_complete)return false;
    return true;
}
static_assert(fixtures());
int main(){return fixtures()?0:1;}
