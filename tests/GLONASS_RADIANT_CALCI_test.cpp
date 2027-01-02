// SPDX-License-Identifier: 0BSD
#include "../shared/GLONASS/GLONASS_RADIANT_CALCI.hpp"
namespace C=GLONASS::RADIANT::CALCI;
namespace R=C::R;
using U=C::U;
// Independent small-domain integer oracle; does not call the production
// rational equality/normalization functions to validate results.
constexpr bool match(const C::Exact& x,long long n,U d) noexcept {
 if(x.kind!=R::KIND::FINITE||!d||x.negative!=(n<0)||
    x.numerator.limb[1]||x.denominator.limb[1]||
    !x.denominator.limb[0])return false;
 const U magnitude=static_cast<U>(n<0?-n:n); // fixture n is bounded
 return U(x.numerator.limb[0])*d==magnitude*x.denominator.limb[0];
}
constexpr C::Exact fixture(long long n,U d) noexcept {
 C::Exact x{};
 // Construct independent, potentially unreduced rational input.
 x.negative=n<0;
 x.numerator.limb[0]=static_cast<R::W>(n<0?-n:n);
 x.denominator.limb[0]=static_cast<R::W>(d);
 return x;
}
constexpr bool oracle() noexcept {
 for(int a=-2;a<=2;++a)for(int b=-2;b<=2;++b)
 for(int c=-1;c<=1;++c)for(int t=0;t<=3;++t){
  C::Sample out{};
  // A=a/2, B=b/3, C=c/4, t=t/2.
  // Direct common denominator 24; no Horner or rational engine in oracle.
  if(C::sample({{fixture(a,2)},{fixture(b,3)},{fixture(c,4)}},
               {fixture(t,2)},out)!=C::State::EXACT||
     !match(out.phase.value,3*a*t*t+4*b*t+6*c,24)||
     !match(out.instantaneous.value,3*a*t+2*b,6))return false;
 }
 return true;
}
constexpr bool negative_cases() noexcept {
 C::Sample s{{fixture(7,2)},{fixture(-3,1)}};
 auto invalid=fixture(1,0);
 if(C::sample({{invalid},{fixture(1,1)},{fixture(0,1)}},
              {fixture(1,1)},s)!=C::State::UNDEFINED||
    !match(s.phase.value,7,2)||!match(s.instantaneous.value,-3,1))return false;
 C::Metres m{fixture(7,2)};
 if(C::wavelength({fixture(0,1)},{fixture(1,1)},m)!=C::State::UNDEFINED||
    C::wavelength({fixture(1,1)},{fixture(-1,1)},m)!=C::State::UNDEFINED||
    !match(m.value,7,2))return false;
 return true;
}
// Keep the exhaustive oracle at runtime to avoid increasing existing
// constexpr step policy. No execution claim until native receipt exists.
static_assert(negative_cases());
int main(){
 if(!C::regression())return 1;
 if(!oracle())return 2;
 if(!negative_cases())return 3;
 return 0;
}
