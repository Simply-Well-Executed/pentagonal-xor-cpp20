// SPDX-License-Identifier: 0BSD
#pragma once
#include "BOOLEANSTAR_CALCI_P3_EXPERIMENT.hpp"
// CALCI/P3/SYMBOLIC/1: formal Q[E,Pi], not a claim of algebraic independence
// of the actual real constants. No numerical evaluation or floating point.
namespace BOOLEANSTAR::CALCI::P3Experiment::Symbolic {
inline constexpr unsigned degree=8, side=degree+1;
struct Poly {Q c[side][side]{};bool ok{true};};
constexpr Poly bad_poly() noexcept {Poly p{};p.ok=false;return p;}
constexpr bool valid(const Poly& p) noexcept {
    if(!p.ok)return false;
    for(unsigned i=0;i<side;++i)for(unsigned j=0;j<side;++j)
        if(!CALCI::valid(p.c[i][j])||(i+j>degree&&p.c[i][j].n))return false;
    return true;
}
constexpr Poly constant(Q q) noexcept {
    if(!CALCI::valid(q))return bad_poly();
    Poly p{};p.c[0][0]=q;return p;
}
constexpr Poly monomial(Q q,unsigned i,unsigned j) noexcept {
    if(!CALCI::valid(q)||i>degree||j>degree-i)return bad_poly();
    Poly p{};p.c[i][j]=q;return p;
}
inline constexpr Poly E=monomial(one,1,0);
inline constexpr Poly Pi=monomial(one,0,1);
inline constexpr Poly unit=constant(one);
inline constexpr Poly nil=constant(zero);
constexpr bool equal(const Poly& a,const Poly& b) noexcept {
    if(!valid(a)||!valid(b))return false;
    for(unsigned i=0;i<side;++i)for(unsigned j=0;j<side;++j)
        if(!CALCI::equal(a.c[i][j],b.c[i][j]))return false;
    return true;
}
constexpr Poly plus(const Poly& a,const Poly& b) noexcept {
    if(!valid(a)||!valid(b))return bad_poly();
    Poly r{};
    for(unsigned i=0;i<side;++i)for(unsigned j=0;j<side;++j){
        r.c[i][j]=CALCI::add(a.c[i][j],b.c[i][j]);
        if(!CALCI::valid(r.c[i][j]))return bad_poly();
    }
    return r;
}
constexpr Poly minus(const Poly& a) noexcept {
    if(!valid(a))return bad_poly();
    Poly r{};
    for(unsigned i=0;i<side;++i)for(unsigned j=0;j<side;++j)
        r.c[i][j]=CALCI::neg(a.c[i][j]);
    return r;
}
constexpr Poly times(const Poly& a,const Poly& b) noexcept {
    if(!valid(a)||!valid(b))return bad_poly();
    Poly r{};
    for(unsigned i=0;i<side;++i)for(unsigned j=0;j<side;++j){
        if(!a.c[i][j].n)continue;
        for(unsigned k=0;k<side;++k)for(unsigned l=0;l<side;++l){
            if(!b.c[k][l].n)continue;
            if(i+j+k+l>degree)return bad_poly();
            auto q=CALCI::mul(a.c[i][j],b.c[k][l]);
            auto& dst=r.c[i+k][j+l];dst=CALCI::add(dst,q);
            if(!CALCI::valid(dst))return bad_poly();
        }
    }
    return r;
}
inline constexpr Poly k_e=monomial(one,2,0);
inline constexpr Poly k_pi=monomial(one,0,2);
inline constexpr Poly k_3pi=monomial({9,1,true},0,2);
inline constexpr Poly k_p=constant(p_squared);
inline constexpr Poly k_v=constant(v_squared);
inline constexpr Poly k_i=constant(circular);
struct Element {Poly a{},b{};};
constexpr bool valid(const Element& x) noexcept {return valid(x.a)&&valid(x.b);}
constexpr bool equal(const Element& a,const Element& b) noexcept {
    return equal(a.a,b.a)&&equal(a.b,b.b);
}
constexpr Element compose(const Element& x,const Element& y,const Poly& k) noexcept {
    return {plus(times(x.a,y.a),times(k,times(x.b,y.b))),
            plus(times(x.a,y.b),times(x.b,y.a))};
}
constexpr Poly norm(const Element& x,const Poly& k) noexcept {
    return plus(times(x.a,x.a),minus(times(k,times(x.b,x.b))));
}
// Formal inverse: conjugate / determinant. Keep denominator explicit.
// Real substitution is only admitted if the determinant is known nonzero.
enum class State:unsigned {invalid,hold,singular,formal_exact};
struct Inverse {Element numerator{};Poly denominator{};bool real_nonzero_certified{};};
constexpr bool certified_nonzero(const Poly& d) noexcept {
    // All nonzero coefficients same sign: E and Pi are strictly positive.
    if(!valid(d))return false;
    int sign=0;
    for(unsigned i=0;i<side;++i)for(unsigned j=0;j<side;++j){
        auto n=d.c[i][j].n;if(!n)continue;
        int s=n<0?-1:1;if(sign&&sign!=s)return false;sign=s;
    }
    return sign!=0;
}
constexpr State invert(const Element& x,const Poly& k,Inverse& out) noexcept {
    if(!valid(x)||!valid(k))return State::invalid;
    auto d=norm(x,k);if(!valid(d))return State::hold;
    if(equal(d,nil))return State::singular;
    Element conj{x.a,minus(x.b)},target{d,nil};
    auto l=compose(x,conj,k),r=compose(conj,x,k);
    if(!equal(l,target)||!equal(r,target))return State::hold;
    out={conj,d,certified_nonzero(d)};return State::formal_exact;
}
}
