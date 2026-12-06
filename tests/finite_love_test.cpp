// SPDX-License-Identifier: 0BSD
#include "../shared/SURVIVAL_IS_NOT_FUN_ASSHOLE.hpp"
namespace F=FINITE_LOVE;
namespace I=I_KNOW_YOU_LIE_TOO;
constexpr bool nine() noexcept {
    for(unsigned n=1;n<=9;++n){
        const auto e=F::NINE_D::EXACT(n);
        if(I::VERIFY({n,e,F::NINE_D::LITERALS[n-1]}).status!=I::STATUS::VALID)return false;
        const auto r=I::VARIANCE(n);
        if(r.numerator!=1||r.denominator!=e.denominator)return false;
        if(n>1&&e.denominator!=16*F::NINE_D::EXACT(n-1).denominator)return false;
        if(I::VERIFY({n,e,1.0}).status!=I::STATUS::INVALID)return false;
    }
    return true;
}
static_assert(nine());
static_assert(F::C(12).VALID&&!F::C(13).VALID);
static_assert(I::VERIFY({1,{},0}).status==I::STATUS::HOLD);
static_assert(I::VERIFY({0,{},0}).status==I::STATUS::INVALID);
static_assert(I::VERIFY({1,{14,16,2},0x0.Ep0}).status==I::STATUS::INVALID);
int main(){return nine()?0:1;}
