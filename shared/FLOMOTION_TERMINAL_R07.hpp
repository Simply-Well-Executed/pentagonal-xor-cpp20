/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "FLOMOTION_INERTIA_R06.hpp"
#include "RAINBONEJEWLA_TERMINAL_R07.hpp"
namespace GLONASS::FLOMOTION_TERMINAL_R07 {
namespace N=FLOMOTION_INERTIA_R06;
namespace P=N::P;
namespace J=::GLONASS::RAINBONEJEWLA_TERMINAL_R07;
using U=N::U;using I=N::I;using Status=N::Status;using Ratio=P::Ratio;
struct Request {U horizon_ms{},query_ms{};unsigned phase_digit{};};
struct Signed {bool negative{};Ratio magnitude{};};
struct Sample {
 U elapsed_ms{};
 Ratio speed_scale{},energy_scale{};
 U base_twice_energy_nj{}; // K = base_twice_energy_nj * energy_scale / 2 nJ
 Signed velocity_mm_s[3]{},displacement_um[3]{};
 bool zero_energy{},at_or_below_nj{};
};
struct Report {
 Request request{};N::State final{};
 I mass_g{};U first_at_or_below_nj_ms{},zero_ms{},threshold_comparisons{};
 Sample query{},threshold{},terminal{};
 J::Report digits{};
};
// Forecast from an admitted R06 final state, not a force-free continuation.
// Hypothesis: fixed direction, uniform deceleration to rest at H ms,
// no further impulse; v(t)=v0*(H-t)/H. H is caller supplied, not inferred.
constexpr bool at_threshold(U e,U h,U t,bool& out) noexcept {
 if(!h||h>N::time_max||t>h||e>3000000000000000ULL)return false;
 if(!e){out=true;return true;}
 const U r=h-t;int cmp=0;
 if(!P::O::compare({r*r,h*h},{2,e},cmp))return false;
 out=cmp<=0;return true;
}
constexpr bool sample(const N::State& f,U h,U t,Sample& out) noexcept {
 if(!h||h>N::time_max||t>h||f.twice_energy_nj<0||f.twice_energy_nj>3000000000000000LL||
 !N::bounded(f.velocity_mm_s,N::velocity_max))return false;
 Sample z{};z.elapsed_ms=t;z.base_twice_energy_nj=static_cast<U>(f.twice_energy_nj);
 const U r=h-t;
 if(!P::O::reduce({r,h},z.speed_scale)||!P::O::reduce({r*r,h*h},z.energy_scale)||
 !at_threshold(z.base_twice_energy_nj,h,t,z.at_or_below_nj))return false;
 z.zero_energy=!z.base_twice_energy_nj||!r;
 for(unsigned k=0;k<3;++k){
  const I v=f.velocity_mm_s.x[k];const U a=N::abs_component(v);
  // Product bounds: <=10^11 and <=2*10^17 respectively.
  if(!P::O::reduce({a*r,h},z.velocity_mm_s[k].magnitude)||
   !P::O::reduce({a*t*(2*h-t),2*h},z.displacement_um[k].magnitude))return false;
  z.velocity_mm_s[k].negative=v<0&&z.velocity_mm_s[k].magnitude.n!=0;
  z.displacement_um[k].negative=v<0&&z.displacement_um[k].magnitude.n!=0;
 }
 out=z;return true;
}
constexpr bool locate(U e,U h,U& tick,U& comparisons) noexcept {
 if(!h||h>N::time_max||e>3000000000000000ULL)return false;
 U lo=0,hi=h,count=0;
 while(lo<hi){
  const U m=lo+(hi-lo)/2;bool yes=false;
  if(!at_threshold(e,h,m,yes))return false;++count;
  if(yes)hi=m;else lo=m+1;
 }
 bool yes=false;if(!at_threshold(e,h,lo,yes)||!yes)return false;++count;
 if(lo){if(!at_threshold(e,h,lo-1,yes)||yes)return false;++count;}
 tick=lo;comparisons=count;return true;
}
inline Status forecast(const N::Report& prior,const Request& in,Report& out) noexcept {
 if(!in.horizon_ms||in.horizon_ms>N::time_max||in.query_ms>in.horizon_ms||
 !in.phase_digit||in.phase_digit>9)return Status::REJECTED;
 if(!N::reverse_check(prior))return Status::HOLD;
 Report z{};z.request=in;z.final=prior.final;z.mass_g=prior.input.mass_g;
 const U e=static_cast<U>(z.final.twice_energy_nj);
 z.zero_ms=e?in.horizon_ms:0;
 if(!locate(e,in.horizon_ms,z.first_at_or_below_nj_ms,z.threshold_comparisons)||
 !sample(z.final,in.horizon_ms,in.query_ms,z.query)||
 !sample(z.final,in.horizon_ms,z.first_at_or_below_nj_ms,z.threshold)||
 !sample(z.final,in.horizon_ms,z.zero_ms,z.terminal)||
 !z.terminal.zero_energy||!z.threshold.at_or_below_nj||
 !J::calculate(in.phase_digit,z.digits))return Status::HOLD;
 out=z;return Status::PASS;
}
inline constexpr bool ACCEPTED=false,RELEASE_HOLD=true;
}
