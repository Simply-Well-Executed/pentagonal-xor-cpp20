// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_SYMBOL_SEQUENCE_R01.hpp"
// Display naming revision only. Frozen R01 region IDs and bindings remain authoritative.
namespace GLONASS::SYMBOL_DISPLAY {
namespace X=::GLONASS::SYMBOL_SEQUENCE;
inline constexpr bool RELEASE_HOLD=true,NATIVE_QUALIFIED=false;
inline constexpr unsigned NAMING_REVISION=2;
inline constexpr unsigned LINKING_CODE_POINT=X::LEAF_EIRK;
inline constexpr X::REGION LINKING_REGION=X::REGION::LEAF_EIRK_I;
inline constexpr char LINKING[]="LINKING";
enum class NAME_STATE { CURRENT, RETIRED, UNKNOWN };
struct NAME {const char* text{};NAME_STATE state{NAME_STATE::UNKNOWN};unsigned revision{};};
constexpr NAME current(X::REGION r) noexcept {
 switch(r){
 case X::REGION::D9_IV:return {"D9 / IV",NAME_STATE::CURRENT,2};
 case X::REGION::OCTOBER11_II:return {"OCTOBER 11 / II",NAME_STATE::CURRENT,2};
 case X::REGION::JUNGLE_II:return {"JUNGLE_ZONES / II",NAME_STATE::CURRENT,2};
 case LINKING_REGION:return {LINKING,NAME_STATE::CURRENT,2};
 case X::REGION::TERMINAL:return {"MARTYR / terminal witness",NAME_STATE::CURRENT,2};
 default:return {};
 }
}
// Explicit historical lookup only; never returned by current().
constexpr NAME historical_region_i(unsigned revision) noexcept {
 return revision==1?NAME{"LEAF_EIRK",NAME_STATE::RETIRED,1}:NAME{};
}
constexpr NAME display(X::SLOT slot) noexcept {
 if(!slot.id||slot.id>X::POSITIONS||!X::same(slot,X::SLOTS[slot.id-1]))return {};
 return current(slot.region);
}
constexpr bool equal_text(const char* a,const char* b) noexcept {
 if(!a||!b)return false;
 for(unsigned i=0;;++i){if(a[i]!=b[i])return false;if(!a[i])return true;}
}
constexpr bool fixtures() noexcept {
 if(LINKING_CODE_POINT!=0x0142||unsigned(LINKING_REGION)!=3)return false;
 for(unsigned i=0;i<X::POSITIONS;++i){
  auto n=display(X::SLOTS[i]);
  if(n.state!=NAME_STATE::CURRENT||n.revision!=NAMING_REVISION)return false;
  if(equal_text(n.text,LINKING)!=(i==9||i==10))return false;
 }
 auto old=historical_region_i(1);
 if(old.state!=NAME_STATE::RETIRED||!equal_text(old.text,"LEAF_EIRK"))return false;
 if(historical_region_i(2).state!=NAME_STATE::UNKNOWN)return false;
 auto altered=X::SLOTS[9];altered.offset=14;
 return display(altered).state==NAME_STATE::UNKNOWN&&
 current(static_cast<X::REGION>(99)).state==NAME_STATE::UNKNOWN&&X::literal(X::CANONICAL);
}
// Authored callable fixtures only; native qualification and naming clearance HOLD.
}
