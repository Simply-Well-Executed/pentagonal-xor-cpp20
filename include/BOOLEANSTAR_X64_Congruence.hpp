// SPDX-License-Identifier: 0BSD
#pragma once
#include "BOOLEANSTAR_X64_SymbolicIndex.hpp"
// A bounded arithmetic progression is an exact set in this domain, but
// may overapproximate actual reachable values after a control-flow join.
namespace BOOLEANSTAR::Congruence {
using Affine::I64;using Affine::U64;
using SymbolicIndex::Status;using SymbolicIndex::Alias;
struct Progression {I64 first{},last{};U64 stride{};bool known{};};
// Unsigned subtraction gives exact nonnegative distance across signed zero.
constexpr U64 distance(I64 a,I64 b) noexcept {return U64(b)-U64(a);}
constexpr U64 gcd(U64 a,U64 b) noexcept {while(b){U64 r=a%b;a=b;b=r;}return a;}
constexpr bool valid(Progression p) noexcept {
    return p.known&&p.first<=p.last&&(p.first==p.last?p.stride==0:
        p.stride!=0&&distance(p.first,p.last)%p.stride==0);
}
constexpr Progression join(Progression a,Progression b) noexcept {
    if(!valid(a)||!valid(b))return {};
    const I64 l=a.first<b.first?a.first:b.first,h=a.last>b.last?a.last:b.last;
    const U64 d=a.first<b.first?distance(a.first,b.first):distance(b.first,a.first);
    return {l,h,gcd(gcd(a.stride,b.stride),d),true};
}
constexpr Status translate(Progression p,I64 delta,Progression& out) noexcept {
    if(!valid(p))return Status::incomplete;
    if(!Affine::add(p.first,delta,p.first)||!Affine::add(p.last,delta,p.last))return Status::overflow;
    out=p;return Status::validated;
}
struct Footprint {Progression starts{};U64 bytes{};};
constexpr Status resolve(Affine::State s,Progression p,SymbolicIndex::Access a,U64 incoming,Footprint& out) noexcept {
    if(!valid(p))return Status::incomplete;
    SymbolicIndex::Footprint f{};
    const auto v=SymbolicIndex::resolve(s,{p.first,p.last,true},a,incoming,f);
    if(v!=Status::validated)return v;
    if(p.stride>~U64(0)/a.scale)return Status::overflow;
    out={{f.first,f.last,p.stride*a.scale,true},f.bytes};return Status::validated;
}
constexpr bool extent(Footprint f,I64& end) noexcept {
    return valid(f.starts)&&f.bytes&&f.bytes<=U64(Affine::hi)&&
        Affine::add(f.starts.last,I64(f.bytes),end);
}
// Check whether a progression contains any start in a closed query interval.
// No signed subtraction or multiplication overflow.
constexpr bool contains(Progression p,I64 l,I64 h) noexcept {
    if(!valid(p)||l>h||h<p.first||l>p.last)return false;
    if(l<p.first)l=p.first;if(h>p.last)h=p.last;
    if(!p.stride)return true;
    const U64 rem=distance(p.first,l)%p.stride;
    return !rem||p.stride-rem<=distance(l,h);
}
constexpr I64 subtract_saturating(I64 x,U64 n) noexcept {
    if(n>distance(Affine::lo,x))return Affine::lo;
    // n <= HI for admitted access widths.
    return x-I64(n);
}
// Sound modular exclusion for difference b-a. Overlap requires difference
// in [-(b.bytes-1), a.bytes-1]. A residue witness is necessary, not sufficient.
constexpr bool residue_possible(Footprint a,Footprint b) noexcept {
    const U64 g=gcd(a.starts.stride,b.starts.stride);
    if(!g)return true;
    const bool positive=b.starts.first>=a.starts.first;
    const U64 d=positive?distance(a.starts.first,b.starts.first):distance(b.starts.first,a.starts.first);
    U64 r=d%g;if(!positive&&r)r=g-r;
    return r<=a.bytes-1||(r&&g-r<=b.bytes-1);
}
// Exact finite search when the smaller progression has <= Budget starts.
// Budget exhaustion preserves MAY_OVERLAP; never guesses disjointness.
template<unsigned Budget=4096> constexpr Alias alias(Footprint a,Footprint b) noexcept {
    I64 ae=0,be=0;
    if(!extent(a,ae)||!extent(b,be))return Alias::unknown;
    const auto coarse=SymbolicIndex::alias({a.starts.first,a.starts.last,a.bytes,true},
        {b.starts.first,b.starts.last,b.bytes,true});
    if(coarse!=Alias::may_overlap)return coarse;
    if(!residue_possible(a,b))return Alias::disjoint;
    U64 ac=a.starts.stride?distance(a.starts.first,a.starts.last)/a.starts.stride:0;
    U64 bc=b.starts.stride?distance(b.starts.first,b.starts.last)/b.starts.stride:0;
    if(bc<ac){auto t=a;a=b;b=t;ac=bc;}
    if(ac>=Budget)return Alias::may_overlap;
    I64 x=a.starts.first;
    for(U64 i=0;i<=ac;++i){
        I64 endx=0;if(!Affine::add(x,I64(a.bytes)-1,endx))return Alias::unknown;
        if(contains(b.starts,subtract_saturating(x,b.bytes-1),endx))return Alias::may_overlap;
        if(i==ac)break;
        // Large unsigned stride is supported without signed conversion.
        if(a.starts.stride<=U64(Affine::hi)){
            if(!Affine::add(x,I64(a.starts.stride),x))return Alias::unknown;
        }else{
            // Such a progression has at most two starts.
            if(ac!=1)return Alias::unknown;x=a.starts.last;
        }
    }
    return Alias::disjoint;
}
}
