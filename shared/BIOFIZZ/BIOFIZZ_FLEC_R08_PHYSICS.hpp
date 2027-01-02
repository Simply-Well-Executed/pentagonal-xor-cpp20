/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "BIOFIZZ_FLEC_R06_MATH.hpp"
#include "BIOFIZZ_FLEC_R07_ORACLE.hpp"
// R08 additive physical witnesses. No measured material constants or field solver.
namespace GLONASS::BIOFIZZ::FLEC_R08::PHYSICS {
namespace H=FLEC_R06;namespace O=FLEC_R07::ORACLE;namespace I=H::INTEGRATION;
using H::U;using H::Q;using H::INTERVAL;
constexpr bool inverse(INTERVAL x,INTERVAL& out) noexcept {
 INTERVAL t{};if(!H::valid(x)||!x.lo.n||!H::div({1,1},x.hi,t.lo)||!H::div({1,1},x.lo,t.hi))return false;
 out=t;return true;
}
constexpr bool quotient(INTERVAL a,INTERVAL b,INTERVAL& out) noexcept {
 INTERVAL t{};if(!H::valid(a)||!H::valid(b)||!b.lo.n||!H::div(a.lo,b.hi,t.lo)||!H::div(a.hi,b.lo,t.hi))return false;
 out=t;return true;
}
// e^(i omega t), field exp[-(alpha+i beta)z]. Input exact tan(delta),
// normalized by lossless k0=omega sqrt(mu epsilon), eta0=sqrt(mu/epsilon).
struct EM {INTERVAL alpha_over_k0{},beta_over_k0{},phase_v_over_v0{},eta_real_over_eta0{},eta_imag_over_eta0{};};
constexpr bool conductive(Q tangent,EM& out) noexcept {
 if(!H::valid(tangent)||H::cmp(tangent,{4,1})>0||tangent.d>1000)return false;
 Q s{},x{},l{},u{};INTERVAL d{},bl{},bu{},two_b{},q{};EM t{};
 if(!H::square(tangent,s)||!H::add({1,1},s,x)||!H::sqrt_bounds(x,1000,5000,d)||
 !H::add(d.lo,{1,1},l)||!H::add(d.hi,{1,1},u)||
 !H::mul(l,{1,2},l)||!H::mul(u,{1,2},u)||
 !H::sqrt_bounds(l,1000,3000,bl)||!H::sqrt_bounds(u,1000,3000,bu))return false;
 t.beta_over_k0={bl.lo,bu.hi};
 if(!H::scale(t.beta_over_k0,{2,1},two_b)||!H::exact(tangent,q)||
 !quotient(q,two_b,t.alpha_over_k0)||!inverse(t.beta_over_k0,t.phase_v_over_v0)||
 !quotient(t.beta_over_k0,d,t.eta_real_over_eta0)||!quotient(t.alpha_over_k0,d,t.eta_imag_over_eta0))return false;
 out=t;return true;
}
// Exact vacuum frequency coordinate; not R06 carrier admission or material dispersion.
constexpr bool vacuum_hz(U wavelength_nm,Q& out) noexcept {
 return wavelength_nm&&wavelength_nm<=1000000000000ULL&&H::make(299792458000000000ULL,wavelength_nm,out);
}
// Pressure absorption coefficient supplied in Np/m, not inferred from medium label.
constexpr bool acoustic_power(Q alpha,Q length,INTERVAL& out) noexcept {
 Q x{};return H::mul(alpha,length,x)&&H::mul(x,{2,1},x)&&H::exp_negative_bounds(x,out);
}
// Oblique lossless fluid boundary: caller supplies exact cosines and speeds;
// check Snell via squared sine identity before pressure/power partition.
constexpr bool acoustic_oblique(Q z1,Q z2,Q v1,Q v2,Q c1,Q c2,H::BOUNDARY::NORMAL& out) noexcept {
 if(!H::valid(c1)||!H::valid(c2)||!c1.n||!c2.n||H::cmp(c1,{1,1})>0||H::cmp(c2,{1,1})>0||
 !H::valid(v1)||!H::valid(v2)||!v1.n||!v2.n)return false;
 Q a{},b{},x{},y{},e1{},e2{};
 if(!H::square(c1,a)||!H::square(c2,b)||!H::sub({1,1},a,a)||!H::sub({1,1},b,b)||
 !H::square(v1,x)||!H::square(v2,y)||!H::mul(a,y,a)||!H::mul(b,x,b)||!H::same(a,b)||
 !H::div(z1,c1,e1)||!H::div(z2,c2,e2))return false;
 return H::BOUNDARY::normal({H::BOUNDARY::FAMILY::ACOUSTIC,e1},{H::BOUNDARY::FAMILY::ACOUSTIC,e2},out);
}
// Shared material registry check across bounded paths; explicit type/revision, not identity merge.
constexpr bool registry(const I::PATH* paths,unsigned count) noexcept {
 if(!paths||!count||count>8)return false;
 for(unsigned i=0;i<count;++i){
  if(!paths[i].id||!paths[i].count||paths[i].count>I::CAP)return false;
  for(unsigned j=0;j<i;++j)if(paths[j].id==paths[i].id)return false;
  for(unsigned a=0;a<paths[i].count;++a){
   const auto& x=paths[i].segment[a];
   if(x.kind==I::KIND::LOSSLESS_EM){if(!H::EM::valid(x.em)||!I::empty(x.acoustic))return false;}
   else if(x.kind==I::KIND::ACOUSTIC){if(!H::ACOUSTICS::valid(x.acoustic)||!I::empty(x.em))return false;}
   else if(x.kind!=I::KIND::VACUUM_EM||!I::empty(x.em)||!I::empty(x.acoustic))return false;
   for(unsigned j=0;j<=i;++j)for(unsigned b=0;b<(j==i?a:paths[j].count);++b)
    if(!O::same_material(x,paths[j].segment[b]))return false;
  }
 }
 return true;
}
// Independently supplied exact observation coordinate in sample periods, not inferred from rounded RX.
constexpr bool arrival(Q exact_sample,U rounded,U open,U close,INTERVAL prediction) noexcept {
 if(!H::valid(exact_sample)||!H::valid(prediction)||open>=close||rounded<open||rounded>=close||
 H::cmp(exact_sample,{open,1})<0||H::cmp(exact_sample,{close,1})>=0||
 H::cmp(exact_sample,prediction.lo)<0||H::cmp(exact_sample,prediction.hi)>0)return false;
 const U floor=exact_sample.n/exact_sample.d,rem=exact_sample.n%exact_sample.d;
 const U complement=exact_sample.d-rem;
 const bool up=rem>complement||(rem==complement&&!(floor&1));
 return (!up||floor<H::MAX)&&rounded==floor+U(up);
}
constexpr bool fixture() noexcept {
 EM e{};Q f{};INTERVAL p{};H::BOUNDARY::NORMAL b{};
 if(!conductive({0,1},e)||!H::same(e.beta_over_k0,{{1,1},{1,1}})||
 !H::same(e.alpha_over_k0,{{0,1},{0,1}})||!H::same(e.eta_real_over_eta0,{{1,1},{1,1}})||
 !vacuum_hz(1550,f)||!H::same(f,{5995849160000000ULL,31})||
 !acoustic_power({1,4},{1,1},p)||!H::same(p,{{1,2},{2,3}})||
 !acoustic_oblique({1,1},{3,1},{1,1},{1,1},{4,5},{4,5},b)||
 !H::same(b.transmission_power,{3,4}))return false;
 return arrival({21,2},11,0,12,{{10,1},{11,1}})&&
 !arrival({23,2},12,0,12,{{11,1},{12,1}})&&
 !acoustic_oblique({1,1},{3,1},{1,1},{1,1},{4,5},{3,5},b);
}
static_assert(fixture());
} // GLONASS::BIOFIZZ::FLEC_R08::PHYSICS
