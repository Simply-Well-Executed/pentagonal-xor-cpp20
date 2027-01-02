// SPDX-License-Identifier: 0BSD
#pragma once
#include "../PLANTEDBIGPANGBANG.hpp"
namespace SWE::PHYSICS_LAB::GEOMTRY::LIGAR::GLONASS_MOSS {
namespace P=PLANTEDBIGPANGBANG;
inline constexpr R::COLOR DARK{6500,22000,8000},LIGHT{18000,43000,13000};
struct PATCH { U plant{}; Y::POINT anchor{}; unsigned shoots{}; bool valid=false; P::BREW bark{}; };
struct CARPET { PATCH patches[P::CAPACITY]{}; unsigned count{}; bool valid=false; };
// Fictional ground-cover growth, independent of plant genotype and real ecology.
constexpr CARPET SAMPLE(const P::FAMILY& family) noexcept {
 CARPET c{};if(!family.valid)return c;
 for(const auto& n:family.nodes){
  if(n.phase==P::PHASE::UNBORN||n.phase==P::PHASE::FALLING||n.phase==P::PHASE::EMPTY)continue;
  if(!n.id||!Y::VALID(n.anchor)||n.anchor.z!=0||n.growth.numerator>DURATION)return {};
  unsigned shoots=1+static_cast<unsigned>(8*n.growth.numerator/DURATION);
  c.patches[c.count++]={n.id,n.anchor,shoots,true,n.brew};
 }
 c.valid=true;return c;
}
constexpr FORM GEOMETRY(PATCH p) noexcept {
 FORM f{};if(!p.valid||!p.plant||p.shoots<1||p.shoots>9){f.valid=false;return f;}
 for(unsigned k=0;k<p.shoots;++k)
  ADD(f,{DIR[k][0]*3/100,DIR[k][1]*3/100,1},{2,2,1},k%2?LIGHT:DARK,MODE::MERIDIAN,k);
 return f;
}
// Independent numerical reference only, not a causal model or viability rule.
struct RATE { U numerator,denominator; };
inline constexpr RATE RARE_EVENT_REFERENCE{1,640};
constexpr bool FIXTURES() noexcept {
 auto a=SAMPLE(P::SAMPLE(0,0)),d=SAMPLE(P::SAMPLE(216,0));
 return a.valid&&a.count==4&&d.valid&&d.count==4&&
 d.patches[3].shoots==9&&GEOMETRY(d.patches[3]).count==9&&
 !SAMPLE(P::SAMPLE(0,SECOND)).valid&&RARE_EVENT_REFERENCE.denominator==640;
}
static_assert(FIXTURES());
}
