// SPDX-License-Identifier: 0BSD
#pragma once
#include "BOOLEANSTAR_X64_Affine.hpp"
// Conservative interval domain over signed mathematical coordinates.
// Verified machine semantics must exclude unmodeled wrap, aliases and writes.
namespace BOOLEANSTAR::SymbolicIndex {
using Affine::I64;using Affine::U64;
struct Interval {I64 lower{},upper{};bool known{};};
constexpr bool valid(Interval x) noexcept {return x.known&&x.lower<=x.upper;}
constexpr Interval hull(Interval a,Interval b) noexcept {
    if(!valid(a)||!valid(b))return {};
    return {a.lower<b.lower?a.lower:b.lower,a.upper>b.upper?a.upper:b.upper,true};
}
constexpr bool same(Interval a,Interval b) noexcept {
    return a.known==b.known&&(!a.known||(a.lower==b.lower&&a.upper==b.upper));
}
enum class Status:unsigned {invalid,incomplete,overflow,outside,join_conflict,budget,validated};
struct Access {Affine::Base base{};I64 displacement{};unsigned scale{1};U64 bytes{};bool verified{};};
struct Footprint {I64 first{},last{};U64 bytes{};bool known{};};
constexpr bool end(Footprint f,I64& e) noexcept {
    return f.known&&f.first<=f.last&&f.bytes&&f.bytes<=U64(Affine::hi)&&Affine::add(f.last,I64(f.bytes),e);
}
constexpr Status resolve(Affine::State s,Interval index,Access a,U64 incoming,Footprint& out) noexcept {
    if(!a.verified||!valid(index))return Status::incomplete;
    if(s.rsp>0||incoming<40||incoming>U64(Affine::hi)||!a.bytes||a.bytes>U64(Affine::hi))return Status::invalid;
    if(a.base!=Affine::Base::rsp&&a.base!=Affine::Base::rbp)return Status::invalid;
    if(a.base==Affine::Base::rbp&&!s.rbp_known)return Status::incomplete;
    if(a.scale!=1&&a.scale!=2&&a.scale!=4&&a.scale!=8)return Status::invalid;
    I64 base=0,l=0,h=0,e=0;
    if(!Affine::add(a.base==Affine::Base::rsp?s.rsp:s.rbp,a.displacement,base)||
       !Affine::scale(index.lower,a.scale,l)||!Affine::scale(index.upper,a.scale,h)||
       !Affine::add(base,l,l)||!Affine::add(base,h,h)||!Affine::add(h,I64(a.bytes),e))return Status::overflow;
    // Require the entire conservative hull in one legal region.
    if(l<s.rsp||e>I64(incoming)||(l<8&&e>0))return Status::outside;
    out={l,h,a.bytes,true};return Status::validated;
}
enum class Alias:unsigned {unknown,disjoint,identical,must_overlap,may_overlap};
constexpr Alias alias(Footprint a,Footprint b) noexcept {
    I64 ae=0,be=0,amin=0,bmin=0;
    if(!end(a,ae)||!end(b,be)||!Affine::add(a.first,I64(a.bytes),amin)||
       !Affine::add(b.first,I64(b.bytes),bmin))return Alias::unknown;
    if(ae<=b.first||be<=a.first)return Alias::disjoint;
    if(a.first==a.last&&b.first==b.last&&a.first==b.first&&a.bytes==b.bytes)return Alias::identical;
    if(a.last<bmin&&b.last<amin)return Alias::must_overlap;
    return Alias::may_overlap;
}
enum class Op:unsigned {neutral,set_index,forget_index,add_index,adjust_rsp,bind_rbp,forget_rbp,access,branch,jump,exit};
struct Site {Op op{};unsigned reg{},target{};I64 delta{};Interval value{};Access access{};bool verified{};};
struct State {Affine::State base{};Interval index[16]{};};
template<unsigned N> struct Receipt {Footprint accesses[N]{};unsigned reachable{},exits{},passes{};};
template<unsigned N=128,unsigned PassLimit=128>
constexpr Status validate(const Site* sites,unsigned n,U64 frame,U64 incoming,bool coverage,Receipt<N>& out) noexcept {
    static_assert(N>0&&PassLimit>0);
    if(!sites||!n||n>N||frame>U64(Affine::hi)||incoming<40||incoming>U64(Affine::hi))return Status::invalid;
    if(!coverage)return Status::incomplete;
    State states[N]{};bool seen[N]{};seen[0]=true;Receipt<N> r{};
    for(unsigned pass=0;pass<PassLimit;++pass){
        bool changed=false;
        auto propagate=[&](unsigned j,const State& s) constexpr noexcept {
            if(j>=n)return Status::invalid;
            if(!seen[j]){seen[j]=true;states[j]=s;changed=true;return Status::validated;}
            if(!Affine::same(states[j].base,s.base))return Status::join_conflict;
            for(unsigned k=0;k<16;++k){
                auto v=hull(states[j].index[k],s.index[k]);
                if(!same(v,states[j].index[k])){states[j].index[k]=v;changed=true;}
            }
            return Status::validated;
        };
        r={};r.passes=pass+1;
        for(unsigned i=0;i<n;++i){
            if(!seen[i])continue;
            ++r.reachable;State s=states[i];const auto& x=sites[i];
            if(!x.verified)return Status::incomplete;
            if(x.reg>=16)return Status::invalid;
            auto& v=s.index[x.reg];
            switch(x.op){
            case Op::neutral:break;
            case Op::set_index:if(!valid(x.value))return Status::invalid;v=x.value;break;
            case Op::forget_index:v={};break;
            case Op::add_index:
                if(valid(v)&&(!Affine::add(v.lower,x.delta,v.lower)||!Affine::add(v.upper,x.delta,v.upper)))return Status::overflow;
                break;
            case Op::adjust_rsp:
                if(!Affine::add(s.base.rsp,x.delta,s.base.rsp))return Status::overflow;
                if(s.base.rsp>0||s.base.rsp< -I64(frame))return Status::outside;break;
            case Op::bind_rbp:
                if(!Affine::add(s.base.rsp,x.delta,s.base.rbp))return Status::overflow;
                s.base.rbp_known=true;break;
            case Op::forget_rbp:s.base.rbp_known=false;s.base.rbp=0;break;
            case Op::access:{
                auto q=resolve(s.base,v,x.access,incoming,r.accesses[i]);if(q!=Status::validated)return q;break;}
            case Op::branch:case Op::jump:{
                auto q=propagate(x.target,s);if(q!=Status::validated)return q;if(x.op==Op::jump)continue;break;}
            case Op::exit:if(s.base.rsp!=0)return Status::outside;++r.exits;continue;
            default:return Status::invalid;
            }
            auto q=propagate(i+1,s);if(q!=Status::validated)return q;
        }
        if(!changed){if(r.reachable!=n||!r.exits)return Status::incomplete;out=r;return Status::validated;}
    }
    return Status::budget;
}
}
