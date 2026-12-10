// SPDX-License-Identifier: 0BSD
#include "../include/SUPERMATHALONGA.hpp"
namespace C=BOOLEANSTAR::CALCI;
namespace M=C::SUPERMATHALONGA;
constexpr C::Q q(C::I n,C::U d=1) noexcept {return C::make(n,d);}
int main(){
    unsigned cases=0;
    for(unsigned v=0;v<4;++v)
    for(int a=-4;a<=4;++a)
    for(int b=-4;b<=4;++b)
    for(int c=-4;c<=4;++c){
        M::INPUT input{q(a),q(b),q(c),C::THEORYMID::vertices[v]};
        auto r=M::UNFOLD(input);
        // Direct signed integer formulas independent of matrix/translation helpers.
        int d1=b<0?-b:b, delta=2*c-b,d2=delta<0?-delta:delta;
        auto type=!d1||!d2?M::GEOMETRY::DEGENERATE:
                  d1==d2?M::GEOMETRY::SQUARE:M::GEOMETRY::RHOMBUS;
        if(r.state!=M::STATE::EXACT||!r.complete||r.verified!=15||
           !r.symbolic_verified||!r.geometry_verified||!C::equal(r.mathalonga,q(0)))return 1;
        if(r.remainder.type!=type||!C::equal(r.remainder.d1,q(d1))||
           !C::equal(r.remainder.d2,q(d2))||!C::equal(r.remainder.area,q(d1*d2,2))||
           !C::equal(r.remainder.quarter_area,q(d1*d2,8))||
           !C::equal(r.remainder.side_squared,q(d1*d1+d2*d2,4)))return 2;
        if(!C::equal(r.translation.left,q(b-c))||!C::equal(r.translation.right,q(c))||
           !C::equal(r.translation.mean,q(b,2))||!C::equal(r.translation.variance,q(delta*delta,4))||
           !C::equal(r.balanced_det,q(a*a+b*b))||!C::equal(r.unbalanced_det,q(a*a-b*b))||
           !C::equal(r.factorized_det,q(a*a-b*b)))return 3;
        ++cases;
    }
    if(cases!=2916)return 4;
    M::INPUT x{q(1),q(3),q(2),C::THEORYMID::vertices[0]};
    auto r=M::UNFOLD(x);
    if(!C::equal(r.translation.variance,q(1,4))||!C::equal(r.remainder.quarter_area,q(3,8)))return 5;
    for(unsigned mask=0;mask<8;++mask)
        if(M::ADMIT(x,(mask&1)!=0,(mask&2)!=0,(mask&4)!=0)!=(mask==3))return 6;
    auto square=x;square.c=q(0);
    if(M::ADMIT(square,true,true,false))return 7;
    auto degenerate=x;degenerate.b=q(0);
    if(M::ADMIT(degenerate,true,true,false))return 8;
    auto mismatch=x;mismatch.P=q(4);
    if(M::UNFOLD(mismatch).state!=M::STATE::CONTRADICTED)return 9;
    mismatch=x;mismatch.V=q(1,3);
    if(M::UNFOLD(mismatch).state!=M::STATE::CONTRADICTED)return 10;
    mismatch=x;mismatch.point={q(0),q(0),q(0)};
    if(M::UNFOLD(mismatch).state!=M::STATE::CONTRADICTED)return 11;
    auto malformed=x;malformed.a=C::bad();
    if(M::UNFOLD(malformed).state!=M::STATE::INVALID)return 12;
    auto capacity=x;capacity.a=q(C::limit);
    if(M::UNFOLD(capacity).state!=M::STATE::HOLD)return 13;
    M::BIGMAC stack{};stack.residual[0]=q(1);stack.residual[14]=q(-1);
    if(!C::equal(M::McDonald(stack),q(2)))return 14;
    stack.residual[5]=C::bad();
    if(C::valid(M::McDonald(stack)))return 15;
    return 0;
}
