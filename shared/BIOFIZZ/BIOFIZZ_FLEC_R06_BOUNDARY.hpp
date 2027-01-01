/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "BIOFIZZ_FLEC_R06_MATH.hpp"
// Lossless, real, positive impedance interface. No arbitrary oblique Fresnel solver.
namespace GLONASS::BIOFIZZ::FLEC_R06::BOUNDARY {
enum class FAMILY:unsigned {EM,ACOUSTIC};
struct IMPEDANCE {FAMILY family{};Q value{};};
constexpr bool valid(IMPEDANCE x) noexcept {
 return unsigned(x.family)<=1&&FLEC_R06::valid(x.value)&&x.value.n;
}
struct NORMAL {SIGNED reflection_amplitude{};Q transmission_amplitude{},reflection_power{},transmission_power{};};
constexpr bool normal(IMPEDANCE a,IMPEDANCE b,NORMAL& out) noexcept {
 if(!valid(a)||!valid(b)||a.family!=b.family)return false;
 Q d{},twob{},ratio{},check{};NORMAL t{};
 if(!add(a.value,b.value,d)||!difference(b.value,a.value,t.reflection_amplitude)||
 !div(t.reflection_amplitude.magnitude,d,t.reflection_amplitude.magnitude)||
 !mul({2,1},b.value,twob)||!div(twob,d,t.transmission_amplitude)||
 !square(t.reflection_amplitude.magnitude,t.reflection_power)||
 !square(t.transmission_amplitude,ratio)||!div(a.value,b.value,check)||
 !mul(ratio,check,t.transmission_power)||
 !add(t.reflection_power,t.transmission_power,check)||!same(check,{1,1}))return false;
 out=t;return true;
}
enum class REFRACTION_KIND:unsigned {PROPAGATING,CRITICAL,NO_PROPAGATING_TRANSMISSION};
struct SPEED {FAMILY family{};Q m_s{};};
struct REFRACTION {SIGNED incident_sine{},reflected_sine{},required_sine{},transmitted_sine{};REFRACTION_KIND kind{};bool transmitted_real{};};
constexpr bool refract(SPEED a,SPEED b,SIGNED incidence,REFRACTION& out) noexcept {
 if(unsigned(a.family)>1||a.family!=b.family||!FLEC_R06::valid(a.m_s)||!FLEC_R06::valid(b.m_s)||
 !a.m_s.n||!b.m_s.n||!FLEC_R06::valid(incidence.magnitude)||
 cmp(incidence.magnitude,{1,1})>=0||(!incidence.magnitude.n&&incidence.negative))return false;
 REFRACTION t{};t.incident_sine=incidence;t.reflected_sine=incidence;t.required_sine.negative=incidence.negative;
 Q ratio{};if(!div(b.m_s,a.m_s,ratio)||!mul(incidence.magnitude,ratio,t.required_sine.magnitude))return false;
 const int c=cmp(t.required_sine.magnitude,{1,1});
 t.kind=c>0?REFRACTION_KIND::NO_PROPAGATING_TRANSMISSION:c==0?REFRACTION_KIND::CRITICAL:REFRACTION_KIND::PROPAGATING;
 t.transmitted_real=c<=0;if(t.transmitted_real)t.transmitted_sine=t.required_sine;
 out=t;return true;
}
constexpr bool fixture() noexcept {
 NORMAL n{};REFRACTION r{};
 const IMPEDANCE a{FAMILY::ACOUSTIC,{1,1}},b{FAMILY::ACOUSTIC,{3,1}};
 if(!normal(a,b,n)||n.reflection_amplitude.negative||!same(n.reflection_amplitude.magnitude,{1,2})||
 !same(n.transmission_amplitude,{3,2})||!same(n.reflection_power,{1,4})||!same(n.transmission_power,{3,4})||
 !normal(b,a,n)||!n.reflection_amplitude.negative||!same(n.transmission_amplitude,{1,2})||
 !same(n.transmission_power,{3,4}))return false;
 const SPEED slow{FAMILY::EM,{1,1}},fast{FAMILY::EM,{2,1}};
 return refract(slow,fast,{false,{1,4}},r)&&r.transmitted_real&&same(r.transmitted_sine.magnitude,{1,2})&&
 refract(slow,fast,{true,{1,2}},r)&&r.kind==REFRACTION_KIND::CRITICAL&&r.transmitted_sine.negative&&
 refract(slow,fast,{false,{3,4}},r)&&!r.transmitted_real&&r.kind==REFRACTION_KIND::NO_PROPAGATING_TRANSMISSION&&
 same(r.required_sine.magnitude,{3,2});
}
static_assert(fixture());
} // GLONASS::BIOFIZZ::FLEC_R06::BOUNDARY
