// SPDX-License-Identifier: 0BSD
#pragma once
#include "HEMI.hpp"
namespace qaeaser {
// Affine signed permutation on Z/32Z, plus matching Boolean axis routing.
// XX and XY are mathematical labels only. Inactive axes remain unchanged.
struct fold {
    unsigned dimension;
    unsigned source[5];
    bool negative[5];
    unsigned offset[5];
};
struct state { hemi::phase phase; unsigned bits; };
constexpr fold identity(unsigned d) {
    return {d,{0,1,2,3,4},{false,false,false,false,false},{0,0,0,0,0}};
}
constexpr bool valid(const fold& f) {
    if(f.dimension<1 || f.dimension>5) return false;
    unsigned seen=0;
    for(unsigned i=0;i<5;++i) {
        const unsigned j=f.source[i];
        if(j>=5 || f.offset[i]>=32) return false;
        if(i<f.dimension ? j>=f.dimension :
            (j!=i || f.negative[i] || f.offset[i]!=0)) return false;
        if(seen&(1u<<j)) return false;
        seen|=1u<<j;
    }
    return true;
}
constexpr unsigned signed_phase(unsigned n,bool neg) {
    return neg ? (32u-n)%32u : n;
}
constexpr bool XX(unsigned d,unsigned axis,fold& out) {
    if(d<1 || d>5 || axis>=d) return false;
    auto f=identity(d); f.negative[axis]=true; out=f; return true;
}
constexpr bool XY(unsigned d,unsigned a,unsigned b,fold& out) {
    if(d<2 || d>5 || a>=d || b>=d || a==b) return false;
    auto f=identity(d); f.source[a]=b; f.source[b]=a; out=f; return true;
}
// Compose second(first(input)), with validation before publishing.
constexpr bool compose(const fold& first,const fold& second,fold& out) {
    if(!valid(first)||!valid(second)||first.dimension!=second.dimension) return false;
    auto f=identity(first.dimension);
    for(unsigned i=0;i<f.dimension;++i) {
        const unsigned j=second.source[i];
        f.source[i]=first.source[j];
        f.negative[i]=first.negative[j]!=second.negative[i];
        f.offset[i]=(signed_phase(first.offset[j],second.negative[i])+second.offset[i])%32;
    }
    out=f; return true;
}
constexpr bool inverse(const fold& f,fold& out) {
    if(!valid(f)) return false;
    auto r=identity(f.dimension);
    for(unsigned i=0;i<f.dimension;++i) {
        const unsigned j=f.source[i];
        r.source[j]=i; r.negative[j]=f.negative[i];
        r.offset[j]=signed_phase(f.offset[i],!f.negative[i]);
    }
    out=r; return true;
}
constexpr bool apply(const fold& f,const state& input,state& out) {
    if(!valid(f)||input.bits>=(1u<<f.dimension)) return false;
    for(unsigned i=0;i<5;++i) if(input.phase.numerator[i]>=32) return false;
    state r=input; r.bits=0;
    for(unsigned i=0;i<f.dimension;++i) {
        const unsigned j=f.source[i];
        r.phase.numerator[i]=(signed_phase(input.phase.numerator[j],f.negative[i])+f.offset[i])%32;
        const unsigned bit=((input.bits>>j)&1u)^unsigned(f.negative[i]);
        r.bits|=bit<<i;
    }
    out=r; return true;
}
// Compile a route once; apply directly to any admitted state thereafter.
constexpr bool QUANTUM_QAEASER(unsigned d,const fold* route,unsigned count,fold& out) {
    if(d<1 || d>5 || (!route && count)) return false;
    auto result=identity(d);
    for(unsigned i=0;i<count;++i)
        if(!compose(result,route[i],result)) return false;
    out=result; return true;
}
}
