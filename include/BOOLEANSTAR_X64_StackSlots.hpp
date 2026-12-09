// SPDX-License-Identifier: 0BSD
#pragma once
#include "BOOLEANSTAR_X64_RSP.hpp"
// Call-site ownership snapshots derived from independently verified liveness,
// alias and ABI evidence. Not a machine-code decoder or liveness analysis.
namespace BOOLEANSTAR::StackSlots {
using U64=RSP::U64;
enum class Owner:unsigned {local,saved,spill,shadow,argument,padding};
enum class Status:unsigned {invalid,incomplete,overlap,missing_space,validated};
struct Slot {U64 offset{},bytes{};Owner owner{};bool verified{};};
// Coordinates are unsigned offsets above pre-transfer RSP for normal calls,
// and above entry RSP for tail transfers. Intervals are half-open.
struct Snapshot {
    U64 site{},target{},live_delta{},stack_arguments{},incoming_arguments{};
    CallStack::Transfer kind{};
    const Slot* slots{};unsigned count{};
    bool coverage{},aliases_resolved{},callee_abi{},preserved_registers{};
};
constexpr bool inside(U64 off,U64 bytes,U64 limit) noexcept {
    return bytes&&off<=limit&&bytes<=limit-off;
}
constexpr Status check(const Snapshot& s,const RSP::Transfer& t) noexcept {
    if(s.site!=t.site||s.target!=t.target||s.live_delta!=t.live_delta||s.kind!=t.kind||
       (!s.slots&&s.count)||s.count>1024||s.stack_arguments%8||s.incoming_arguments%8)
        return Status::invalid;
    if(!s.coverage||!s.aliases_resolved||!s.callee_abi||!s.preserved_registers)return Status::incomplete;
    U64 base=0,limit=s.live_delta;
    if(s.kind==CallStack::Transfer::call){
        if(limit<32||limit%16!=8)return Status::invalid;
    }else if(s.kind==CallStack::Transfer::tail){
        if(s.live_delta||s.stack_arguments>s.incoming_arguments)return Status::missing_space;
        base=8; // skip protected incoming return address
        if(!CallStack::sum(40,s.incoming_arguments,limit))return Status::invalid;
    }else return Status::invalid;
    U64 argstart=base+32,argend=0;
    if(!CallStack::sum(argstart,s.stack_arguments,argend)||argend>limit)return Status::missing_space;
    U64 shadow=0,args=0;
    for(unsigned i=0;i<s.count;++i){
        const auto& x=s.slots[i];
        if(!x.verified)return Status::incomplete;
        if(!inside(x.offset,x.bytes,limit)||x.offset<base||
           static_cast<unsigned>(x.owner)>static_cast<unsigned>(Owner::padding))return Status::invalid;
        const U64 end=x.offset+x.bytes;
        for(unsigned j=0;j<i;++j){
            const auto& y=s.slots[j];
            if(x.offset<y.offset+y.bytes&&y.offset<end)return Status::overlap;
        }
        if(x.owner==Owner::shadow){
            if(x.offset<base||end>argstart)return Status::invalid;
            shadow+=x.bytes;
        }else if(x.owner==Owner::argument){
            if(x.offset<argstart||end>argend)return Status::invalid;
            args+=x.bytes;
        }else{
            if(x.offset<argend)return Status::overlap;
            if(s.kind==CallStack::Transfer::tail&&x.owner!=Owner::padding)return Status::invalid;
        }
    }
    if(shadow!=32||args!=s.stack_arguments)return Status::missing_space;
    return Status::validated;
}
template<unsigned N> constexpr Status validate(const RSP::Result<N>& rsp,
    const Snapshot* snapshots,unsigned count) noexcept {
    if(count!=rsp.transfers||count>N||(!snapshots&&count))return Status::incomplete;
    for(unsigned i=0;i<count;++i){
        unsigned match=count;
        for(unsigned j=0;j<count;++j)if(snapshots[j].site==rsp.edges[i].site){
            if(match!=count)return Status::invalid;match=j;
        }
        if(match==count)return Status::incomplete;
        const auto v=check(snapshots[match],rsp.edges[i]);if(v!=Status::validated)return v;
    }
    return Status::validated;
}
}
