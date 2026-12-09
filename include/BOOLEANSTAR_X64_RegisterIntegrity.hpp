// SPDX-License-Identifier: 0BSD
#pragma once
// Abstract evidence accounting, not a machine-code decoder.
// Coordinates are offsets from a single verified frame origin.
namespace BOOLEANSTAR::RegisterIntegrity {
using U64=unsigned long long;
enum class Alias:unsigned {unknown,disjoint,identical,partial};
struct Range {U64 offset{},bytes{};bool resolved{};};
constexpr bool valid(Range r) noexcept {
    return r.resolved&&r.bytes&&r.bytes<=~U64(0)-r.offset;
}
constexpr Alias alias(Range a,Range b) noexcept {
    if(!valid(a)||!valid(b))return Alias::unknown;
    if(a.offset+a.bytes<=b.offset||b.offset+b.bytes<=a.offset)return Alias::disjoint;
    return a.offset==b.offset&&a.bytes==b.bytes?Alias::identical:Alias::partial;
}
// Register IDs use a private canonical order; XMM means low 128 bits.
enum class Reg:unsigned {rbx,rbp,rdi,rsi,r12,r13,r14,r15,
    xmm6,xmm7,xmm8,xmm9,xmm10,xmm11,xmm12,xmm13,xmm14,xmm15,count};
constexpr unsigned registers=static_cast<unsigned>(Reg::count);
constexpr unsigned width(Reg r) noexcept {
    const unsigned i=static_cast<unsigned>(r);
    return i<8?8:i<registers?16:0;
}
enum class Op:unsigned {neutral,save,clobber,restore,write,call,branch,jump,ret,tail};
enum class Status:unsigned {invalid,incomplete,alias_conflict,unpreserved,join_conflict,validated};
struct Site {
    Op op{};Reg reg{};Range memory{};unsigned target{};
    bool verified{},callee_preserves{};
};
struct State {
    bool original[registers]{},saved[registers]{};
    Range slot[registers]{};
    constexpr State() noexcept {for(unsigned i=0;i<registers;++i)original[i]=true;}
};
constexpr bool same(const State& a,const State& b) noexcept {
    for(unsigned i=0;i<registers;++i){
        if(a.original[i]!=b.original[i]||a.saved[i]!=b.saved[i])return false;
        if(a.saved[i]&&alias(a.slot[i],b.slot[i])!=Alias::identical)return false;
    }
    return true;
}
constexpr Status writes(const State& s,Range r) noexcept {
    if(!valid(r))return Status::incomplete;
    for(unsigned i=0;i<registers;++i)
        if(s.saved[i]&&alias(s.slot[i],r)!=Alias::disjoint)return Status::alias_conflict;
    return Status::validated;
}
struct Receipt {unsigned reachable{},exits{},calls{};};
template<unsigned Capacity=256>
constexpr Status validate(const Site* sites,unsigned n,U64 frame_bytes,bool coverage,Receipt& out) noexcept {
    if(!sites||!n||n>Capacity)return Status::invalid;
    if(!coverage)return Status::incomplete;
    State states[Capacity]{};bool seen[Capacity]{};unsigned queue[Capacity]{};
    unsigned head=0,tail=1;seen[0]=true;Receipt result{};
    auto propagate=[&](unsigned index,const State& s) constexpr noexcept {
        if(index>=n)return Status::invalid;
        if(seen[index])return same(states[index],s)?Status::validated:Status::join_conflict;
        seen[index]=true;states[index]=s;queue[tail++]=index;return Status::validated;
    };
    while(head<tail){
        const unsigned i=queue[head++];const auto& x=sites[i];State s=states[i];++result.reachable;
        if(!x.verified)return Status::incomplete;
        const unsigned r=static_cast<unsigned>(x.reg);
        const bool regop=x.op==Op::save||x.op==Op::restore||x.op==Op::clobber;
        if(regop&&r>=registers)return Status::invalid;
        const bool memop=x.op==Op::save||x.op==Op::restore||x.op==Op::write||x.op==Op::call;
        if(memop&&(!valid(x.memory)||x.memory.offset>frame_bytes||x.memory.bytes>frame_bytes-x.memory.offset))
            return Status::incomplete;
        switch(x.op){
        case Op::neutral:break;
        case Op::save:
            if(!s.original[r]||s.saved[r]||x.memory.bytes!=width(x.reg))return Status::unpreserved;
            {const auto v=writes(s,x.memory);if(v!=Status::validated)return v;}
            s.saved[r]=true;s.slot[r]=x.memory;break;
        case Op::clobber:s.original[r]=false;break;
        case Op::restore:
            if(!s.saved[r]||alias(s.slot[r],x.memory)!=Alias::identical)return Status::unpreserved;
            s.original[r]=true;s.saved[r]=false;s.slot[r]={};break;
        case Op::write:{const auto v=writes(s,x.memory);if(v!=Status::validated)return v;break;}
        case Op::call:{
            if(!x.callee_preserves||x.memory.bytes<32)return Status::incomplete;
            const auto v=writes(s,x.memory);if(v!=Status::validated)return v;
            ++result.calls;break;}
        case Op::ret:case Op::tail:
            if(x.op==Op::tail&&!x.callee_preserves)return Status::incomplete;
            for(unsigned j=0;j<registers;++j)if(!s.original[j]||s.saved[j])return Status::unpreserved;
            ++result.exits;continue;
        case Op::branch:case Op::jump:{
            const auto v=propagate(x.target,s);if(v!=Status::validated)return v;
            if(x.op==Op::jump)continue;break;}
        default:return Status::invalid;
        }
        const auto v=propagate(i+1,s);if(v!=Status::validated)return v;
    }
    if(result.reachable!=n||!result.exits)return Status::incomplete;
    out=result;return Status::validated;
}
}
