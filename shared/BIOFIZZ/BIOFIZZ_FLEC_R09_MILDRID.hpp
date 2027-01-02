/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "BIOFIZZ_FLEC_R09_PAULASPASTAR.hpp"
#include "BIOFIZZ_FLEC_R09_EQUSIQUE_V02.hpp"
// MILDRID / MADRID: proposed green-controlled KERNing coordinate, not acoustic proof.
namespace GLONASS::BIOFIZZ::FLEC_R09::MILDRID {
namespace A=FLEC_R09::PAULASPASTAR;namespace E=FLEC_R09::EQUSIQUE_V02;namespace H=A::H;
using A::U;
inline constexpr unsigned WEIGHT[3]={8,9,12},STEPS=1000,FULL=255;
inline constexpr bool RELEASE_HOLD=true,NATIVE_QUALIFIED=false;
constexpr bool select(const A::MODEL& input,A::MODEL& out) noexcept {
 if(!A::valid(input))return false;
 A::MODEL m=input;
 if(!E::select_confirmed(input.fusion,m.fusion))return false;
 for(unsigned i=0;i<3;++i)m.lane[i].weight=WEIGHT[i];
 if(!A::valid(m))return false;
 out=m;return true;
}
struct GRADIENT {
 A::POOL source{};unsigned step{};H::Q rgb[3]{},green_removed{},kern{};
};
constexpr bool gradient(const A::MODEL& m,unsigned step,GRADIENT& out) noexcept {
 if(step>STEPS||!E::confirmed(m.fusion))return false;
 for(unsigned i=0;i<3;++i)if(m.lane[i].weight!=WEIGHT[i])return false;
 GRADIENT g{};g.step=step;
 if(!A::hydromancy(m,g.source))return false;
 const U d=g.source.weight*STEPS;
 constexpr unsigned target[]={255,0,255};
 for(unsigned i=0;i<3;++i)
  if(!H::make(g.source.inventory[i]*(STEPS-step)+U(target[i])*g.source.weight*step,d,g.rgb[i]))return false;
 if(!H::sub(g.source.mean[1],g.rgb[1],g.green_removed)||
    !H::div(g.green_removed,{FULL,1},g.kern))return false;
 out=g;return true;
}
// Optional calibrated scale in sample periods supplied independently by caller.
// No default conversion, no scheduling or acoustic change implied.
constexpr bool kern_sample_periods(const A::MODEL& m,unsigned step,H::Q full_scale_periods,H::Q& out) noexcept {
 GRADIENT g{};H::Q t{};
 if(!H::valid(full_scale_periods)||!full_scale_periods.n||
    !gradient(m,step,g)||!H::mul(g.kern,full_scale_periods,t))return false;
 out=t;return true;
}
constexpr bool fixture() noexcept {
 const auto old=A::fixture_model();A::MODEL m{};GRADIENT g{};
 if(!select(old,m)||!gradient(m,0,g)||g.source.weight!=29||
    g.source.inventory[0]!=6051||g.source.inventory[1]!=3896||g.source.inventory[2]!=2486||
    !H::same(g.rgb[0],{6051,29})||!H::same(g.rgb[1],{3896,29})||
    !H::same(g.rgb[2],{2486,29})||!H::same(g.kern,{0,1}))return false;
 if(!gradient(m,500,g)||!H::same(g.kern,{1948,7395}))return false;
 if(!gradient(m,1000,g)||!H::same(g.rgb[0],{255,1})||!H::same(g.rgb[1],{0,1})||
    !H::same(g.rgb[2],{255,1})||!H::same(g.kern,{3896,7395}))return false;
 H::Q q{};
 if(!kern_sample_periods(m,1000,{7395,1},q)||!H::same(q,{3896,1}))return false;
 for(unsigned i=0;i<3;++i)
  if(old.lane[i].weight!=1||!A::same(old.lane[i].endpoint,m.lane[i].endpoint)||
     old.lane[i].identity!=m.lane[i].identity)return false;
 return !gradient(old,1000,g)&&!gradient(m,1001,g)&&!kern_sample_periods(m,1000,{0,1},q);
}
static_assert(sizeof(GRADIENT)<4096&&fixture());
} // GLONASS::BIOFIZZ::FLEC_R09::MILDRID
