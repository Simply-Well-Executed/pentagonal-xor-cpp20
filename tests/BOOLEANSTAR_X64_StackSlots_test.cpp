// SPDX-License-Identifier: 0BSD
#include "../include/BOOLEANSTAR_X64_StackSlots.hpp"
namespace B=BOOLEANSTAR::StackSlots;
namespace R=BOOLEANSTAR::RSP;
using O=B::Owner;using S=B::Status;using T=BOOLEANSTAR::CallStack::Transfer;
constexpr bool fixtures() noexcept {
    constexpr R::Transfer call{100,200,56,T::call};
    constexpr B::Slot good[]{{0,32,O::shadow,true},{32,8,O::argument,true},{40,8,O::local,true},{48,8,O::saved,true}};
    B::Snapshot s{100,200,56,8,0,T::call,good,4,true,true,true,true};
    if(B::check(s,call)!=S::validated)return false;
    constexpr B::Slot split[]{{0,16,O::shadow,true},{16,16,O::shadow,true},{32,8,O::argument,true}};
    s.slots=split;s.count=3;if(B::check(s,call)!=S::validated)return false;
    constexpr B::Slot overlap[]{{0,32,O::shadow,true},{32,8,O::argument,true},{24,8,O::spill,true}};
    s.slots=overlap;if(B::check(s,call)!=S::overlap)return false;
    constexpr B::Slot missing[]{{0,24,O::shadow,true},{32,8,O::argument,true}};
    s.slots=missing;s.count=2;if(B::check(s,call)!=S::missing_space)return false;
    constexpr B::Slot args[]{{0,32,O::shadow,true}};
    s.slots=args;s.count=1;if(B::check(s,call)!=S::missing_space)return false;
    s.slots=good;s.count=4;s.aliases_resolved=false;
    if(B::check(s,call)!=S::incomplete)return false;
    s.aliases_resolved=true;s.target=201;if(B::check(s,call)!=S::invalid)return false;
    constexpr R::Transfer tail{101,300,0,T::tail};
    constexpr B::Slot tg[]{{8,32,O::shadow,true},{40,8,O::argument,true}};
    B::Snapshot t{101,300,0,8,8,T::tail,tg,2,true,true,true,true};
    if(B::check(t,tail)!=S::validated)return false;
    t.incoming_arguments=0;if(B::check(t,tail)!=S::missing_space)return false;
    t.incoming_arguments=8;
    constexpr B::Slot ret[]{{0,8,O::padding,true},{8,32,O::shadow,true},{40,8,O::argument,true}};
    t.slots=ret;t.count=3;if(B::check(t,tail)!=S::invalid)return false;
    t.slots=tg;t.count=2;t.preserved_registers=false;
    if(B::check(t,tail)!=S::incomplete)return false;
    t.preserved_registers=true;
    s.target=200;
    R::Result<4> r{};r.transfers=2;r.edges[0]=call;r.edges[1]=tail;
    B::Snapshot both[]{t,s};
    if(B::validate(r,both,2)!=S::validated||B::validate(r,both,1)!=S::incomplete)return false;
    both[1]=t;return B::validate(r,both,2)!=S::incomplete;
}
static_assert(fixtures());
int main(){return fixtures()?0:1;}
