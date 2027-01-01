/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "BIOFIZZ_FLEC_R06_MATH.hpp"
// Homogeneous, linear, isotropic passive medium model, not a field solver.
namespace GLONASS::BIOFIZZ::FLEC_R06::EM {
struct MATERIAL {U id{},revision{},epsilon_pf_m{},mu_nh_m{},sigma_ns_m{};};
constexpr bool valid(MATERIAL m) noexcept {
 return m.id&&m.revision&&m.epsilon_pf_m&&m.epsilon_pf_m<=1000000&&
 m.mu_nh_m&&m.mu_nh_m<=1000000&&m.sigma_ns_m<=1000000000&&
 m.epsilon_pf_m*m.mu_nh_m>=11127;
}
struct LOSSLESS {INTERVAL velocity_m_s{},impedance_ohm{},wavelength_m{};};
constexpr bool lossless(MATERIAL m,U hz,LOSSLESS& out) noexcept {
 if(!valid(m)||m.sigma_ns_m||!hz||hz>1000000000)return false;
 Q v2{},z2{};INTERVAL km{};LOSSLESS t{};
 if(!make(1000000000000000ULL,m.epsilon_pf_m*m.mu_nh_m,v2)||
 !sqrt_bounds(v2,1000,300000000,km)||!scale(km,{1000,1},t.velocity_m_s)||
 !make(1000*m.mu_nh_m,m.epsilon_pf_m,z2)||
 !sqrt_bounds(z2,1000,100000000,t.impedance_ohm)||
 !scale(t.velocity_m_s,{1,hz},t.wavelength_m))return false;
 out=t;return true;
}
constexpr bool vacuum(U hz,INTERVAL& velocity,INTERVAL& wavelength) noexcept {
 Q w{};if(!hz||hz>1000000000||!make(299792458,hz,w))return false;
 velocity={{299792458,1},{299792458,1}};wavelength={w,w};return true;
}
struct LOSS {INTERVAL tangent{},alpha_np_m{},power_fraction{};};
// Exact inequalities: alpha <= sigma/2*sqrt(mu/epsilon).
// Conductive phase velocity/complex impedance are NOT computed here.
constexpr bool loss(MATERIAL m,U hz,Q length_m,LOSS& out) noexcept {
 if(!valid(m)||!hz||hz>1000000000||!FLEC_R06::valid(length_m)||cmp(length_m,{1000000,1})>0)return false;
 Q k{},z2{},s{},depth{};INTERVAL z{},e{};LOSS t{};
 if(!make(1000*m.sigma_ns_m,2*hz*m.epsilon_pf_m,k)||
 !div(k,{3141593,1000000},t.tangent.lo)||!div(k,{392699,125000},t.tangent.hi)||
 !make(1000*m.mu_nh_m,m.epsilon_pf_m,z2)||!sqrt_bounds(z2,1000,100000000,z)||
 !make(m.sigma_ns_m,2000000000,s)||!mul(s,z.hi,t.alpha_np_m.hi)||
 !mul(t.alpha_np_m.hi,length_m,depth)||!mul(depth,{2,1},depth)||
 !exp_negative_bounds(depth,e))return false;
 t.power_fraction={e.lo,{1,1}};out=t;return true;
}
// For a separately established exact field attenuation coefficient.
constexpr bool power_from_alpha(Q alpha,Q length_m,INTERVAL& out) noexcept {
 Q x{};return mul(alpha,length_m,x)&&mul(x,{2,1},x)&&exp_negative_bounds(x,out);
}
constexpr bool fixture() noexcept {
 const MATERIAL m{1,1,1000,100,0};LOSSLESS l{};LOSS s{};
 if(!lossless(m,1000000,l)||!same(l.velocity_m_s,{{100000000,1},{100000000,1}})||
 !same(l.impedance_ohm,{{10,1},{10,1}})||!same(l.wavelength_m,{{100,1},{100,1}})||
 !loss(m,1000000,{1,1},s)||!same(s.power_fraction,{{1,1},{1,1}}))return false;
 auto c=m;c.sigma_ns_m=1000000000;
 return !lossless(c,1000000,l)&&loss(c,1000000,{1,100},s)&&
 same(s.alpha_np_m,{{0,1},{5,1}})&&same(s.power_fraction,{{9,10},{1,1}});
}
static_assert(fixture());
}
