/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "BIOFIZZ_MATH_DYNAMIC_RAYCASINGS_R01.hpp"
namespace SWE::BIOFIZZ::MATH_PHOTOSYNTHESIS_R01 {
namespace R=MATH_DYNAMIC_RAYCASINGS_R01;using W=R::W;using U=R::U;
using Point=R::Point;
struct Perspective {Point origin{},toward{},delta{};W manhattan{},distance_squared{};bool direction_defined{};};
constexpr W abs_bounded(W v) noexcept{return v<0LL?-v:v;}
constexpr bool perspective(Point origin,Point toward,Perspective& out) noexcept {
 if(!R::valid(origin)||!R::valid(toward))return false;
 const Point d{toward.x-origin.x,toward.y-origin.y,toward.z-origin.z};
 const W norm=abs_bounded(d.x)+abs_bounded(d.y)+abs_bounded(d.z);
 out={origin,toward,d,norm,d.x*d.x+d.y*d.y+d.z*d.z,norm!=0LL};return true;
}
enum class Normal:U {pos_x=0ULL,neg_x=1ULL,pos_y=2ULL,neg_y=3ULL,pos_z=4ULL,neg_z=5ULL};
struct Resources {U light{},co2{},water{},absorption{};}; // normalized permille, not physical flux
struct Fraction {U n{},d{1ULL};};
struct Input {Point plant{},sun{};Normal normal{Normal::pos_z};U visible{},rays{};Resources resources{};U step_seconds{};};
struct Witness {Input source{};Perspective view{};Fraction incidence{},visibility{},available_light{},rate{},dose{};U light_permille{},rate_permille{};W light_residual{},rate_residual{};};
// Pure educational proxy: positive directional component / L1 distance,
// not a cosine or calibrated radiometric law. min(light, CO2, water).
constexpr U round_permille(Fraction f,W& residual) noexcept {
 const U n=f.n*1000ULL,r=n%f.d;U q=n/f.d;
 if(2ULL*r>f.d||(2ULL*r==f.d&&q%2ULL==0ULL))++q;
 residual=W(n)-W(q*f.d);return q;
}
constexpr bool evaluate(const Input& in,Witness& out) noexcept {
 if(U(in.normal)>5ULL||!in.rays||in.rays>R::MAX_PRINE||in.visible>in.rays||
 in.resources.light>1000ULL||in.resources.co2>1000ULL||in.resources.water>1000ULL||
 in.resources.absorption>1000ULL||in.step_seconds>30ULL)return false;
 Witness w{};w.source=in;
 if(!perspective(in.plant,in.sun,w.view)||!w.view.direction_defined)return false;
 const auto d=w.view.delta;
 const W v[6]={d.x,-d.x,d.y,-d.y,d.z,-d.z};
 const W facing=v[U(in.normal)];
 w.incidence={facing>0LL?U(facing):0ULL,U(w.view.manhattan)};
 w.visibility={in.visible,in.rays};
 w.available_light={w.incidence.n*in.visible*in.resources.light*in.resources.absorption,
 w.incidence.d*in.rays*1000000ULL};
 w.rate=w.available_light;
 const U limit=in.resources.co2<in.resources.water?in.resources.co2:in.resources.water;
 if(w.rate.n*1000ULL>limit*w.rate.d)w.rate={limit,1000ULL};
 w.dose={w.rate.n*in.step_seconds,w.rate.d};
 w.light_permille=round_permille(w.available_light,w.light_residual);
 w.rate_permille=round_permille(w.rate,w.rate_residual);
 out=w;return true;
}
inline constexpr bool CALIBRATED=false,ACOUSTIC_CAUSATION=false,NATIVE_QUALIFIED=false,RELEASE_HOLD=true;
}
