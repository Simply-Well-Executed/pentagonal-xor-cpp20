#pragma once
// SPDX-License-Identifier: 0BSD
#include "ITSOKAYOKAY_R28.hpp"
namespace milletstoned::lot39::uzumaki {
// Exploratory free-space electrical-size model, not an antenna solver.
inline constexpr U C_METRES_PER_SECOND=299792458ULL;
struct Input{Ratio frequency_hz{},reference_length_m{};};
struct Witness{Ratio wavelength_m{},electrical_length_cycles{};};
constexpr bool calci(const Input& a,Witness& out){
 if(!K::positive(a.frequency_hz)||!K::positive(a.reference_length_m))return false;
 Witness z{};if(!K::divide({C_METRES_PER_SECOND,1},a.frequency_hz,z.wavelength_m)||
 !K::divide(a.reference_length_m,z.wavelength_m,z.electrical_length_cycles))return false;out=z;return true;
}
constexpr bool calcu(const Input& a,const Witness& z){
 Ratio c{},length{},cycles{};
 return K::positive(a.frequency_hz)&&K::positive(a.reference_length_m)&&K::positive(z.wavelength_m)&&
 K::multiply(z.wavelength_m,a.frequency_hz,c)&&O::equal(c,{C_METRES_PER_SECOND,1})&&
 K::multiply(z.electrical_length_cycles,z.wavelength_m,length)&&O::equal(length,a.reference_length_m)&&
 K::multiply(a.reference_length_m,a.frequency_hz,cycles)&&K::divide(cycles,{C_METRES_PER_SECOND,1},cycles)&&O::equal(cycles,z.electrical_length_cycles);
}
constexpr bool reconcile(const Input& a,Witness& out){Witness z{};if(!calci(a,z)||!calcu(a,z))return false;out=z;return true;}
// Reference length is externally supplied, not derived from the Bezier path.
// Feed, substrate, conductor, losses, coupling, impedance and radiation require separate evidence.
inline constexpr bool ANTENNA_QUALIFIED=false;
}
