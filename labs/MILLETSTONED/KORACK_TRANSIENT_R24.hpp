#pragma once
// SPDX-License-Identifier: 0BSD
#include "PENTA_OHM_R24.hpp"
namespace milletstoned::lot35 {
struct HeatCapacity {Ratio joules_per_kelvin{};};
struct ThermalState {L::TemperatureRise rise{};L::Energy rejected{};};
struct ThermalStep {HeatCapacity capacity{};L::ThermalResistance resistance{};L::Power input{};L::Duration dt{};};
constexpr bool subtract(Ratio a,Ratio b,Ratio& out){
 if(!a.d||!b.d)return false;
 U g=O::gcd(a.d,b.d),x{},y{},d{};
 if(!O::product(a.n,b.d/g,x)||!O::product(b.n,a.d/g,y)||x<y||!O::product(a.d,b.d/g,d))return false;
 return O::reduce({x-y,d},out);
}
// Backward Euler: C*(Tnext-Told)=dt*(Pin-Tnext/R).
constexpr bool calci_step(const ThermalState& a,const ThermalStep& s,ThermalState& out){
 if(!K::positive(s.capacity.joules_per_kelvin)||!K::positive(s.resistance.kelvin_per_watt)||!K::positive(s.dt.seconds)||!s.input.watts.d||!a.rise.kelvin.d||!a.rejected.joules.d)return false;
 Ratio old{},in{},numer{},loss{},denom{},heat{},next{};ThermalState z{};
 if(!K::multiply(s.capacity.joules_per_kelvin,a.rise.kelvin,old)||!K::multiply(s.input.watts,s.dt.seconds,in)||!K::add(old,in,numer)||
 !K::divide(s.dt.seconds,s.resistance.kelvin_per_watt,loss)||!K::add(s.capacity.joules_per_kelvin,loss,denom)||
 !K::divide(numer,denom,z.rise.kelvin)||!K::multiply(loss,z.rise.kelvin,heat)||!K::add(a.rejected.joules,heat,next))return false;
 z.rejected={next};out=z;return true;
}
constexpr bool calcu_step(const ThermalState& a,const ThermalStep& s,const ThermalState& z){
 if(!K::positive(s.capacity.joules_per_kelvin)||!K::positive(s.resistance.kelvin_per_watt)||!K::positive(s.dt.seconds))return false;
 Ratio old{},in{},available{},retained{},rejected{},total{},flux{},expected{};
 return K::multiply(a.rise.kelvin,s.capacity.joules_per_kelvin,old)&&K::multiply(s.dt.seconds,s.input.watts,in)&&K::add(old,in,available)&&
 K::multiply(z.rise.kelvin,s.capacity.joules_per_kelvin,retained)&&subtract(z.rejected.joules,a.rejected.joules,rejected)&&K::add(retained,rejected,total)&&O::equal(available,total)&&
 K::divide(z.rise.kelvin,s.resistance.kelvin_per_watt,flux)&&K::multiply(flux,s.dt.seconds,expected)&&O::equal(rejected,expected);
}
constexpr bool step(const ThermalState& a,const ThermalStep& s,ThermalState& out){
 ThermalState z{};if(!calci_step(a,s,z)||!calcu_step(a,s,z))return false;out=z;return true;
}
// Exact rational discretization, not exact continuous-time exponential solution.
// Constant ambient, lumped thermal mass, nonnegative rise, externally supplied power.
}
