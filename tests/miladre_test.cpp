// SPDX-License-Identifier: 0BSD
#include "../shared/FINAL_FORMALIZATION_OF_QUADRATIC_EQUATION.hpp"
namespace M=MILADRE;
namespace F=FINAL_FORMALIZATION_OF_QUADRATIC_EQUATION;
static_assert(M::GCD(48,18)==6 && M::LCM(4,6).VALUE==12);
static_assert(!M::PRODUCT(M::MAXIMUM,2).VALID);
static_assert(!M::LCM(M::MAXIMUM,2).VALID);
static_assert(!M::LOWEST_COMMON_DENOMINATOR(0,2).VALID);
constexpr M::VECTOR<2> reduced{{{false,2,4},{true,3,9}}};
constexpr auto r=M::INCORPORATE(reduced);
static_assert(r.VALID && r.DENOMINATOR==6 && r.NUMERATOR[0]==3 && r.NUMERATOR[1]==2 && r.NEGATIVE[1]);
constexpr M::VECTOR<1> invalid{{{false,1,0}}};
static_assert(!M::INCORPORATE(invalid).VALID);
constexpr M::VECTOR<1> zero{{{false,0,123}}};
static_assert(M::INCORPORATE(zero).DENOMINATOR==1);
constexpr M::VECTOR<2> overflow{{{false,M::MAXIMUM,1},{false,1,2}}};
static_assert(!M::INCORPORATE(overflow).VALID);
static_assert(M::INCORPORATE(overflow).ORIGINAL.COMPONENT[0].NUMERATOR==M::MAXIMUM);
static_assert(!M::CASCADES(M::VECTOR<129>{}).VALID);
constexpr auto q=[](M::UNIT n) noexcept{return n>=3;};
constexpr auto a=M::RECURSSION(9,8,q);
static_assert(a.ACCEPTANCE && a.INCORPORATED==3 && a.REMAINING==6 && M::INVARIANT(a));
static_assert(!M::RECURSSION(9,2,q).ACCEPTANCE);
static_assert(!M::RECURSSION(9,128,q).ACCEPTANCE);
static_assert(F::FRACTION_FORM::STANDARDIZED[2].NUMERATOR==-9);
static_assert(F::FRACTION_FORM::STANDARDIZED[2].DENOMINATOR==12);
int main(){return F::CERTIFICATION.VALID && M::INVARIANT(a)?0:1;}
