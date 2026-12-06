// SPDX-License-Identifier: 0BSD
#pragma once
#include "TALIS.hpp"
namespace SWE::LEGAL::COPYRIGHT {
inline constexpr char SERIALIZED[]="COPYRIGHT/9:9:9:9:9|STATUTE>INTERPRETATION>PROVENANCE>DISCOVERY>ABSTRACT_OPINION";
inline constexpr unsigned SECTIONS[]{101,102,103,106,107,201,204,411,501};
inline constexpr const char* INTERPRETATION[]{
"https://www.copyright.gov/register/tx-games.html",
"https://www.copyright.gov/what-is-copyright/",
"https://www.copyright.gov/circs/circ61.pdf",
"https://www.copyright.gov/circs/circ14.pdf",
"https://www.copyright.gov/circs/circ33.pdf",
"https://www.copyright.gov/help/faq/faq-fairuse.html",
"https://www.govinfo.gov/app/details/USCOURTS-njd-3_09-cv-06115/USCOURTS-njd-3_09-cv-06115-0",
"https://www.americanbar.org/groups/intellectual_property_law/resources/landslide/archive/why-videogame-rules-are-not-expression-protected-copyright-law/",
"https://www.uspto.gov/trademarks/basics/trademark-patent-copyright"
};
inline constexpr const char* PROVENANCE[]{"SOURCE_IDENTITY","AUTHORSHIP","OWNERSHIP","PUBLICATION_DATE","LICENSE","PERMISSIONS","ATTRIBUTION","DEPENDENCIES","INDEPENDENT_CREATION"};
inline constexpr const char* DISCOVERY[]{"EXISTING_GENRE","HISTORICAL_PRECEDENT","FUNCTIONAL_SIMILARITY","EXPRESSIVE_SIMILARITY","ALTERNATIVE_DESIGN","PATENT_SEARCH","TRADEMARK_SEARCH","CONTRADICTORY_EVIDENCE","INDEPENDENT_REVIEW"};
// Proposed engineering opinions, not law.
inline constexpr const char* ABSTRACT_OPINION[]{"SEARCH_COUNTEREXAMPLES","FAMILIAR_IDEA_CAN_HAVE_ORIGINAL_EXPRESSION","DOCUMENT_INSPIRATION","DO_NOT_DISGUISE_COPYING","SEPARATE_FUNCTION_AND_EXPRESSION","ATTRIBUTION_NOT_PERMISSION","INVESTIGATE_UNKNOWN_RIGHTS","RETAIN_NEGATIVE_EVIDENCE","INDEPENDENT_REVIEW_REQUIRED"};
namespace MCQ9 {
inline constexpr bool KEY[]{false,true,false,false,false,true,true,false,false};
inline constexpr const char* QUESTION[]{"IDEA_PROTECTED_ITSELF","ORIGINAL_ART_PROTECTABLE","INDEPENDENT_CODE_ALWAYS_CLEARS_ALL_RIGHTS","PUBLIC_ACCESS_GRANTS_REDISTRIBUTION","ATTRIBUTION_REPLACES_LICENSE","TITLE_MAY_RAISE_TRADEMARK","PATENT_MAY_AFFECT_MECHANIC","SIMILAR_GAME_PROHIBITS_INNOVATION","NO_SEARCH_HIT_PROVES_NOVELTY"};
constexpr unsigned SCORE(const bool (&a)[9]) noexcept {
 unsigned n=0;for(unsigned i=0;i<9;++i)if(a[i]==KEY[i])++n;return n;
}
inline constexpr bool SELF_ANSWER[]{false,true,false,false,false,true,true,false,false};
static_assert(SCORE(SELF_ANSWER)==9);
}
struct PRECEDENT { const char* name; const char* url; const char* documented_overlap; };
inline constexpr PRECEDENT GAMES[]{
{"ECO","https://store.steampowered.com/app/382310/ECO/","SKILLS_ECONOMY_COLLABORATION"},
{"BITCRAFT_ONLINE","https://store.steampowered.com/app/3454650","PROGRESSION_TOWNS_TRADE"},
{"ALBION_ONLINE","https://store.steampowered.com/app/761890/Albion_Online/","SANDBOX_RPG_PLAYER_ECONOMY"},
{"EVE_ONLINE","https://www.eveonline.com/","PERSISTENT_SANDBOX_PLAYER_ECONOMY"},
{"YMIR","https://store.steampowered.com/app/378360/Ymir/","PERSISTENT_STRATEGY_CITY_BUILDING"},
{"NATURAL_SELECTION_2","https://store.steampowered.com/app/4920","GAME_GENRE_HYBRID"},
{"FOXHOLE","https://store.steampowered.com/app/505460/foxhole/","PERSISTENT_MULTIPLAYER_GENRE_HYBRID"}
};
inline constexpr char STATUTE_SOURCE[]="https://www.govinfo.gov/content/pkg/USCODE-2023-title17/html/USCODE-2023-title17.htm";
inline constexpr char LICENSE_SOURCE[]="https://spdx.org/licenses/0BSD";
static_assert(sizeof(SECTIONS)/sizeof(SECTIONS[0])==9);
static_assert(sizeof(INTERPRETATION)/sizeof(INTERPRETATION[0])==9);
static_assert(sizeof(PROVENANCE)/sizeof(PROVENANCE[0])==9);
static_assert(sizeof(DISCOVERY)/sizeof(DISCOVERY[0])==9);
static_assert(sizeof(ABSTRACT_OPINION)/sizeof(ABSTRACT_OPINION[0])==9);
inline constexpr bool GENRE_PRECEDENTS_FOUND=true;
inline constexpr bool EXACT_DESIGN_NOVELTY_ESTABLISHED=false;
inline constexpr bool PATENT_TRADEMARK_CLEARANCE_COMPLETE=false;
inline constexpr bool SELF_TEST_IS_INDEPENDENT=false;
inline constexpr bool LEGAL_RELEASE_AUTHORIZED=false;
}
