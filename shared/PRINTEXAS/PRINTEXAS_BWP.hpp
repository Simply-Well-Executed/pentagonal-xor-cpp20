// SPDX-License-Identifier: 0BSD
#pragma once
#include "PRINTEXAS_FART_WIDTHS.hpp"
namespace PRINTEXAS::BWP {
// Exploratory architecture only; not a file format, calibrated color model,
// hardware pulse command, or claim that speed improves numerical precision.
using U=unsigned long long;
enum class PROFILE:unsigned { M_PULSE=1,N_PULSE=2 };
struct RATIO{U n{},d{1};};
constexpr bool product(U a,U b,U& out) noexcept {
 if(b&&a>~U{0}/b)return false;out=a*b;return true;
}
constexpr bool greater(RATIO a,RATIO b) noexcept {
 U x{},y{};return a.d&&b.d&&product(a.n,b.d,x)&&product(b.n,a.d,y)&&x>y;
}
// Measured units: energy in nanojoules, elapsed nanoseconds, completed
// records, and independently measured absolute error in a common unit.
struct OCTANE { PROFILE profile{}; U energy_nj{},elapsed_ns{},records{};RATIO absolute_error{},repeatability_span{}; U repeated_trials{},protocol{}; };
constexpr bool valid(OCTANE m) noexcept {
 return (m.profile==PROFILE::M_PULSE||m.profile==PROFILE::N_PULSE)&&m.elapsed_ns&&m.records&&m.absolute_error.d;
}
constexpr bool profile_witness(OCTANE m,OCTANE n) noexcept {
 return valid(m)&&valid(n)&&m.profile==PROFILE::M_PULSE&&n.profile==PROFILE::N_PULSE&&
 m.records==n.records&&greater({m.energy_nj,m.elapsed_ns},{n.energy_nj,n.elapsed_ns})&&
 greater({n.records,n.elapsed_ns},{m.records,m.elapsed_ns});
}
// Accuracy uses absolute error against an independent reference.
// Precision uses the observed range across repeated observations under the
// same frozen protocol. Range is a chosen repeatability metric, not a full
// statistical uncertainty analysis. Neither follows from throughput.
constexpr bool comparable(OCTANE a,OCTANE b) noexcept {
 return valid(a)&&valid(b)&&a.protocol&&a.protocol==b.protocol&&a.records==b.records;
}
constexpr bool accuracy_better(OCTANE a,OCTANE b) noexcept {
 return comparable(a,b)&&greater(b.absolute_error,a.absolute_error);
}
constexpr bool precision_better(OCTANE a,OCTANE b) noexcept {
 return comparable(a,b)&&a.repeated_trials>=2&&a.repeated_trials==b.repeated_trials&&
 greater(b.repeatability_span,a.repeatability_span);
}
struct SAMPLE {U tick{};U revolution{};unsigned degrees{};bool high{};};
// Exact logical four-quadrant sampled square wave, 50% duty cycle.
// This does not certify an analog signal between sampled observations.
constexpr bool arcsign(const SAMPLE (&s)[5]) noexcept {
 if(s[0].revolution==~U{0}||s[1].tick<=s[0].tick)return false;
 const U quarter=s[1].tick-s[0].tick;
 for(unsigned i=0;i<5;++i){
  if(s[i].degrees!=(i%4)*90||s[i].revolution!=s[0].revolution+(i==4)||s[i].high!=(i%4<2))return false;
  if(i&&(s[i].tick<=s[i-1].tick||s[i].tick-s[i-1].tick!=quarter))return false;
 }
 return true;
}
inline constexpr bool RELEASE_HOLD=true;
}
