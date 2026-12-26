/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "FLOMOTION_VELULARI_R09.hpp"
namespace GLONASS::FLOMOTION_ACCELERATION_R09 {
namespace V=FLOMOTION_VELULARI_R09;
namespace R=V::R;
namespace N=V::N;
namespace P=V::P;
using U=V::U;using I=V::I;using Status=V::Status;
inline constexpr U H=V::H;
struct Dynamics {
 U relative_ms{};
 V::Vector acceleration_left_m_s2{},acceleration_right_m_s2{};
 V::Vector force_left_mn{},force_right_mn{},impulse_g_mm_s{};
 bool has_left{},work_negative{};
 U twice_initial_energy_nj{};P::Ratio work_factor{};
 V::T::Signed power_left_uw{},power_right_uw{};
};
// Constant braking only on the admitted terminal interval; explicit
// right-hand rest continuation at H. No derivative across R06 impulses.
// Work = sign * twice_initial_energy_nj/2 * work_factor in nJ.
// Factored form avoids overflow at the largest admitted mass/velocity.
constexpr bool dynamics(const N::State& f,I mass,U t,Dynamics& out) noexcept {
 V::Point p{};if(!V::point(f,mass,t,p))return false;
 Dynamics z{};z.relative_ms=t;z.has_left=t!=0;
 z.acceleration_left_m_s2.denominator=z.acceleration_right_m_s2.denominator=H;
 z.force_left_mn.denominator=z.force_right_mn.denominator=z.impulse_g_mm_s.denominator=H;
 I power=0;
 for(unsigned k=0;k<3;++k){
  const I a=-f.velocity_mm_s.x[k],force=mass*a;
  if(z.has_left){
   z.acceleration_left_m_s2.numerator.x[k]=a;
   z.force_left_mn.numerator.x[k]=force;
  }
  if(t<H){
   z.acceleration_right_m_s2.numerator.x[k]=a;
   z.force_right_mn.numerator.x[k]=force;
  }
  z.impulse_g_mm_s.numerator.x[k]=force*static_cast<I>(t);
  if(z.impulse_g_mm_s.numerator.x[k]!=p.momentum_g_mm_s.numerator.x[k]-f.momentum.x[k]*static_cast<I>(H))return false;
  power+=force*p.velocity_mm_s.numerator.x[k];
 }
 z.twice_initial_energy_nj=static_cast<U>(f.twice_energy_nj);
 const U g=t*(2*H-t);
 z.work_negative=z.twice_initial_energy_nj!=0&&g!=0;
 if(power!=-f.twice_energy_nj*static_cast<I>(H-t)||
 !P::O::reduce({g,H*H},z.work_factor)||
 !V::signed_ratio(z.has_left?power:0,H*H,z.power_left_uw)||
 !V::signed_ratio(t<H?power:0,H*H,z.power_right_uw))return false;
 out=z;return true;
}
struct Report {
 V::Frame frame{};V::Request request{};
 Dynamics start{},query{},threshold{},before_zero{},terminal{},horizon_end{};
 U reference_ticks{},reference_intervals{},integrated_work_weight{};
 bool reconciled{};
};
// ALPINE work/acceleration recurrence: compare every sample to direct
// VELULARI, check each interval force dot trapezoid and energy delta in
// factored form. Do not accumulate raw wide work products.
constexpr Status audit(const N::Report& prior,const V::Report& v,const R::Report& r,Report& out) noexcept {
 V::Report expected{};
 const auto s=V::build(prior,v.request,r.supine,expected);if(s!=Status::PASS)return s;
 if(!r.reconciled||r.request.query_ms!=v.request.query_ms||
 r.request.phase_digit!=v.request.phase_digit||!V::match(expected.before_zero,r.before_zero)||
 r.origin_ms!=prior.final.elapsed_ms||
 r.absolute_zero_ms!=prior.final.elapsed_ms+expected.zero_ms||
 r.alpine.zero_ms!=expected.zero_ms||r.alpine.threshold_ms!=expected.threshold_ms||
 r.alpine.ticks!=H+1||!V::same(v.frame,expected.frame)||
 !N::same(v.origin,expected.origin)||v.mass_g!=expected.mass_g||
 v.zero_ms!=expected.zero_ms||v.threshold_ms!=expected.threshold_ms||
 !V::same(v.start,expected.start)||!V::same(v.query,expected.query)||
 !V::same(v.threshold,expected.threshold)||!V::same(v.before_zero,expected.before_zero)||
 !V::same(v.terminal,expected.terminal))return Status::HOLD;
 Report z{};z.frame=v.frame;z.request=v.request;
 const auto& f=prior.final;const I m=prior.input.mass_g;
 const I h=static_cast<I>(H);const U e=static_cast<U>(f.twice_energy_nj);
 I vel[3]{},disp[3]{},force[3]{};
 U norm0=0,weight=0,threshold=0,zero=0;bool found_threshold=false,found_zero=false;
 for(unsigned k=0;k<3;++k){
  const I q=f.velocity_mm_s.x[k];vel[k]=q*h;force[k]=-m*q;norm0+=static_cast<U>(q*q);
 }
 for(U t=0;t<=H;++t){
  V::Point p{};Dynamics a{};
  if(!V::point(f,m,t,p)||!dynamics(f,m,t,a))return Status::HOLD;
  U norm=0;I reference_power=0;
  for(unsigned k=0;k<3;++k){
   const I q=f.velocity_mm_s.x[k];
   norm+=static_cast<U>(vel[k]*vel[k]);
   reference_power+=force[k]*vel[k];
   if(t==v.request.query_ms&&(r.alpine.query_velocity_n[k]!=vel[k]||
    r.alpine.query_displacement_n[k]!=disp[k]))return Status::HOLD;
   if(t==H-1&&r.alpine.before_zero_velocity_n[k]!=vel[k])return Status::HOLD;
   if(t==v.zero_ms&&r.alpine.terminal_displacement_n[k]!=disp[k])return Status::HOLD;
   if(p.velocity_mm_s.numerator.x[k]!=vel[k]||
    p.displacement_um.numerator.x[k]!=disp[k]||
    p.position_um.numerator.x[k]!=f.position_um.x[k]*2*h+disp[k]||
    p.momentum_g_mm_s.numerator.x[k]!=m*vel[k]||
    a.impulse_g_mm_s.numerator.x[k]!=m*(vel[k]-q*h)||
    a.acceleration_right_m_s2.numerator.x[k]!=(t<H?-q:0)||
    a.acceleration_left_m_s2.numerator.x[k]!=(t?-q:0)||
    a.force_right_mn.numerator.x[k]!=(t<H?force[k]:0)||
    a.force_left_mn.numerator.x[k]!=(t?force[k]:0))return Status::HOLD;
  }
  V::T::Signed left{},right{};
  if(!V::signed_ratio(t?reference_power:0,H*H,left)||
   !V::signed_ratio(t<H?reference_power:0,H*H,right)||
   !V::same(left,a.power_left_uw)||!V::same(right,a.power_right_uw)||
   a.has_left!=(t!=0)||
   (t==v.request.query_ms&&r.alpine.query_squared!=norm)||
   (t==H-1&&r.alpine.before_zero_squared!=norm)||
   !P::O::equal(p.speed_squared,{norm,H*H})||
   !P::O::equal(a.work_factor,{weight,H*H})||
   a.work_negative!=(e!=0&&weight!=0)||
   (norm0&&norm+norm0*weight!=norm0*H*H))return Status::HOLD;
  if(!found_threshold&&norm<=2*H*H/static_cast<U>(m)){threshold=t;found_threshold=true;}
  if(!found_zero&&!norm){zero=t;found_zero=true;}
  if(t==0)z.start=a;
  if(t==v.request.query_ms)z.query=a;
  if(t==v.threshold_ms)z.threshold=a;
  if(t==H-1)z.before_zero=a;
  if(t==v.zero_ms)z.terminal=a;
  if(t==H)z.horizon_end=a;
  ++z.reference_ticks;
  if(t<H){
   U next_norm=0;I work=0;
   for(unsigned k=0;k<3;++k){
    const I next=vel[k]-f.velocity_mm_s.x[k];
    work+=force[k]*(vel[k]+next);
    disp[k]+=vel[k]+next;vel[k]=next;
    next_norm+=static_cast<U>(next*next);
   }
   const U step=2*(H-t)-1;
   // Each interval product fits signed 64-bit: <=2.469e18.
   // Norm difference multiplied by mass also fits per interval.
   if(next_norm>norm||norm-next_norm!=norm0*step||
    work!=-static_cast<I>(e)*static_cast<I>(step))return Status::HOLD;
   weight+=step;++z.reference_intervals;
  }
 }
 if(!found_threshold||!found_zero||threshold!=v.threshold_ms||zero!=v.zero_ms||weight!=H*H)return Status::HOLD;
 z.integrated_work_weight=weight;z.reconciled=true;out=z;return Status::PASS;
}
struct Forecast {R::Report terminal{};V::Report vector{};Report acceleration{};};
inline Status evaluate(const N::Report& prior,const V::Request& in,Forecast& out) noexcept {
 if(!in.cartesian||in.query_ms>H||!in.phase_digit||in.phase_digit>9)return Status::REJECTED;
 Forecast z{};const auto s=R::forecast(prior,{in.query_ms,in.phase_digit},z.terminal);
 if(s!=Status::PASS)return s;
 const auto v=V::build(prior,in,z.terminal.supine,z.vector);if(v!=Status::PASS)return v;
 const auto a=audit(prior,z.vector,z.terminal,z.acceleration);if(a!=Status::PASS)return a;
 out=z;return Status::PASS;
}
inline constexpr bool ACCEPTED=false,RELEASE_HOLD=true;
}
