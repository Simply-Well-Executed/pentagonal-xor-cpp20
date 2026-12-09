// SPDX-License-Identifier: 0BSD
#pragma once
#include "BOOLEANSTAR_X64_CallStack.hpp"
// Abstract interpretation of independently decoded linked x64 instructions.
// Normal control flow only; no exceptions, interrupts, stack switches or
// unresolved indirect transfers. Not a decoder or proof of input provenance.
namespace BOOLEANSTAR::RSP {
using U64=CallStack::U64;
enum class Op:unsigned {neutral,reserve,release,jump,branch,call,ret,tail};
enum class Status:unsigned {invalid,incomplete,underflow,overflow,join_conflict,
    abi_violation,unrestored,frame_mismatch,validated};
struct Site {
    U64 rva{},target{},amount{};
    unsigned length{};
    Op op{};
    bool verified{};
};
struct Transfer {U64 site{},target{},live_delta{};CallStack::Transfer kind{};};
template<unsigned Capacity> struct Result {
    U64 peak{};unsigned reachable{},transfers{},exits{};
    Transfer edges[Capacity]{};
};
template<unsigned Capacity=1024>
constexpr Status validate(const Site* s,unsigned n,U64 begin,U64 end,
    U64 unwind_delta,bool coverage_verified,Result<Capacity>& output) noexcept {
    static_assert(Capacity>0);
    if(!s||!n||n>Capacity||begin>=end||unwind_delta%8)return Status::invalid;
    if(!coverage_verified)return Status::incomplete;
    // This profile requires contiguous decoded instruction coverage.
    U64 next=begin;
    for(unsigned i=0;i<n;++i){
        const auto& x=s[i];
        if(!x.verified)return Status::incomplete;
        if(x.rva!=next||!x.length||x.length>15||x.rva>=end||x.length>end-x.rva)return Status::invalid;
        next=x.rva+x.length;
        if(static_cast<unsigned>(x.op)>static_cast<unsigned>(Op::tail))return Status::invalid;
        const bool adjustment=x.op==Op::reserve||x.op==Op::release;
        if(adjustment?(!x.amount||x.amount%8):x.amount!=0)return Status::invalid;
        const bool target=x.op==Op::jump||x.op==Op::branch||x.op==Op::call||x.op==Op::tail;
        if(!target&&x.target)return Status::invalid;
        if((x.op==Op::call||x.op==Op::tail)&&x.target>=begin&&x.target<end)return Status::incomplete;
    }
    if(next!=end)return Status::invalid;
    bool seen[Capacity]{};U64 delta[Capacity]{};unsigned queue[Capacity]{};
    unsigned read=0,write=1;seen[0]=true;queue[0]=0;
    Result<Capacity> r{};
    auto propagate=[&](unsigned j,U64 d) constexpr noexcept {
        if(j>=n)return Status::invalid;
        if(seen[j])return delta[j]==d?Status::validated:Status::join_conflict;
        seen[j]=true;delta[j]=d;queue[write++]=j;return Status::validated;
    };
    while(read<write){
        const unsigned i=queue[read++];const auto& x=s[i];U64 d=delta[i];
        ++r.reachable;
        if(x.op==Op::reserve){if(!CallStack::sum(d,x.amount,d))return Status::overflow;}
        if(x.op==Op::release){if(x.amount>d)return Status::underflow;d-=x.amount;}
        if(d>r.peak)r.peak=d;
        if(d>unwind_delta)return Status::frame_mismatch;
        if(x.op==Op::call){
            // Windows x64 entry RSP mod 16 = 8; before CALL must be aligned,
            // with at least 32 bytes of reserved outgoing home space.
            // Actual home-space availability and callee ABI require evidence.
            if(d<32||d%16!=8)return Status::abi_violation;
            r.edges[r.transfers++]={x.rva,x.target,d,CallStack::Transfer::call};
        }
        if(x.op==Op::ret||x.op==Op::tail){
            if(d!=0)return Status::unrestored;
            if(x.op==Op::tail)r.edges[r.transfers++]={x.rva,x.target,0,CallStack::Transfer::tail};
            ++r.exits;continue;
        }
        if(x.op==Op::jump||x.op==Op::branch){
            unsigned j=0;while(j<n&&s[j].rva!=x.target)++j;
            const auto v=propagate(j,d);if(v!=Status::validated)return v;
            if(x.op==Op::jump)continue;
        }
        const auto v=propagate(i+1,d);if(v!=Status::validated)return v;
    }
    // Unreachable bytes, no normal exit, or inconsistent frame receipts HOLD.
    if(r.reachable!=n||!r.exits)return Status::incomplete;
    if(r.peak!=unwind_delta)return Status::frame_mismatch;
    output=r;return Status::validated;
}
}
