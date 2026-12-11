// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_SYMBOL_DISPLAY_R02.hpp"
#include "GLONASS_V_DAY_D_DAY.hpp"
namespace GLONASS::SYMBOL_DISPLAY_R03 {
namespace H=::GLONASS::SYMBOL_DISPLAY;
namespace X=H::X;
using H::NAME;using H::NAME_STATE;
inline constexpr unsigned NAMING_REVISION=3;
constexpr NAME current(X::REGION r) noexcept {
 auto n=H::current(r);
 if(n.state!=NAME_STATE::CURRENT)return n;
 n.revision=NAMING_REVISION;
 if(r==X::REGION::OCTOBER11_II)n.text=::GLONASS::V_DAY_D_DAY::CURRENT_NAME;
 return n;
}
constexpr NAME display(X::SLOT slot) noexcept {
 if(!slot.id||slot.id>X::POSITIONS||!X::same(slot,X::SLOTS[slot.id-1]))return {};
 return current(slot.region);
}
constexpr bool fixtures() noexcept {
 for(unsigned i=0;i<X::POSITIONS;++i){
  auto n=display(X::SLOTS[i]);
  if(n.state!=NAME_STATE::CURRENT||n.revision!=3)return false;
  if(H::equal_text(n.text,::GLONASS::V_DAY_D_DAY::CURRENT_NAME)!=(i>=3&&i<=5))return false;
 }
 return H::LINKING_CODE_POINT==0x0142;
}
static_assert(fixtures());
}
