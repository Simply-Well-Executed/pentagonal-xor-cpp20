// SPDX-License-Identifier: 0BSD
#pragma once
#include "BOOLEANSTAR_X64_RegisterIntegrity.hpp"
// Exact affine coordinates relative to entry RSP, not virtual addresses.
// Externally verified decoded semantics required. No pointer provenance guesses.
namespace BOOLEANSTAR::Affine {
using I64=long long;using U64=unsigned long long;
inline constexpr I64 hi=9223372036854775807LL,lo=-hi-1;
constexpr bool add(I64 a,I64 b,I64& out) noexcept {
    if((b>0&&a>hi-b)||(b<0&&a<lo-b))return false;
    out=a+b;return true;
}
constexpr bool scale(I64 a,unsigned s,I64& out) noexcept {
    if(s!=1&&s!=2&&s!=4&&s!=8)return false;
    if(a>hi/I64(s)||a<lo/I64(s))return false;
    out=a*I64(s);return true;
}
enum class Base:unsigned {rsp,rbp};
struct State {I64 rsp{},rbp{};bool rbp_known{};};
constexpr bool same(State a,State b) noexcept {
    return a.rsp==b.rsp&&a.rbp_known==b.rbp_known&&(!a.rbp_known||a.rbp==b.rbp);
}
enum class Status:unsigned {invalid,incomplete,overflow,outside,join_conflict,validated};
struct Address {
    Base base{};I64 displacement{},index{};unsigned scale_factor{1};
    U64 bytes{};bool indexed{},index_exact{},verified{};
};
struct Range {I64 begin{},end{};};
constexpr Status resolve(State s,Address a,U64 incoming_bytes,Range& out) noexcept {
    if(!a.verified)return Status::incomplete;
    if(s.rsp>0||!a.bytes||a.bytes>U64(hi)||incoming_bytes>U64(hi))return Status::invalid;
    if(a.base!=Base::rsp&&a.base!=Base::rbp)return Status::invalid;
    if(a.base==Base::rbp&&!s.rbp_known)return Status::incomplete;
    I64 k=0,p=0,q=0;
    if(a.indexed){
        if(!a.index_exact)return Status::incomplete;
        if(a.scale_factor!=1&&a.scale_factor!=2&&a.scale_factor!=4&&a.scale_factor!=8)return Status::invalid;
        if(!scale(a.index,a.scale_factor,k))return Status::overflow;
    }else if(a.index||a.scale_factor!=1)return Status::invalid;
    if(!add(a.base==Base::rsp?s.rsp:s.rbp,a.displacement,p)||!add(p,k,p)||!add(p,I64(a.bytes),q))return Status::overflow;
    // Live local stack is [RSP,0); incoming return address [0,8) is protected.
    // Incoming home/arguments [8,incoming_bytes) require separate ownership.
    if(p<s.rsp||q>I64(incoming_bytes)||(p<8&&q>0))return Status::outside;
    out={p,q};return Status::validated;
}
using Alias=RegisterIntegrity::Alias;
constexpr Alias alias(Range a,Range b) noexcept {
    if(a.begin>=a.end||b.begin>=b.end)return Alias::unknown;
    if(a.end<=b.begin||b.end<=a.begin)return Alias::disjoint;
    return a.begin==b.begin&&a.end==b.end?Alias::identical:Alias::partial;
}
enum class Op:unsigned {neutral,adjust_rsp,bind_rbp,forget_rbp,access,branch,jump,exit};
struct Site {Op op{};I64 delta{};Address address{};unsigned target{};bool verified{};};
template<unsigned N> struct Receipt {Range ranges[N]{};bool resolved[N]{};unsigned reachable{},exits{};};
template<unsigned N=256> constexpr Status validate(const Site* sites,unsigned n,U64 frame,U64 incoming,
    bool coverage,Receipt<N>& out) noexcept {
    static_assert(N>0);
    if(!sites||!n||n>N||frame>U64(hi)||incoming<40||incoming>U64(hi))return Status::invalid;
    if(!coverage)return Status::incomplete;
    State states[N]{};bool seen[N]{};unsigned queue[N]{};
    unsigned read=0,write=1;seen[0]=true;Receipt<N> r{};
    auto propagate=[&](unsigned j,State s) constexpr noexcept {
        if(j>=n)return Status::invalid;
        if(seen[j])return same(states[j],s)?Status::validated:Status::join_conflict;
        seen[j]=true;states[j]=s;queue[write++]=j;return Status::validated;
    };
    while(read<write){
        unsigned i=queue[read++];const auto& x=sites[i];State s=states[i];++r.reachable;
        if(!x.verified)return Status::incomplete;
        switch(x.op){
        case Op::neutral:break;
        case Op::adjust_rsp:
            if(!add(s.rsp,x.delta,s.rsp))return Status::overflow;
            if(s.rsp>0||s.rsp< -I64(frame))return Status::outside;
            break;
        case Op::bind_rbp:
            if(!add(s.rsp,x.delta,s.rbp))return Status::overflow;
            s.rbp_known=true;break;
        case Op::forget_rbp:s.rbp_known=false;s.rbp=0;break;
        case Op::access:{
            const auto v=resolve(s,x.address,incoming,r.ranges[i]);
            if(v!=Status::validated)return v;
            r.resolved[i]=true;break;}
        case Op::branch:case Op::jump:{
            const auto v=propagate(x.target,s);if(v!=Status::validated)return v;
            if(x.op==Op::jump)continue;break;}
        case Op::exit:if(s.rsp!=0)return Status::outside;++r.exits;continue;
        default:return Status::invalid;
        }
        const auto v=propagate(i+1,s);if(v!=Status::validated)return v;
    }
    if(r.reachable!=n||!r.exits)return Status::incomplete;
    out=r;return Status::validated;
}
}
