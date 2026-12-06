// SPDX-License-Identifier: 0BSD
#pragma once
#include "TALIS.hpp"
namespace SWE::INCLINATION {
using V=STAR_OF_ADVENTURE::VERTEX;
inline constexpr char SERIALIZED[]="INCLINATION/3:3:3|ROUTE>INTERSECTION>MISSING_EDGE|SYNTHESIS>HYPOTHESIS>INVENTION|INVERSE>DECOMPOSITION>DISCOVERY";
struct ROUTE { V from,to; };
inline constexpr ROUTE FORWARD[3]{{V::ONLINE_RPG,V::RTS},{V::ONLINE_RPG,V::TRIBES2},{V::TRIBES2,V::MOBA}};
constexpr ROUTE INVERSE(ROUTE r) noexcept {return {r.to,r.from};}
inline constexpr ROUTE REVERSE[3]{INVERSE(FORWARD[2]),INVERSE(FORWARD[1]),INVERSE(FORWARD[0])};
// Exact normalized projection, not physical closure of open TALIS.
// RPG=(0,0), RTS=(2,0), TRIBES2=(1,2), MOBA=(1,-1).
struct POINT { int x,y; };
struct TRIANGLE { POINT vertex[3]; };
inline constexpr POINT CROSSING{1,0};
inline constexpr TRIANGLE PROJECTED{{{0,0},CROSSING,{1,2}}};
constexpr int DOUBLE_AREA(TRIANGLE t) noexcept {
 // Bounded fixture only: no arbitrary coordinate arithmetic.
 for(auto p:t.vertex)if(p.x < -16||p.x>16||p.y < -16||p.y>16)return 0;
 auto a=t.vertex[0],b=t.vertex[1],c=t.vertex[2];
 return (b.x-a.x)*(c.y-a.y)-(b.y-a.y)*(c.x-a.x);
}
inline constexpr ROUTE CANDIDATE_CLOSURE{V::RTS,V::MOBA};
static_assert(DOUBLE_AREA(PROJECTED)==2);
static_assert(INVERSE(REVERSE[2]).from==FORWARD[0].from);
static_assert(INVERSE(REVERSE[2]).to==FORWARD[0].to);
inline constexpr bool ORIGINAL_ROUTES_FORM_GRAPH_TRIANGLE=false;
inline constexpr bool PROJECTED_CROSSING_IS_TALI=false;
inline constexpr bool CANDIDATE_CLOSURE_IS_FOUR_VERTEX_CYCLE=true;
inline constexpr bool INVERSE_RECOVERS_UNIQUE_INVENTION=false;
inline constexpr bool NOVELTY_ESTABLISHED=false;
inline constexpr bool RELEASE_AUTHORIZED=false;
}
