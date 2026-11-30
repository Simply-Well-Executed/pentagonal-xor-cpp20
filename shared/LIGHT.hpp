/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "APEX_CRYSTAL.hpp"
#include "eulers_jig_canonical.hpp"
// Circle authority supplied by the existing geometry bridge.
#ifndef SWE_U_CIRCLE_FIT_HPP
#error "Include canonical U circle fit before LIGHT"
#endif
namespace SWE::PHYSICS_LAB::NICER {
namespace U=swe::u_circle_fit;
namespace A=SWE::PHYSICS_LAB::ALONZ;
using u64=unsigned long long;
enum class STATUS {HOLD,PASS,FAIL};
struct FRAME {U::Point corner[4];};
constexpr bool FIT(const FRAME& f,U::CircleU c) noexcept {
 for(auto p:f.corner)if(!U::INSIDE(p,c))return false;
 return true;
}
struct UZUMAKI {
 unsigned degrees=96;
 enum class FACE {SOUTH};
 FACE face=FACE::SOUTH;
};
// Orientation is metadata until the coordinate transformation is specified.
struct RECEIPT {
 A::RIGGER rig;FRAME frame;U::CircleU circle;UZUMAKI orientation;
 bool containment;STATUS rotation;
};
constexpr RECEIPT NICER(const A::RIGGER& r,const FRAME& f,U::CircleU c) noexcept {
 RECEIPT out{r,f,c,{},false,STATUS::HOLD};
 if(!A::VERIFY(r)||!FIT(f,c))return out;
 for(auto p:r.world)if(!U::INSIDE({p.x,p.y},c))return out;
 out.containment=true;return out;
}
inline constexpr auto JIG_AREA=swe::eulers_jig::ONE_TRIANGLE_X1E17;
inline constexpr auto JIG_SCALE=swe::eulers_jig::SCALE_X1E17;
static_assert(JIG_AREA==2864498081537971875ULL);
struct PENTAGRAM {u64 LIGHT,PHOTON,SHADERS,BIGAMMA,SPOTLAMPING;};
constexpr u64 CASTING(PENTAGRAM p) noexcept {
 return p.LIGHT^p.PHOTON^p.SHADERS^p.BIGAMMA^p.SPOTLAMPING;
}
constexpr u64 PING_LIGHT(PENTAGRAM p,u64 cast) noexcept {
 return cast^p.PHOTON^p.SHADERS^p.BIGAMMA^p.SPOTLAMPING;
}
inline constexpr unsigned INPUT=5,OUTPUT=11,SHADOW=1,DIMENSIONS=OUTPUT+SHADOW;
inline constexpr const char* TOPOLOGY="1D==========12X";
struct X12 {u64 out[OUTPUT];u64 shadow;};
struct CAST_RECEIPT {PENTAGRAM source;u64 parity;STATUS expansion;};
constexpr CAST_RECEIPT CAST(PENTAGRAM p) noexcept {
 return {p,CASTING(p),STATUS::HOLD};
}
enum class STAGE {BiGamma,SPINDLE,UZUMAKI,SHADERS,PHOTON,CIRCLE};
struct LIGHT {
 RECEIPT geometry;A::BiGamma bigamma;A::SPOTLAMP spot;A::SHADERS shaders;
 CAST_RECEIPT casting;STAGE stage=STAGE::BiGamma;
 STATUS spindle=STATUS::HOLD,photon=STATUS::HOLD,circle_transform=STATUS::HOLD;
};
// Visual-only composition. No physical source, emitter or concentration mechanism.
static_assert(DIMENSIONS==12);
}
