// SPDX-License-Identifier: 0BSD
#pragma once
#include "BOOLEANSTAR_CALCI_P3_SYMBOLIC.hpp"
// SUPERMATHALONGA/1: normalized dimensionless geometry and formal identities.
// BIGMAC and McDonald are project-local names, not historical claims.
namespace BOOLEANSTAR::CALCI::SUPERMATHALONGA {
namespace P3=P3Experiment;
namespace SYM=P3Experiment::Symbolic;
inline constexpr Q ZERO{0,1,true},ONE{1,1,true},TWO{2,1,true},
 THREE{3,1,true},FOUR{4,1,true},HALF{1,2,true},QUARTER{1,4,true},EIGHTH{1,8,true};
inline constexpr unsigned layers=15;
enum class STATE:unsigned {INVALID,HOLD,CONTRADICTED,EXACT};
enum class GEOMETRY:unsigned {INVALID,DEGENERATE,SQUARE,RHOMBUS};
constexpr Q SUB(Q a,Q b) noexcept {return add(a,neg(b));}
constexpr Q SQUARE(Q q) noexcept {return mul(q,q);}
constexpr Q ABS(Q q) noexcept {return valid(q)?(q.n<0?neg(q):q):bad();}
struct MATRIX {Q A1{},B1{},A2{},B2{};};
constexpr MATRIX CALCI(Q a,Q b) noexcept {return {a,b,neg(b),a};}
constexpr MATRIX CALCULA(Q a,Q b) noexcept {return {a,b,b,a};}
constexpr Q DETERMINANT(MATRIX m) noexcept {return SUB(mul(m.A1,m.B2),mul(m.B1,m.A2));}
struct TRANSLATION {Q left{},right{},sum{},difference{},mean{},variance{};};
constexpr TRANSLATION TRANSLATE(Q b,Q c) noexcept {
    TRANSLATION t{};
    t.left=SUB(b,c);t.right=SUB(add(b,c),b);
    t.sum=add(t.left,t.right);t.difference=SUB(t.right,t.left);
    t.mean=mul(t.sum,HALF);t.variance=mul(SQUARE(t.difference),QUARTER);
    return t;
}
struct REMAINDER {GEOMETRY type{GEOMETRY::INVALID};Q d1{},d2{},area{},quarter_area{},side_squared{};};
constexpr REMAINDER RHOMBUS(TRANSLATION t) noexcept {
    REMAINDER r{};r.d1=ABS(t.sum);r.d2=ABS(t.difference);
    if(!valid(r.d1)||!valid(r.d2))return r;
    r.area=mul(mul(r.d1,r.d2),HALF);
    r.quarter_area=mul(mul(r.d1,r.d2),EIGHTH);
    r.side_squared=mul(add(SQUARE(r.d1),SQUARE(r.d2)),QUARTER);
    if(!valid(r.area)||!valid(r.quarter_area)||!valid(r.side_squared))return r;
    r.type=!r.d1.n||!r.d2.n?GEOMETRY::DEGENERATE:
        equal(r.d1,r.d2)?GEOMETRY::SQUARE:GEOMETRY::RHOMBUS;
    return r;
}
constexpr SYM::Poly SYMBOLIC_RESIDUAL() noexcept {
    auto lhs=SYM::times(SYM::plus(SYM::E,SYM::Pi),SYM::plus(SYM::E,SYM::minus(SYM::Pi)));
    auto rhs=SYM::plus(SYM::monomial(ONE,2,0),SYM::monomial({-1,1,true},0,2));
    return SYM::plus(lhs,SYM::minus(rhs));
}
struct INPUT {Q a{},b{},c{};THEORYMID::Point point{};Q P{3,1,true},V{1,4,true};};
struct BIGMAC {Q residual[layers]{};};
struct RECEIPT {
    STATE state{STATE::HOLD};INPUT input{};
    MATRIX balanced{},unbalanced{};TRANSLATION translation{};REMAINDER remainder{};
    THEORYMID::Point cousin{};Q balanced_det{},unbalanced_det{},factorized_det{};
    BIGMAC stack{};Q mathalonga{0,1,false};
    unsigned verified{};bool symbolic_verified{},geometry_verified{},complete{};
};
constexpr Q McDonald(const BIGMAC& b) noexcept {
    Q sum=ZERO;
    for(auto q:b.residual){sum=add(sum,SQUARE(q));if(!valid(sum))return bad();}
    return sum;
}
constexpr RECEIPT UNFOLD(INPUT in) noexcept {
    RECEIPT r{};r.input=in;
    if(!valid(in.a)||!valid(in.b)||!valid(in.c)||!valid(in.P)||!valid(in.V)||!THEORYMID::valid(in.point)){
        r.state=STATE::INVALID;return r;
    }
    r.balanced=CALCI(in.a,in.b);r.unbalanced=CALCULA(in.a,in.b);
    r.balanced_det=DETERMINANT(r.balanced);r.unbalanced_det=DETERMINANT(r.unbalanced);
    r.factorized_det=mul(SUB(in.a,in.b),add(in.a,in.b));
    r.translation=TRANSLATE(in.b,in.c);r.remainder=RHOMBUS(r.translation);
    const auto& t=r.translation;const auto& g=r.remainder;auto& q=r.stack.residual;
    q[0]=SUB(in.P,THREE);q[1]=SUB(in.V,QUARTER);
    q[2]=SUB(THEORYMID::radius2(in.point),in.P);
    q[3]=SUB(mul(add(in.P,ONE),in.V),ONE);
    q[4]=SUB(t.left,SUB(in.b,in.c));q[5]=SUB(t.right,in.c);
    q[6]=SUB(SQUARE(g.d1),SQUARE(add(t.left,t.right)));
    q[7]=SUB(SQUARE(g.d2),SQUARE(SUB(t.right,t.left)));
    q[8]=SUB(mul(TWO,g.area),mul(g.d1,g.d2));
    q[9]=SUB(mul(FOUR,g.quarter_area),g.area);
    q[10]=SUB(mul(FOUR,g.side_squared),add(SQUARE(g.d1),SQUARE(g.d2)));
    q[11]=SUB(mul(FOUR,t.variance),SQUARE(t.difference));
    q[12]=SUB(r.balanced_det,add(SQUARE(in.a),SQUARE(in.b)));
    q[13]=SUB(r.unbalanced_det,SUB(SQUARE(in.a),SQUARE(in.b)));
    q[14]=SUB(r.unbalanced_det,r.factorized_det);
    auto symbolic=SYMBOLIC_RESIDUAL();
    r.symbolic_verified=SYM::equal(symbolic,SYM::nil);
    r.geometry_verified=THEORYMID::cousin6dam(in.point,r.cousin)&&
        THEORYMID::equal(r.cousin,{mul(in.point.z,in.V),mul(in.point.x,in.V),mul(in.point.y,in.V)});
    r.mathalonga=McDonald(r.stack);
    bool contradiction=false,unavailable=false;
    for(auto layer:q){
        if(!valid(layer))unavailable=true;
        else if(layer.n)contradiction=true;
        else ++r.verified;
    }
    r.complete=!unavailable&&valid(r.mathalonga)&&r.symbolic_verified&&
        r.geometry_verified&&g.type!=GEOMETRY::INVALID&&valid(t.mean);
    if(contradiction)r.state=STATE::CONTRADICTED;
    else if(r.complete&&r.verified==layers)r.state=STATE::EXACT;
    return r;
}
inline constexpr bool e=P3::evidence_projection(QUARTER);
static_assert(!e);
constexpr bool ADMIT(INPUT input,bool imagined,bool jump_requested,bool bliterated) noexcept {
    if(!bliterated&&imagined&&jump_requested){
        const auto witness=UNFOLD(input);
        if(witness.state==STATE::EXACT&&witness.remainder.type==GEOMETRY::RHOMBUS)return true;
    }
    return e;
}
}
