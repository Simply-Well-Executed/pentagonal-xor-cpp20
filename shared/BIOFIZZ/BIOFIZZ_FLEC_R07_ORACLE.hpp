/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "BIOFIZZ_FLEC_R06_INTEGRATION.hpp"
#include "BIOFIZZ_FLEC_R06_HYDRO.hpp"
// P1 independent small-domain arithmetic oracle and additive R06 preflight.
namespace GLONASS::BIOFIZZ::FLEC_R07::ORACLE {
namespace H=FLEC_R06;namespace I=H::INTEGRATION;namespace A=FLEC_R05;
using H::U;using H::Q;using H::INTERVAL;
inline constexpr bool RELEASE_HOLD=true,NATIVE_QUALIFIED=false;
constexpr bool small(Q a) noexcept {return a.d&&a.n<=16&&a.d<=16;}
constexpr bool equal_small(Q actual,U n,U d) noexcept {
 // Bounded by caller-independent checks; cross products <= 2^40.
 return actual.d&&actual.n<=1048576&&actual.d<=1048576&&n<=1048576&&d&&d<=1048576&&
 actual.n*d==n*actual.d;
}
constexpr bool rational_case(Q a,Q b) noexcept {
 if(!small(a)||!small(b))return false;
 const U x=a.n*b.d,y=b.n*a.d;
 const int expected=x<y?-1:x>y?1:0;
 if(H::cmp(a,b)!=expected)return false;
 Q c{},e{},z{};
 if(!H::make(a.n,a.d,c)||!H::make(b.n,b.d,e)||
 !H::add(c,e,z)||!equal_small(z,x+y,a.d*b.d)||
 !H::mul(c,e,z)||!equal_small(z,a.n*b.n,a.d*b.d))return false;
 if(x>=y){if(!H::sub(c,e,z)||!equal_small(z,x-y,a.d*b.d))return false;}
 else if(H::sub(c,e,z))return false;
 if(b.n){if(!H::div(c,e,z)||!equal_small(z,a.n*b.d,a.d*b.n))return false;}
 else if(H::div(c,e,z))return false;
 return true;
}
constexpr bool root_case(unsigned n) noexcept {
 if(n>255)return false;
 // Independent exhaustive integer-grid search, not the binary search in R06.
 U k=0;while((k+1)*(k+1)<=U(n)*10000)++k;
 const U hi=k*k==U(n)*10000?k:k+1;
 INTERVAL z{};
 return H::sqrt_bounds({n,1},100,1600,z)&&equal_small(z.lo,k,100)&&equal_small(z.hi,hi,100);
}
enum :unsigned {MATERIAL_CONFLICT=1,ARRIVAL_OUTSIDE=2,UNSUPPORTED_CARRIER=4,UNRESOLVED_WINDOW=8};
constexpr bool same_material(const I::SEGMENT& a,const I::SEGMENT& b) noexcept {
 if(a.kind!=b.kind)return true; // typed namespaces, not aliasing.
 if(a.kind==I::KIND::LOSSLESS_EM&&a.em.id==b.em.id&&a.em.revision==b.em.revision)
  return a.em.epsilon_pf_m==b.em.epsilon_pf_m&&a.em.mu_nh_m==b.em.mu_nh_m&&a.em.sigma_ns_m==b.em.sigma_ns_m;
 if(a.kind==I::KIND::ACOUSTIC&&a.acoustic.id==b.acoustic.id&&a.acoustic.revision==b.acoustic.revision)
  return a.acoustic.density_g_m3==b.acoustic.density_g_m3&&a.acoustic.bulk_pa==b.acoustic.bulk_pa&&a.acoustic.medium==b.acoustic.medium;
 return true;
}
struct REVIEW {unsigned flags{};bool predicted{};I::PREDICTION model{};};
constexpr bool preflight(const A::GRAPH& g,const A::PLAN& p,const I::PATH& path,const I::OBSERVATION& o,REVIEW& out) noexcept {
 if(!A::valid(g)||!path.count||path.count>I::CAP||o.present>I::ALL)return false;
 unsigned ri=0;if(!A::route_index(g,path.route,ri))return false;
 const auto route=g.route[ri];REVIEW t{};
 for(unsigned i=0;i<path.count;++i)for(unsigned j=0;j<i;++j)
  if(!same_material(path.segment[i],path.segment[j]))t.flags|=MATERIAL_CONFLICT;
 // Check the nominal carrier independently of caller-supplied frequency.
 const U nominal=A::speed(route.medium)*1000000ULL,limit=route.medium==A::MEDIUM::VACUUM_EM?1000000000ULL:1000000ULL;
 if(H::cmp({nominal,route.wavelength_nm},{limit,1})>0||nominal%route.wavelength_nm||
    path.frequency_hz!=nominal/route.wavelength_nm||!path.frequency_hz)t.flags|=UNSUPPORTED_CARRIER;
 // Even when prediction is ambiguous, an observed rounded sample at close is outside.
 if((o.present&I::ARRIVAL_BIT)&&(o.arrival_sample<route.open||o.arrival_sample>=route.close||o.arrival_sample<p.launch))
  t.flags|=ARRIVAL_OUTSIDE;
 t.predicted=I::predict(A::MODE::GOLDEN,g,p,path,t.model);
 if(!t.predicted||t.model.window!=I::WINDOW::INSIDE)t.flags|=UNRESOLVED_WINDOW;
 out=t;return true;
}
// Fixed analytic expectations independent of R06's alternative algorithm outputs.
constexpr bool physical_oracles() noexcept {
 H::EM::LOSSLESS e{};H::ACOUSTICS::WAVE w{};H::BOUNDARY::NORMAL b{};H::HYDRO::TANK t{};
 return H::EM::lossless({1,1,1000,100,0},1000000,e)&&H::same(e.wavelength_m,{{100,1},{100,1}})&&
 H::ACOUSTICS::analyze({2,1,1000000,2250000000ULL,H::ACOUSTICS::MEDIUM::WATER},1000,{1500,1},w)&&
 H::same(w.intensity_w_m2,{{3,2},{3,2}})&&
 H::BOUNDARY::normal({H::BOUNDARY::FAMILY::EM,{1,1}},{H::BOUNDARY::FAMILY::EM,{3,1}},b)&&
 H::same(b.reflection_power,{1,4})&&H::same(b.transmission_power,{3,4})&&
 H::HYDRO::tank({40,1},t)&&H::same(t.volume_l,{800,1})&&H::same(t.solute_kg,{40,1})&&H::same(t.solute_out_kg,{56,1});
}
static_assert(rational_case({0,3},{2,5})&&rational_case({3,2},{2,3})&&root_case(2)&&root_case(0));
static_assert(physical_oracles());
} // GLONASS::BIOFIZZ::FLEC_R07::ORACLE
