// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_RETURN_11.hpp"
namespace DAVINCI::AEREATH {
using U=unsigned long long;
using I=long long;
enum class DIRECTION { NEGATIVE, POSITIVE };
struct INFINITI {
 DIRECTION direction=DIRECTION::POSITIVE;
 U magnitude{};
 U seed{};
};
struct COLOR { unsigned r,g,b; };
struct PALETTE { COLOR first,second; };
inline constexpr const char8_t* AESTHETICS[]{
 u8"Celestial garden",u8"Midnight metropolis",u8"Copper wilderness",
 u8"Frozen observatory",u8"Velvet ocean",u8"Lunar industrial",
 u8"Botanical noir",u8"Oceanic minimalism"
};
inline constexpr const char8_t* MOODS[]{
 u8"Wonder",u8"Electric",u8"Adventurous",u8"Contemplative",u8"Dreamlike",u8"Serene",u8"Playful"
};
inline constexpr const char8_t* THEMES[]{
 u8"Discovery",u8"Freedom",u8"Exploration",u8"Knowledge",u8"Infinity",u8"Continuity"
};
inline constexpr const char8_t* TONES[]{
 u8"Ethereal",u8"Neon",u8"Earthy",u8"Quiet",u8"Mysterious",u8"Luminous"
};
inline constexpr PALETTE PALETTES[]{
 {{164,184,121},{150,118,202}},{{118,185,187},{185,79,115}},
 {{216,146,104},{232,196,120}},{{113,140,201},{201,201,216}},
 {{121,92,176},{120,200,195}}
};
// Deterministic unsigned mixing; modulo 2^64 is intentional for artistic selection.
// Not a cryptographic random generator.
constexpr U MIX(U x) noexcept {
 x^=x>>30;x*=0xbf58476d1ce4e5b9ULL;
 x^=x>>27;x*=0x94d049bb133111ebULL;
 return x^(x>>31);
}
constexpr bool VALID(INFINITI p) noexcept {
 return p.direction==DIRECTION::POSITIVE||p.direction==DIRECTION::NEGATIVE;
}
struct SETTING {
 unsigned aesthetic,mood,theme,tone,palette;
};
constexpr SETTING SAMPLE(INFINITI p,U domain) noexcept {
 U x=MIX(p.seed^MIX(p.magnitude)^MIX(domain)^
 (p.direction==DIRECTION::NEGATIVE?0x8000000000000000ULL:0ULL));
 return {unsigned(MIX(x+1)%8),unsigned(MIX(x+2)%7),
 unsigned(MIX(x+3)%6),unsigned(MIX(x+4)%6),unsigned(MIX(x+5)%5)};
}
constexpr bool VALID(SETTING s) noexcept {
 return s.aesthetic<8&&s.mood<7&&s.theme<6&&s.tone<6&&s.palette<5;
}
constexpr bool SAME(SETTING a,SETTING b) noexcept {
 return a.aesthetic==b.aesthetic&&a.mood==b.mood&&a.theme==b.theme&&
 a.tone==b.tone&&a.palette==b.palette;
}
struct HANDS {
 INFINITI first,second;
};
struct ENVIRONMENT {
 INFINITI route;
 SETTING atmosphere;
 SETTING first,second;
 HANDS hands;
 const WARDROBE::HAND* history=&WARDROBE::FIRST_HAND;
 bool valid=false;
};
// Mold a new environment from parameters, never edit source scene or wardrobe.
constexpr ENVIRONMENT MOLD(INFINITI route,HANDS h) noexcept {
 if(!VALID(route)||!VALID(h.first)||!VALID(h.second))return {};
 return {route,SAMPLE(route,9),SAMPLE(h.first,11),SAMPLE(h.second,12),
 h,&WARDROBE::FIRST_HAND,true};
}
constexpr bool VALID(const ENVIRONMENT& e) noexcept {
 if(!e.valid||e.history!=&WARDROBE::FIRST_HAND||
 !VALID(e.route)||!VALID(e.hands.first)||!VALID(e.hands.second))return false;
 return SAME(e.atmosphere,SAMPLE(e.route,9))&&
 SAME(e.first,SAMPLE(e.hands.first,11))&&SAME(e.second,SAMPLE(e.hands.second,12));
}
struct WORLD {
 DAVINCI::SCENE_BINDING scene;
 ENVIRONMENT environment;
 bool valid=false;
};
constexpr WORLD BIND(DAVINCI::SCENE s,GLONASS::RETURN_08::ACTOR p,
 ENVIRONMENT e) noexcept {
 auto binding=DAVINCI::BIND(s,p);
 return {binding,e,binding.valid&&VALID(e)};
}
constexpr bool REMOLD(WORLD& w,INFINITI route,HANDS h) noexcept {
 if(!w.valid||!w.scene.valid||!DAVINCI::VALID(w.scene.metadata)||
 !VALID(w.environment))return false;
 auto e=MOLD(route,h);if(!VALID(e))return false;
 w.environment=e;return true;
}
constexpr bool fixtures() noexcept {
 constexpr INFINITI a{DIRECTION::NEGATIVE,11,123},b{DIRECTION::POSITIVE,10,456};
 constexpr HANDS h{a,b};
 auto e=MOLD(a,h);
 if(!VALID(e)||!SAME(e.first,MOLD(a,h).first))return false;
 auto w=BIND(SOURCE_SCENE,{},e);
 if(!w.valid||!w.scene.player.MOVE({{{1,2,3}},true}))return false;
 if(!REMOLD(w,b,h)||w.scene.player.POSITION.axis[2]!=3||
 w.scene.metadata.airgap!=43||w.environment.history!=&WARDROBE::FIRST_HAND)return false;
 auto changed=h;changed.second.seed=999;
 auto next=MOLD(a,changed);
 if(!SAME(next.first,e.first))return false;
 auto bad=e;bad.atmosphere.palette=99;
 if(VALID(bad)||BIND(SOURCE_SCENE,{},bad).valid)return false;
 auto invalid=a;invalid.direction=static_cast<DIRECTION>(9);
 return !REMOLD(w,invalid,h)&&VALID(w.environment)&&
 w.environment.route.seed==b.seed;
}
static_assert(fixtures());
}
// INFINITI denotes open exploration, not infinite machine storage.
// MOLD produces renderer-facing parameters, not mesh sculpting or rasterization.
