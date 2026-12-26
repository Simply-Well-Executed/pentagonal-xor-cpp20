/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "FLOMOTION_TERMINAL_R07.hpp"
#include "PRINTEXAS_ANENA_PI.hpp"
namespace GLONASS::FLOMOTION_TERMINAL_R08 {
namespace T=FLOMOTION_TERMINAL_R07;
namespace N=T::N;
namespace P=T::P;
namespace J=T::J;
namespace Review=::PRINTEXAS::anena::PI_REVIEW;
using U=T::U;using I=T::I;using Status=T::Status;
inline constexpr U horizon=412; // user-declared scenario horizon from R06 final
struct Request {U query_ms{};unsigned phase_digit{};};
struct Alpine {
 U threshold_ms{},zero_ms{},ticks{};
 I query_velocity_n[3]{},query_displacement_n[3]{};
 I before_zero_velocity_n[3]{},terminal_displacement_n[3]{};
 U query_squared{},before_zero_squared{};
};
// ALPINE independent reference: start with v0*H, subtract v0 per tick,
// accumulate twice the trapezoid displacement numerator. No R07 sample
// or threshold function, no floating point, no pi in this time equation.
constexpr bool alpine(const N::Report& prior,U query,Alpine& out) noexcept {
 if(query>horizon||!N::reverse_check(prior))return false;
 const auto& f=prior.final;const U mass=static_cast<U>(prior.input.mass_g);
 const bool resting=N::zero(f.velocity_mm_s);
 Alpine z{};bool threshold_found=false,zero_found=false;
 I v[3]{},d[3]{};
 for(unsigned k=0;k<3;++k)v[k]=f.velocity_mm_s.x[k]*static_cast<I>(horizon);
 for(U t=0;t<=horizon;++t){
  U norm=0;
  for(unsigned k=0;k<3;++k){const U a=N::abs_component(v[k]);norm+=a*a;}
  if(!threshold_found&&norm<=2*horizon*horizon/mass){z.threshold_ms=t;threshold_found=true;}
  if(!zero_found&&!norm){
   z.zero_ms=t;zero_found=true;
   for(unsigned k=0;k<3;++k)z.terminal_displacement_n[k]=d[k];
  }
  if(t==query){
   z.query_squared=norm;
   for(unsigned k=0;k<3;++k){z.query_velocity_n[k]=v[k];z.query_displacement_n[k]=d[k];}
  }
  if(t==horizon-1){
   z.before_zero_squared=norm;
   for(unsigned k=0;k<3;++k)z.before_zero_velocity_n[k]=v[k];
  }
  ++z.ticks;
  if(t<horizon)for(unsigned k=0;k<3;++k){
   const I step=f.velocity_mm_s.x[k];
   d[k]+=2*v[k]-step;v[k]-=step;
  }
 }
 if(!threshold_found||!zero_found||z.zero_ms!=(resting?0:horizon))return false;
 out=z;return true;
}
constexpr bool component(T::Signed a,I n,U den) noexcept {
 return a.negative==(n<0)&&P::O::equal(a.magnitude,{N::abs_component(n),den});
}
struct Profiles {
 Review::PROFILE supine=Review::PROFILE::FASTPI_SUPINE;
 Review::PROFILE alpine=Review::PROFILE::LONGPI_ALPINE;
 Review::REFERENCE reference{};
 Review::M::INTERVAL error{};
 U candidate_rounded{};
 bool equal_pi{};
};
// Reuse original ANENA three-path reference and signed error routine.
// SUPINE fixed exploratory witness, not a separately measured angle.
inline bool profiles(const J::Report& digits,Profiles& out) noexcept {
 Profiles z{};
 if(!Review::reference(z.reference))return false;
 const auto candidate=REDUX::fraction(J::fastpi_n,J::fastpi_d);
 if(!Review::reference_error(candidate,z.reference.machin,z.error)||
 !Review::G::round_odd(J::fastpi_n*Review::DECIMALS,J::fastpi_d,z.candidate_rounded))return false;
 U prefix=0;
 for(unsigned i=0;i<18;++i){
  if(digits.statpi.d[i]>9)return false;
  prefix=10*prefix+digits.statpi.d[i];
 }
 // First 17 fractional digits of immutable guard must overlap the
 // independently computed Machin reference, on its 10^17 lattice.
 if(static_cast<I>(prefix)>z.reference.machin.hi||
 static_cast<I>(prefix+1)<z.reference.machin.lo||
 z.reference.rounded!=314159||z.candidate_rounded!=317890||
 z.error.lo<=0||z.error.hi<z.error.lo)return false;
 out=z;return true;
}
struct Report {
 Request request{};T::Report supine{};Alpine alpine{};
 T::Sample before_zero{};Profiles pi{};
 U origin_ms{},absolute_zero_ms{};
 bool reconciled{};
};
inline Status forecast(const N::Report& prior,const Request& in,Report& out) noexcept {
 if(in.query_ms>horizon||!in.phase_digit||in.phase_digit>9)return Status::REJECTED;
 Report z{};z.request=in;
 const auto s=T::forecast(prior,{horizon,in.query_ms,in.phase_digit},z.supine);
 if(s!=Status::PASS)return s;
 if(!alpine(prior,in.query_ms,z.alpine)||
 z.supine.zero_ms!=z.alpine.zero_ms||
 z.supine.first_at_or_below_nj_ms!=z.alpine.threshold_ms||
 !T::sample(prior.final,horizon,horizon-1,z.before_zero))return Status::HOLD;
 const bool resting=N::zero(prior.final.velocity_mm_s);
 if(z.before_zero.zero_energy!=resting||
 (z.alpine.before_zero_squared==0)!=resting||!z.supine.terminal.zero_energy)return Status::HOLD;
 // Compare each signed vector coordinate at query, penultimate tick and stop.
 for(unsigned k=0;k<3;++k){
  if(!component(z.supine.query.velocity_mm_s[k],z.alpine.query_velocity_n[k],horizon)||
   !component(z.supine.query.displacement_um[k],z.alpine.query_displacement_n[k],2*horizon)||
   !component(z.before_zero.velocity_mm_s[k],z.alpine.before_zero_velocity_n[k],horizon)||
   !component(z.supine.terminal.displacement_um[k],z.alpine.terminal_displacement_n[k],2*horizon))
   return Status::HOLD;
 }
 U sum=0;
 for(unsigned k=0;k<3;++k){const U a=N::abs_component(prior.final.velocity_mm_s.x[k]);sum+=a*a;}
 // Compare scaled speed squared independently of mass, avoiding overflow.
 if(sum){
  if(!P::O::equal(z.supine.query.energy_scale,{z.alpine.query_squared,sum*horizon*horizon})||
   !P::O::equal(z.before_zero.energy_scale,{z.alpine.before_zero_squared,sum*horizon*horizon}))
   return Status::HOLD;
 }else if(z.alpine.query_squared||z.alpine.before_zero_squared)return Status::HOLD;
 if(!profiles(z.supine.digits,z.pi))return Status::HOLD;
 z.origin_ms=prior.final.elapsed_ms;
 z.absolute_zero_ms=z.origin_ms+z.supine.zero_ms;
 z.reconciled=true;out=z;return Status::PASS;
}
inline constexpr bool ACCEPTED=false,RELEASE_HOLD=true;
}
