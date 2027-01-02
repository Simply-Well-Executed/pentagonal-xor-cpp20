// SPDX-License-Identifier: 0BSD
#include "../shared/PRINTEXAS/PRINTEXAS_ANENA_PI.hpp"
namespace A=PRINTEXAS::anena;namespace P=A::PI_REVIEW;
constexpr bool alternate_fixture() noexcept {
 P::INTERVAL b{};P::M::INTERVAL m{};
 return P::alternate(b)&&b.lo==3141592653528LL&&b.hi==3141592653660LL&&
 P::M::pi_bound(192,m)&&m.lo==314159265358979220LL&&m.hi==314159265358979412LL&&
 !P::atan_alt(4,b)&&b.lo==3141592653528LL;
}
static_assert(alternate_fixture());
int main(){
 P::REPORT r{};const A::ZED_FRAME supplied{1,2,3,4,1789,30000};
 if(!P::qualify(supplied,r)||r.state!=P::STATE::ROUNDED_MISMATCH||
 r.candidate.numerator!=31789||r.candidate.denominator!=10000||
 r.candidate_rounded!=317890||r.reference.rounded!=314159)return 1;
 if(r.error.lo!=3730734641020588LL||r.error.hi!=3730734641020780LL)return 6;
 P::M::INTERVAL error{};
 if(!P::reference_error(REDUX::fraction(1,3),{0,0},error)||
 error.lo!=33333333333333333LL||error.hi!=33333333333333334LL)return 7;
 if(P::reference_error(REDUX::fraction(1,0),{0,0},error)||
 error.lo!=33333333333333333LL)return 8;
 const auto& a=r.reference.area;
 if(a.denominator!=17592186044416ULL||a.pi_lo!=55267465652424ULL||
 a.pi_hi!=55267499206852ULL)return 2;
 // A chosen rational in the correct rounding bin is not exact pi.
 const A::ZED_FRAME close{1,2,3,4,471975,10000000};
 if(!P::qualify(close,r)||r.state!=P::STATE::ROUNDED_MATCH||
 r.candidate_rounded!=314159||r.candidate.numerator!=1256637||
 r.candidate.denominator!=400000)return 3;
 auto invalid=close;invalid.i=0;
 if(P::qualify(invalid,r)||r.state!=P::STATE::ROUNDED_MATCH)return 4;
 return P::EXACT_FASTPI_EQUALS_PI||P::FLIGHT_AUTHORIZED||
 !P::RELEASE_HOLD||A::PI_QUALIFIED?5:0;
}
