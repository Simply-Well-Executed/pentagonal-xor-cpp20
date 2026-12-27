/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "FLOMOTION_TERMINAL_R08.hpp"
// VELULARI = VEVFA = VECTOR. A time-dependent model, not a type alias
// for elementary Vec or historical VECTORSTAR/LONGA transport.
namespace GLONASS::FLOMOTION_VELULARI_R09 {
namespace R=FLOMOTION_TERMINAL_R08;
namespace T=R::T;
namespace N=R::N;
namespace P=R::P;
using U=R::U;using I=R::I;using Status=R::Status;using Ratio=T::Ratio;
inline constexpr U H=R::horizon;
struct Frame {U source{},protocol{},sample{},cartesian{};};
struct Request {U cartesian{},query_ms{};unsigned phase_digit{};};
// Explicit common-denominator vector. Unit is specified by field name.
// Signed numerators are not rounded; zero has no negative sign.
struct Vector {N::Vec numerator{};U denominator{};};
constexpr bool same(Vector a,Vector b) noexcept {
 return a.denominator==b.denominator&&N::equal(a.numerator,b.numerator);
}
constexpr bool signed_ratio(I n,U d,T::Signed& out) noexcept {
 T::Signed z{};z.negative=n<0;
 if(!P::O::reduce({N::abs_component(n),d},z.magnitude))return false;
 out=z;return true;
}
constexpr bool same(T::Signed a,T::Signed b) noexcept {
 return a.negative==b.negative&&P::O::equal(a.magnitude,b.magnitude);
}
constexpr bool same(Frame a,Frame b) noexcept {
 return a.source==b.source&&a.protocol==b.protocol&&a.sample==b.sample&&a.cartesian==b.cartesian;
}
// Bounded free-vector algebra in a common declared Cartesian frame,
// same caller-declared units. Dot/cross are not mixed-unit addition.
struct Algebra {
 U cartesian{};N::Vec left{},right{},sum{},difference{},cross{},scaled{};
 I scale{},dot{};U left_squared{},right_squared{};
 bool projection_defined{};T::Signed projection_coefficient{};
};
constexpr bool algebra(U frame,N::Vec a,N::Vec b,I scale,Algebra& out) noexcept {
 if(!frame||!N::bounded(a,N::velocity_max)||!N::bounded(b,N::velocity_max)||
 scale<-N::velocity_max||scale>N::velocity_max)return false;
 Algebra z{};z.cartesian=frame;z.left=a;z.right=b;z.scale=scale;
 I ca=0,cb=0;
 for(unsigned k=0;k<3;++k){
  const unsigned j=(k+1)%3,l=(k+2)%3;
  z.sum.x[k]=a.x[k]+b.x[k];z.difference.x[k]=a.x[k]-b.x[k];
  z.scaled.x[k]=a.x[k]*scale;z.dot+=a.x[k]*b.x[k];
  z.cross.x[k]=a.x[j]*b.x[l]-a.x[l]*b.x[j];
  z.left_squared+=static_cast<U>(a.x[k]*a.x[k]);
  z.right_squared+=static_cast<U>(b.x[k]*b.x[k]);
  ca+=z.cross.x[k]*a.x[k];cb+=z.cross.x[k]*b.x[k];
 }
 if(ca||cb)return false;
 z.projection_defined=z.right_squared!=0;
 if(z.projection_defined&&!signed_ratio(z.dot,z.right_squared,z.projection_coefficient))return false;
 out=z;return true;
}
struct Point {
 U relative_ms{},absolute_ms{};
 Vector position_um{},displacement_um{},velocity_mm_s{},momentum_g_mm_s{};
 Ratio speed_squared{},energy_scale{};
 U twice_initial_energy_nj{};
 N::Vec primitive_direction{};bool direction_defined{},zero_energy{};
};
// Direct vector-valued trajectory on the same frame and clock. The
// future position range is bounded by the admitted R06 position plus
// <=20,600,000 um per axis. No angle-to-velocity conversion.
constexpr bool point(const N::State& f,I mass,U t,Point& out) noexcept {
 N::State check{};
 if(t>H||!N::state(f.elapsed_ms,f.position_um,f.velocity_mm_s,mass,check)||!N::same(f,check))return false;
 Point z{};z.relative_ms=t;z.absolute_ms=f.elapsed_ms+t;
 const I h=static_cast<I>(H),r=static_cast<I>(H-t),g=static_cast<I>(t*(2*H-t));
 z.position_um.denominator=z.displacement_um.denominator=2*H;
 z.velocity_mm_s.denominator=z.momentum_g_mm_s.denominator=H;
 U norm=0,divisor=0;
 for(unsigned k=0;k<3;++k){
  const I v=f.velocity_mm_s.x[k];
  const I vscaled=v*r;
  const I d=v*g;
  z.displacement_um.numerator.x[k]=d;
  z.position_um.numerator.x[k]=f.position_um.x[k]*2*h+d;
  z.velocity_mm_s.numerator.x[k]=vscaled;
  z.momentum_g_mm_s.numerator.x[k]=mass*vscaled;
  norm+=static_cast<U>(vscaled*vscaled);
  divisor=P::O::gcd(divisor,N::abs_component(vscaled));
 }
 if(!P::O::reduce({norm,H*H},z.speed_squared)||
 !P::O::reduce({static_cast<U>(r*r),H*H},z.energy_scale))return false;
 z.twice_initial_energy_nj=static_cast<U>(f.twice_energy_nj);
 z.zero_energy=norm==0;z.direction_defined=!z.zero_energy;
 if(z.direction_defined){
  if(!divisor)return false;
  for(unsigned k=0;k<3;++k)z.primitive_direction.x[k]=z.velocity_mm_s.numerator.x[k]/static_cast<I>(divisor);
 }
 out=z;return true;
}
constexpr bool same(const Point& a,const Point& b) noexcept {
 return a.relative_ms==b.relative_ms&&a.absolute_ms==b.absolute_ms&&
 same(a.position_um,b.position_um)&&same(a.displacement_um,b.displacement_um)&&
 same(a.velocity_mm_s,b.velocity_mm_s)&&same(a.momentum_g_mm_s,b.momentum_g_mm_s)&&
 P::O::equal(a.speed_squared,b.speed_squared)&&P::O::equal(a.energy_scale,b.energy_scale)&&
 a.twice_initial_energy_nj==b.twice_initial_energy_nj&&
 N::equal(a.primitive_direction,b.primitive_direction)&&a.direction_defined==b.direction_defined&&a.zero_energy==b.zero_energy;
}
constexpr bool match(const Point& a,const T::Sample& b) noexcept {
 bool threshold=false;
 if(a.relative_ms>H||!T::at_threshold(a.twice_initial_energy_nj,H,a.relative_ms,threshold)||
 a.relative_ms!=b.elapsed_ms||a.zero_energy!=b.zero_energy||threshold!=b.at_or_below_nj||
 a.twice_initial_energy_nj!=b.base_twice_energy_nj||!P::O::equal(a.energy_scale,b.energy_scale)||
 !P::O::equal(b.speed_scale,{H-a.relative_ms,H}))return false;
 for(unsigned k=0;k<3;++k){
  if(!R::component(b.velocity_mm_s[k],a.velocity_mm_s.numerator.x[k],a.velocity_mm_s.denominator)||
   !R::component(b.displacement_um[k],a.displacement_um.numerator.x[k],a.displacement_um.denominator))return false;
 }
 return true;
}
struct Report {
 Frame frame{};Request request{};N::State origin{};I mass_g{};
 Point start{},query{},threshold{},before_zero{},terminal{};
 U zero_ms{},threshold_ms{};
};
// Called with a recomputed terminal witness. Verify relevant source,
// clocks, vectors and scales again; no authentication of external reports.
constexpr Status build(const N::Report& prior,const Request& in,const T::Report& terminal,Report& out) noexcept {
 if(!in.cartesian||in.query_ms>H||!in.phase_digit||in.phase_digit>9)return Status::REJECTED;
 if(!N::reverse_check(prior)||!N::same(prior.final,terminal.final)||
 terminal.mass_g!=prior.input.mass_g||terminal.request.horizon_ms!=H||
 terminal.request.query_ms!=in.query_ms||terminal.request.phase_digit!=in.phase_digit||
 terminal.digits.phase_digit!=in.phase_digit)return Status::HOLD;
 Report z{};z.request=in;z.origin=prior.final;z.mass_g=prior.input.mass_g;
 z.frame={prior.input.source,prior.input.protocol,prior.input.sample,in.cartesian};
 z.zero_ms=terminal.zero_ms;z.threshold_ms=terminal.first_at_or_below_nj_ms;
 const bool resting=N::zero(prior.final.velocity_mm_s);
 U tick=0,comparisons=0;
 if(z.zero_ms!=(resting?0:H)||!T::locate(static_cast<U>(z.origin.twice_energy_nj),H,tick,comparisons)||
 tick!=z.threshold_ms||!point(z.origin,z.mass_g,0,z.start)||
 !point(z.origin,z.mass_g,in.query_ms,z.query)||!point(z.origin,z.mass_g,tick,z.threshold)||
 !point(z.origin,z.mass_g,H-1,z.before_zero)||!point(z.origin,z.mass_g,z.zero_ms,z.terminal)||
 !match(z.query,terminal.query)||!match(z.threshold,terminal.threshold)||
 !match(z.terminal,terminal.terminal)||z.before_zero.zero_energy!=resting||!z.terminal.zero_energy)return Status::HOLD;
 out=z;return Status::PASS;
}
struct Forecast {T::Report terminal{};Report vector{};};
inline Status evaluate(const N::Report& prior,const Request& in,Forecast& out) noexcept {
 if(!in.cartesian||in.query_ms>H||!in.phase_digit||in.phase_digit>9)return Status::REJECTED;
 Forecast z{};const auto s=T::forecast(prior,{H,in.query_ms,in.phase_digit},z.terminal);
 if(s!=Status::PASS)return s;
 const auto q=build(prior,in,z.terminal,z.vector);if(q!=Status::PASS)return q;
 out=z;return Status::PASS;
}
inline constexpr bool ACCEPTED=false,RELEASE_HOLD=true;
}
