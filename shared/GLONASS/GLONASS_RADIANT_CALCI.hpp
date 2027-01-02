// SPDX-License-Identifier: 0BSD
#pragma once
#include "../BIOMIZZ_JEWELS_LONGAS_TINGZ.hpp"
namespace GLONASS::RADIANT::CALCI {
namespace J=::GLONASS::BIOMIZZ_JEWELS_LONGAS_TINGZ;
namespace R=J::R;
using U=R::U;
using Exact=R::RATIONAL<2>;
using State=R::STATE;
// Distinct SI quantity tags: no implicit logical-tick, YIN or RF-I/Q conversion.
struct Seconds {Exact value{};};
struct Hertz {Exact value{};};
struct Metres {Exact value{};};
struct MetresPerSecond {Exact value{};};
struct Turns {Exact value{};};
struct HertzPerSecond {Exact value{};};
struct SignedCycleRate {Exact value{};};
inline constexpr U vacuum_c=299792458ULL;
inline constexpr bool NATIVE_QUALIFIED=false,PHYSICAL_MEASURED=false,RELEASE_HOLD=true;
constexpr bool positive(const Exact& x) noexcept {
 return R::accounting(x)&&!x.negative&&!R::zero(x.numerator);
}
constexpr bool nonnegative(const Exact& x) noexcept {
 return R::accounting(x)&&!x.negative;
}
// Existing rational quotient, cross-cancelled and checked; no rounding.
constexpr State period(Hertz f,Seconds& out) noexcept {
 if(!positive(f.value))return State::UNDEFINED;
 Exact one{},v{};R::make(false,1,1,one);
 auto s=R::quotient(one,f.value,v);
 if(s==State::EXACT)out={v};return s;
}
constexpr State frequency(Seconds t,Hertz& out) noexcept {
 if(!positive(t.value))return State::UNDEFINED;
 Exact one{},v{};R::make(false,1,1,one);
 auto s=R::quotient(one,t.value,v);
 if(s==State::EXACT)out={v};return s;
}
constexpr State wavelength(MetresPerSecond speed,Hertz f,Metres& out) noexcept {
 if(!positive(speed.value)||!positive(f.value))return State::UNDEFINED;
 Exact v{};auto s=R::quotient(speed.value,f.value,v);
 if(s==State::EXACT)out={v};return s;
}
// Phase in turns, not radians: phase=A*t^2+B*t+C; f=2*A*t+B.
// A is turns/s^2, B turns/s, C turns. Signed slope allowed.
// Widen all inputs to 8 limbs before polynomial evaluation; normalize
// and narrow only final results. Finite capacity exhaustion returns HOLD.
struct PhaseLaw {HertzPerSecond a{};SignedCycleRate b{};Turns c{};};
struct Sample {Turns phase{};SignedCycleRate instantaneous{};};
constexpr State sample(const PhaseLaw& law,Seconds t,Sample& out) noexcept {
 if(!nonnegative(t.value)||!R::accounting(law.a.value)||
 !R::accounting(law.b.value)||!R::accounting(law.c.value))return State::UNDEFINED;
 R::RATIONAL<8> a{},b{},c{},x{},two{},at{},h{},p{},d{},f{};
 if(R::resize(law.a.value,a)!=State::EXACT||
 R::resize(law.b.value,b)!=State::EXACT||
 R::resize(law.c.value,c)!=State::EXACT||
 R::resize(t.value,x)!=State::EXACT||
 R::make(false,2,1,two)!=State::EXACT)return State::HOLD;
 if(R::product(a,x,at)!=State::EXACT||
 R::sum(at,b,h)!=State::EXACT||
 R::product(h,x,p)!=State::EXACT||
 R::sum(p,c,p)!=State::EXACT||
 R::product(at,two,d)!=State::EXACT||
 R::sum(d,b,f)!=State::EXACT)return State::HOLD;
 Sample v{};
 if(R::resize(p,v.phase.value)!=State::EXACT||
 R::resize(f,v.instantaneous.value)!=State::EXACT)return State::HOLD;
 out=v;return State::EXACT;
}
// Exact analytic fixtures, authored only until native build receipt.
// No implicit conversion from generic SC01 ARRAY_ABC logical coefficients.
constexpr bool regression() noexcept {
 Exact one{},zero{},a{},b{},c{},t{},speed{},rf{},huge{},neg{};
 if(R::make(false,1,1,one)!=State::EXACT||
 R::make(false,3,2,a)!=State::EXACT||
 R::make(true,2,1,b)!=State::EXACT||
 R::make(false,1,4,c)!=State::EXACT||
 R::make(false,2,1,t)!=State::EXACT||
 R::make(false,vacuum_c,1,speed)!=State::EXACT||
 R::make(false,100000000,1,rf)!=State::EXACT||
 R::make(false,~U{0},1,huge)!=State::EXACT||
 R::make(true,1,1,neg)!=State::EXACT)return false;
 Seconds per{};Hertz hz{};Metres wave{};
 if(period({rf},per)!=State::EXACT||!J::equal(per.value,false,1,100000000)||
 frequency(per,hz)!=State::EXACT||!J::equal(hz.value,false,100000000,1)||
 wavelength({speed},{rf},wave)!=State::EXACT||
 !J::equal(wave.value,false,149896229,50000000))return false;
 if(period({zero},per)!=State::UNDEFINED||
 period({neg},per)!=State::UNDEFINED||
 !J::equal(per.value,false,1,100000000))return false;
 Sample s{};
 if(sample({{a},{b},{c}},{t},s)!=State::EXACT||
 !J::equal(s.phase.value,false,9,4)||
 !J::equal(s.instantaneous.value,false,4,1))return false;
 if(sample({{huge},{zero},{zero}},{t},s)!=State::HOLD||
 !J::equal(s.phase.value,false,9,4)||
 !J::equal(s.instantaneous.value,false,4,1))return false;
 if(sample({{a},{b},{c}},{neg},s)!=State::UNDEFINED)return false;
 if(sample({{a},{b},{c}},{zero},s)!=State::EXACT||
 !J::equal(s.phase.value,false,1,4)||
 !J::equal(s.instantaneous.value,true,2,1))return false;
 return true;
}
static_assert(regression());
}
