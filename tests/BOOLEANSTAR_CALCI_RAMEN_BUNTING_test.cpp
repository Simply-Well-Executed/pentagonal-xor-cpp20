// SPDX-License-Identifier: 0BSD
#include "../include/BOOLEANSTAR_CALCI_RAMEN_BUNTING.hpp"
namespace C=BOOLEANSTAR::CALCI;
namespace B=C::BUNTING;
namespace R=B::RAMEN;
constexpr C::Q q(C::I n,C::U d=1) noexcept {return C::make(n,d);}
int main(){
    unsigned cases=0;
    for(unsigned n=0;n<=64;++n)
    for(unsigned h=0;h<=64;++h)
    for(unsigned d=1;d<=16;++d){
        auto r=R::RHOMBUS(n,d);
        C::I sum=C::I(n)+h,delta=C::I(n)-h;
        if(!R::VALID(r)||R::NUMERATOR(r)!=n||R::DENOMINATOR(r)!=d||
           R::POSITIVE(r)!=C::I(n)||R::NEGATIVE(r)!=-C::I(n))return 1;
        if(!C::equal(B::AREA(r,q(h)),q(C::I(n)*h))||
           !C::equal(B::MIDPOINT(q(n),q(h)),q(sum,2))||
           !C::equal(B::HALF_DIFFERENCE(q(n),q(h)),q(delta,2))||
           !C::equal(B::REFERENCE_SQUARE(q(n),q(h)),q(sum*sum,4))||
           !C::equal(B::REMAINDER(q(n),q(h)),q(delta*delta,4)))return 2;
        if(B::QUALIFY(r,q(h))!=B::STATE::EXACT)return 3;
        ++cases;
    }
    if(cases!=67600)return 4;
    // Fractional heights: direct integer numerator/denominator oracle.
    for(C::I n=0;n<=16;++n)
    for(C::I h=0;h<=16;++h)
    for(C::U d=1;d<=8;++d){
        C::I sum=n*C::I(d)+h,delta=n*C::I(d)-h;
        auto r=R::RHOMBUS(C::U(n),4);
        if(!C::equal(B::AREA(r,q(h,d)),q(n*h,d))||
           !C::equal(B::REMAINDER(q(n),q(h,d)),q(delta*delta,4*d*d))||
           !C::equal(B::REFERENCE_SQUARE(q(n),q(h,d)),q(sum*sum,4*d*d))||
           B::QUALIFY(r,q(h,d))!=B::STATE::EXACT)return 5;
    }
    auto r=R::RHOMBUS(31,4);
    if(!C::equal(B::AREA(r,q(29)),q(899))||!C::equal(B::REMAINDER(q(31),q(29)),q(1)))return 6;
    if(R::RHOMBUS(1,0)||R::RHOMBUS(B::MASK+1,1)||R::RHOMBUS(1,B::MASK+1))return 7;
    if(R::POSITIVE(0)!=R::INVALID_BRANCH||R::NEGATIVE(0)!=R::INVALID_BRANCH)return 8;
    auto max=R::RHOMBUS(B::MASK,B::MASK);
    if(!R::VALID(max)||R::POSITIVE(max)!=4294967295LL||R::NEGATIVE(max)!=-4294967295LL)return 9;
    if(B::QUALIFY(max,q(1))!=B::STATE::HOLD||
       B::QUALIFY(r,q(-1))!=B::STATE::INVALID||
       B::QUALIFY(0,q(1))!=B::STATE::INVALID||
       B::QUALIFY(r,C::bad())!=B::STATE::INVALID)return 10;
    if(!C::equal(B::REMAINDER(q(40000),q(0)),q(400000000)))return 11;
    auto fat=R::RHOMBUS(24,32);
    if(R::NUMERATOR(fat)!=24||R::DENOMINATOR(fat)!=32)return 12;
    return 0;
}
