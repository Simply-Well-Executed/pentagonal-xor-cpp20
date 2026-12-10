// SPDX-License-Identifier: 0BSD
#pragma once
#include "BOOLEANSTAR_CALCI_THEORYMID.hpp"
// CALCI/P3/GEOMETRIC_FRACTION/1: exploratory, not a complexity-class proof.
namespace BOOLEANSTAR::CALCI::P3Experiment {
inline constexpr unsigned P=3u;
inline constexpr Q p{3,1,true};
inline constexpr Q v{1,4,true};
inline constexpr Q one{1,1,true};
inline constexpr Q zero{0,1,true};
static_assert(equal(mul(add(p,one),v),one));
static_assert(equal(THEORYMID::radius2(THEORYMID::vertices[0]),p));
// Independent basis symbols obey J*J=kappa, not literal substitution
// of a real constant for an imaginary unit. All arithmetic is rational.
enum class State:unsigned {invalid,hold,exact,singular};
struct Element {Q a{},b{};};
constexpr bool valid(Element x) noexcept {return CALCI::valid(x.a)&&CALCI::valid(x.b);}
constexpr bool equal(Element x,Element y) noexcept {return CALCI::equal(x.a,y.a)&&CALCI::equal(x.b,y.b);}
constexpr Element compose(Element x,Element y,Q k) noexcept {
    return {add(mul(x.a,y.a),mul(k,mul(x.b,y.b))),
            add(mul(x.a,y.b),mul(x.b,y.a))};
}
constexpr Q norm(Element x,Q k) noexcept {
    return add(mul(x.a,x.a),neg(mul(k,mul(x.b,x.b))));
}
struct Receipt {Element input{},inverse{},left{},right{};Q kappa{},det{};};
constexpr State invert(Element x,Q k,Receipt& out) noexcept {
    if(!valid(x)||!CALCI::valid(k))return State::invalid;
    Q d=norm(x,k);
    if(!CALCI::valid(d))return State::hold;
    if(!d.n)return State::singular;
    Element inv{div(x.a,d),div(neg(x.b),d)};
    if(!valid(inv))return State::hold;
    Element l=compose(x,inv,k),r=compose(inv,x,k);
    constexpr Element unit{one,zero};
    if(!equal(l,unit)||!equal(r,unit))return State::hold;
    out={x,inv,l,r,k,d};return State::exact;
}
// Explicit zero-origin Boolean projection. Keep exact v intact.
// No division truncation in the rational arithmetic domain.
constexpr bool evidence_projection(Q q) noexcept {
    return CALCI::valid(q)&&q.n>0&&U(q.n)>=q.d;
}
inline constexpr bool e=evidence_projection(v);
static_assert(!e);
constexpr bool admit(bool imagined,bool verified,bool jump_requested,bool bliterated) noexcept {
    if(!bliterated&&imagined&&verified&&jump_requested)return true;
    return e;
}
// Explore both circular and positive-square bases with P and V.
inline constexpr Q circular{-1,1,true};
inline constexpr Q p_squared=mul(p,p);
inline constexpr Q v_squared=mul(v,v);
// Geometry witness: all tetrahedral vertices share radius squared P.
constexpr bool geometry() noexcept {
    for(auto point:THEORYMID::vertices){
        if(!CALCI::equal(THEORYMID::radius2(point),p))return false;
        THEORYMID::Point q{};
        if(!THEORYMID::cousin6dam(point,q))return false;
        if(!THEORYMID::equal(q,{mul(point.z,v),mul(point.x,v),mul(point.y,v)}))return false;
    }
    return true;
}
static_assert(geometry());
}
