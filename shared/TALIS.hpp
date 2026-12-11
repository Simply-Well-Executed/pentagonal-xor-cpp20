// SPDX-License-Identifier: 0BSD
#pragma once
#include "STAR_OF_ADVENTURE.hpp"
namespace SWE::TALIS {
namespace A=STAR_OF_ADVENTURE;
inline constexpr char SERIALIZED[]="TALIS/9:9:9:9|MOBA>ONLINE_RPG>RTS>DOOM>MARIO>TRIBES2";
inline constexpr char PROVENANCE[]="shared/STAR_OF_ADVENTURE.hpp|8df567f93021752ceebfe36b8033ae1b782e4318";
inline constexpr char NAMING_INSPIRATION[]="https://www.ea.com/amp/news/female-character-profiles-tali";
inline constexpr unsigned COUNT=6, AXES=4, WIDTH=9, TOTAL=216;
enum class AXIS : unsigned char { STRUCTURE, CONTEXT, INQUIRY, ASSURANCE };
struct DOMAIN_RECORD { const char* name; const char* topic[9]; const char* reference[3]; unsigned references; };
inline constexpr DOMAIN_RECORD DOMAINS[]{
{"MOBA",{"ROLE","PARTICIPATION","ACCESSIBILITY","COMMUNICATION","FEEDBACK","LEARNING","COOPERATION","INTERFACE","REVIEW"},{"https://www.leagueoflegends.com/en-us/how-to-play/","https://www.dota2.com/heroes"},2},
{"ONLINE_RPG",{"JOB","PROFESSION","BUILD","PARTY","QUEST","PROGRESSION","INVENTORY","SOCIAL_CONTEXT","CONTINUITY"},{"https://na.finalfantasyxiv.com/game_manual/pp/","https://wiki.guildwars.com/wiki/Profession","https://wiki.guildwars.com/wiki/Skill"},3},
{"RTS",{"RESOURCE","CAPACITY","QUEUE","PRODUCTION","DEPENDENCY","ALLOCATION","SCHEDULE","ACCOUNTING","REVIEW"},{"https://guide.coreprime.net/en/ta/overview/economy/","https://classic.battle.net/war3/basics/economy.shtml"},2},
{"DOOM",{"GEOMETRY","PALETTE","TEXTURE","FRAME","DISPLAY","ASSET","MEMORY","AUDIO","PLATFORM"},{"https://github.com/id-Software/DOOM/blob/master/README.TXT","https://fabiensanglard.net/doomIphone/doomClassicRenderer.php"},2},
{"MARIO",{"VECTOR","MATRIX","MODEL","TEXTURE","FRAME","MODULE","INTERFACE","VERSION","COMPATIBILITY"},{"https://github.com/id-Software/Quake-2","https://fabiensanglard.net/quake2/index.php"},2},
{"TRIBES2",{"TERRAIN","MATERIAL","SCRIPT","OBJECT","EVENT","REPLICA","IDENTITY","VERSION","CONSISTENCY"},{"https://torque3d.org/engine/","https://torquegameengines.github.io/T3D-Documentation/content/documentation/Scripting/Overview/Introduction.html","https://modding.tribes2wiki.com/02-engine-model/"},3}
};
inline constexpr const char* QUESTIONS[4][]{"DEFINE","CONTEXTUALIZE","INVESTIGATE","VERIFY"};
// Each coordinate is a research question, not an independent publication.
// TALI is a project-local open endpoint. No assertion of physical contact.
struct TALI { unsigned vertex; unsigned gap; };
constexpr bool OPEN(TALI t) noexcept {return t.vertex<COUNT&&t.gap>0;}
struct COORDINATE {unsigned tali,axis,ordinal;};
struct RECORD {COORDINATE coordinate;const char* topic;const char* question;bool valid;};
constexpr unsigned ID(COORDINATE c) noexcept {
 return c.tali<COUNT&&c.axis<AXES&&c.ordinal<WIDTH?1+c.tali*36+c.axis*9+c.ordinal:0;
}
constexpr RECORD LOCATE(unsigned id) noexcept {
 if(!id||id>TOTAL)return {{},nullptr,nullptr,false};
 unsigned n=id-1;COORDINATE c{n/36,(n%36)/9,n%9};
 return {c,DOMAINS[c.tali].topic[c.ordinal],QUESTIONS[c.axis],true};
}
constexpr bool CHECK() noexcept {
 for(unsigned i=1;i<=TOTAL;++i){auto r=LOCATE(i);if(!r.valid||ID(r.coordinate)!=i||!r.topic||!r.question)return false;}
 return true;
}
static_assert(CHECK());
static_assert(OPEN({0,1})&&!OPEN({0,0})&&!OPEN({6,1}));
static_assert(ID({5,3,8})==216);
inline constexpr bool FAITH_IS_EMPIRICAL_PROOF=false;
inline constexpr bool GAP_IS_FAILURE=false;
inline constexpr bool SOURCE_QUALIFICATION_COMPLETE=false;
inline constexpr bool RELEASE_AUTHORIZED=false;
}
