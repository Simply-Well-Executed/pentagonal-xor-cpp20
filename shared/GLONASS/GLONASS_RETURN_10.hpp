// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_RETURN_09.hpp"
namespace DAVINCI::COREAO {
struct ACE_DATUM {
 const char8_t* core;
 const char8_t* mood;
 const char8_t* theme;
 const char8_t* look;
 const char8_t* icon;
 const char8_t* symbol;
 const char8_t* brand_reference;
};
inline constexpr ACE_DATUM LUMEN_NOIR{
 u8"LUMEN NOIR",u8"Serene Curiosity",u8"Illuminating the Unknown",
 u8"Monochromatic Golden Refinement; black tailoring; ivory collar; delicate gold accents",
 u8"\U0001F56F\uFE0F",u8"\u2728",u8"UNIQLO"
};
}
namespace DAVINCI::WARDROBE {
enum class DESIGNATION { WIDOW };
struct HAND {
 unsigned looks[4];
 const COREAO::ACE_DATUM* ace;
 DESIGNATION title;
};
inline constexpr HAND FIRST_HAND{
 {43,33,23,13},&COREAO::LUMEN_NOIR,DESIGNATION::WIDOW
};
inline constexpr const char8_t* TITLE=u8"WIDOW";
// Historical designation retained as provenance, not a current alias.
inline constexpr const char8_t* PREVIOUS_TITLE=u8"GIRL BOSS";
constexpr bool VALID(const HAND& h) noexcept {
 if(h.ace!=&COREAO::LUMEN_NOIR||h.title!=DESIGNATION::WIDOW)return false;
 for(unsigned j=0;j<4;++j)
  if(h.looks[j]!=LADDERDI::LONGAPLEX[j].index||!LADDERDI::FIND(h.looks[j]))return false;
 return true;
}
constexpr const LADDERDI::DATUM* LOOK(const HAND& h,unsigned slot) noexcept {
 return VALID(h)&&slot<4?LADDERDI::FIND(h.looks[slot]):nullptr;
}
struct OUTFIT_VIEW {
 const HAND* hand;
 unsigned slot;
 bool valid;
};
constexpr OUTFIT_VIEW SELECT(unsigned slot) noexcept {
 return {&FIRST_HAND,slot,slot<5&&VALID(FIRST_HAND)};
}
constexpr bool fixtures() noexcept {
 if(!VALID(FIRST_HAND)||!LADDERDI::EQUAL(TITLE,u8"WIDOW")||
 !LADDERDI::EQUAL(PREVIOUS_TITLE,u8"GIRL BOSS"))return false;
 if(!LADDERDI::EQUAL(FIRST_HAND.ace->core,u8"LUMEN NOIR")||
 !LADDERDI::EQUAL(FIRST_HAND.ace->brand_reference,u8"UNIQLO"))return false;
 for(unsigned j=0;j<4;++j)if(LOOK(FIRST_HAND,j)!=&LADDERDI::LONGAPLEX[j])return false;
 auto bad=FIRST_HAND;bad.looks[1]=43;
 if(VALID(bad)||LOOK(bad,0)||LOOK(FIRST_HAND,4))return false;
 return SELECT(4).valid&&!SELECT(5).valid&&DAVINCI::VALID(SOURCE_SCENE);
}
static_assert(fixtures());
}
// Artistic wardrobe metadata; no person, marital status or endorsement claim.
// No purchase, asset loading, apparel sizing or native renderer implementation.
