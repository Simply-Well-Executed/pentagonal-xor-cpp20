// SPDX-License-Identifier: 0BSD
#pragma once
#include "STAR.hpp"
#include "STARS.hpp"
namespace SWE::STAR_STRATEGY {
enum class GENRE : unsigned char { MOBA, ONLINE_RPG, RTS };
struct PAIR { GENRE genre; const char* first; const char* second; const char* lesson; };
inline constexpr PAIR PAIRS[]{
 {GENRE::MOBA,"LEAGUE_OF_LEGENDS","DOTA_2","ROLE_COORDINATION"},
 {GENRE::ONLINE_RPG,"FINAL_FANTASY_XIV","GUILD_WARS_FACTIONS","PARTY_AND_BUILD_COORDINATION"},
 {GENRE::RTS,"TOTAL_ANNIHILATION","WARCRAFT_III_THE_FROZEN_THRONE","ABSTRACT_RESOURCE_AND_TASK_ALLOCATION"}
};
inline constexpr const char* SOURCES[]{
 "https://na.finalfantasyxiv.com/game_manual/pp/",
 "https://help.guildwars.com/hc/en-us/articles/360001792788-Guild-Wars-Game-Expansions",
 "https://wiki.guildwars.com/wiki/Profession",
 "https://store.steampowered.com/app/298030/Total_Annihilation/",
 "https://classic.battle.net/war3/basics/economy.shtml",
 "https://classic.battle.net/war3/basics/heroes.shtml"
};
inline constexpr char SERIALIZED[]="STAR_STRATEGY|MOBA>ONLINE_RPG>RTS";
inline constexpr char PROVENANCE[]="shared/STAR.hpp|8608900df84356b2f7a32e5cdfe7d106b2a293fd\nshared/STARS.hpp|20630c467fe8c91a8a2362563d3eda785c19fabb";
inline constexpr const char* TOPOLOGY[3][3]{
 {"ROLE","COORDINATION","FEEDBACK"},
 {"BUILD","PARTY","CONTINUITY"},
 {"RESOURCES","QUEUE","CAPACITY"}
};
static_assert(sizeof(PAIRS)/sizeof(PAIRS[0])==3);
static_assert(PAIRS[0].genre==GENRE::MOBA&&PAIRS[2].genre==GENRE::RTS);
inline constexpr bool EXACT_GAME_EQUIVALENCE=false;
inline constexpr bool GAME_ROLE_DEFINES_PERSON=false;
inline constexpr bool REAL_WORLD_COMBAT_MODEL=false;
inline constexpr bool GAME_TELEMETRY_INTEGRATED=false;
inline constexpr bool RELEASE_AUTHORIZED=false;
}
