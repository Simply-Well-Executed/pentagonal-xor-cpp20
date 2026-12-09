// SPDX-License-Identifier: 0BSD
#pragma once
#include "BOOLEANSTAR_X64_Congruence.hpp"
// Generalized CRT for finite progressions; bounded difference-class solver.
// Never enumerates address starts. Wide byte intervals may exceed class budget.
namespace BOOLEANSTAR::Diophantine {
using Congruence::U64;using Congruence::I64;using Congruence::Progression;
using Congruence::Footprint;using Congruence::Alias;
enum class Answer:unsigned {no,yes,unknown};
constexpr U64 addmod(U64 a,U64 b,U64 m) noexcept {
    return a>=m-b?a-(m-b):a+b;
}
constexpr U64 submod(U64 a,U64 b,U64 m) noexcept {
    return a>=b?a-b:m-(b-a);
}
constexpr U64 mulmod(U64 a,U64 b,U64 m) noexcept {
    if(m==1)return 0;
    a%=m;U64 r=0;
    while(b){if(b&1)r=addmod(r,a,m);b>>=1;if(b)a=addmod(a,a,m);}
    return r;
}
constexpr U64 inverse(U64 a,U64 m) noexcept {
    // Caller guarantees coprime a,m and m>1. Coefficients kept modulo m.
    U64 r=m,s=a%m,t=0,u=1;
    while(s){const U64 q=r/s,v=r%s,w=submod(t,mulmod(q,u,m),m);
        r=s;s=v;t=u;u=w;}
    return t;
}
constexpr U64 residue(I64 x,U64 m) noexcept {
    if(x>=0)return U64(x)%m;
    const U64 r=(U64(0)-U64(x))%m;return r?m-r:0;
}
// Does x occur in both finite sets? Solve x=a+s*k and x=b+t*j.
// No LCM construction, so even unrepresentable LCM is harmless.
constexpr Answer intersect(Progression a,Progression b) noexcept {
    if(!Congruence::valid(a)||!Congruence::valid(b))return Answer::unknown;
    const I64 l=a.first>b.first?a.first:b.first,h=a.last<b.last?a.last:b.last;
    if(l>h)return Answer::no;
    if(!a.stride)return Congruence::contains(b,a.first,a.first)?Answer::yes:Answer::no;
    if(!b.stride)return Congruence::contains(a,b.first,b.first)?Answer::yes:Answer::no;
    const U64 s=a.stride,t=b.stride,g=Congruence::gcd(s,t);
    const U64 d=submod(residue(b.first,t),residue(a.first,t),t);
    if(d%g)return Answer::no;
    const U64 m=t/g;
    const U64 k=m==1?0:mulmod(d/g,inverse(s/g,m),m);
    const U64 dl=Congruence::distance(a.first,l),dh=Congruence::distance(a.first,h);
    const U64 low=dl/s+(dl%s!=0),high=dh/s;
    if(low>high)return Answer::no;
    const U64 rem=low%m;
    const U64 step=submod(k,rem,m);
    return step<=high-low?Answer::yes:Answer::no;
}
// Test b-a=d by intersecting A with B-d. Translation overflow is HOLD.
constexpr Answer difference(Progression a,Progression b,I64 d) noexcept {
    if(!Congruence::valid(a)||!Congruence::valid(b)||d==Affine::lo)return Answer::unknown;
    Progression shifted{};
    if(Congruence::translate(b,-d,shifted)!=Congruence::Status::validated)return Answer::unknown;
    return intersect(a,shifted);
}
struct Result {Alias classification{Alias::unknown};bool exact{};U64 classes{};};
// Enumerate only feasible difference RESIDUES, never addresses.
// For huge access widths the class budget may be exhausted: HOLD.
template<unsigned Budget=4096> constexpr Result overlap(Footprint a,Footprint b) noexcept {
    I64 ae=0,be=0;
    if(!Congruence::extent(a,ae)||!Congruence::extent(b,be))return {};
    const auto coarse=SymbolicIndex::alias({a.starts.first,a.starts.last,a.bytes,true},
        {b.starts.first,b.starts.last,b.bytes,true});
    if(coarse!=Alias::may_overlap)return {coarse,true,0};
    const U64 g=Congruence::gcd(a.starts.stride,b.starts.stride);
    if(!g)return {Alias::may_overlap,false,0};
    const I64 l=-I64(b.bytes-1),h=I64(a.bytes-1);
    const U64 r=submod(residue(b.starts.first,g),residue(a.starts.first,g),g);
    const U64 step=submod(r,residue(l,g),g);
    const U64 span=Congruence::distance(l,h);
    if(step>span)return {Alias::disjoint,true,0};
    // Convert via signed-safe two-stage addition.
    I64 d=l;
    if(step>U64(Affine::hi)){
        if(!Affine::add(d,Affine::hi,d)||!Affine::add(d,I64(step-U64(Affine::hi)-1),d)||!Affine::add(d,1,d))return {};
    }else if(!Affine::add(d,I64(step),d))return {};
    U64 count=0;bool unknown=false;
    for(;;){
        if(count>=Budget)return {Alias::may_overlap,false,count};
        ++count;
        const auto v=difference(a.starts,b.starts,d);
        if(v==Answer::yes)return {Alias::may_overlap,true,count};
        if(v==Answer::unknown)unknown=true;
        if(g>Congruence::distance(d,h))break;
        if(g>U64(Affine::hi)){
            if(!Affine::add(d,Affine::hi,d)||!Affine::add(d,I64(g-U64(Affine::hi)-1),d)||!Affine::add(d,1,d))return {};
        }else if(!Affine::add(d,I64(g),d))return {};
    }
    return {unknown?Alias::may_overlap:Alias::disjoint,!unknown,count};
}
}
