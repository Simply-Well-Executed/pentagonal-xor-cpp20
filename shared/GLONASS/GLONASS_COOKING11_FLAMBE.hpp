/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "../AERODYNE_CONVERGENCE_239.hpp"
#include "GLONASS_COOKING11_KITCHEN.hpp"
namespace GLONASS::COOKING11::FLAMBE {
namespace A=::SWE::PHYSICS_LAB::AERODYNAMIX::THROWING;
namespace C=A::CONVERGENCE;
namespace K=::GLONASS::COOKING11::KITCHEN;
using U=unsigned long long;
inline constexpr bool RELEASE_HOLD=true;
// Abstract heat transfer and passive parcel transport; no combustion model.
// Integer joule accounting separate from binary64 SI motion.
struct INPUT {
 K::BINDING binding{};
 A::STATE initial{};
 A::ENVIRONMENT environment{};
 unsigned steps{};
 double dt{};
 double observed_x{},observed_y{},observed_z{},position_tolerance{};
 K::P::JEWELS heat{};
 K::WITNESS observation{};
 U observation_source{};
};
struct REPORT {A::STATE end{};double residual[3]{};K::STATUS status{K::STATUS::HOLD};};
constexpr REPORT TRANSPORT(const INPUT& x) noexcept {
 REPORT r{};
 if(!K::VALID(x.binding)||!K::P::balanced(x.heat)||
    !x.steps||x.steps>1000||!A::VALID(x.environment)||
    !(x.dt>0&&x.dt<=0.01)||
    !(x.position_tolerance>=0&&x.position_tolerance<=1)||
    !A::BOUNDED(x.observed_x,1000000)||
    !A::BOUNDED(x.observed_y,1000000)||
    !A::BOUNDED(x.observed_z,1000000)){
  r.status=K::STATUS::REJECTED;return r;
 }
 auto run=C::PROPAGATE(x.initial,x.environment,{},x.steps,x.dt);
 if(!run.valid){r.status=K::STATUS::REJECTED;return r;}
 r.end=run.end;
 if(x.observation==K::WITNESS::MISSING)return r;
 if(x.observation!=K::WITNESS::VERIFIED||!x.observation_source){
  r.status=K::STATUS::REJECTED;return r;
 }
 r.residual[0]=r.end.position.x-x.observed_x;
 r.residual[1]=r.end.position.y-x.observed_y;
 r.residual[2]=r.end.position.z-x.observed_z;
 for(double d:r.residual)if(C::ABS(d)>x.position_tolerance){
  r.status=K::STATUS::REJECTED;return r;
 }
 r.status=K::STATUS::PASS;return r;
}
constexpr bool FIXTURES() noexcept {
 INPUT x{};x.binding={1,1,1,1};x.initial.velocity={2,0,0};
 x.environment.gravity=0;x.environment.density=0;
 x.steps=100;x.dt=0.01;x.observed_x=2;x.position_tolerance=1e-9;
 x.heat={0,100,60,40};x.observation=K::WITNESS::VERIFIED;x.observation_source=1;
 if(TRANSPORT(x).status!=K::STATUS::PASS)return false;
 x.observation=K::WITNESS::MISSING;if(TRANSPORT(x).status!=K::STATUS::HOLD)return false;
 x.heat.end=61;if(TRANSPORT(x).status!=K::STATUS::REJECTED)return false;
 x.heat.end=60;x.observation=K::WITNESS::VERIFIED;x.observed_x=3;
 if(TRANSPORT(x).status!=K::STATUS::REJECTED)return false;
 x.observed_x=2;x.dt=0;if(TRANSPORT(x).status!=K::STATUS::REJECTED)return false;
 return true;
}
static_assert(FIXTURES());
}
