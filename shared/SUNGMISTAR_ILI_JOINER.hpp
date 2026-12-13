// SPDX-License-Identifier: 0BSD
#pragma once
#include "SUNGMISTAR.hpp"
#include "ILI_JOINER.hpp"
namespace PRINTEXAS::SUNGMISTAR::JOINER {
namespace J=::GLONASS::ILI_JOINER;
struct FOLD {J::U protocol{},permutation{};J::U lane[J::WIDTH]{};};
constexpr bool fold(const J::EVENT& e,FOLD& out) noexcept {
 J::WIRE w{};if(!J::encode(e,w))return false;
 FOLD f{};f.protocol=J::PROTOCOL;f.permutation=SUNGMISTAR::PROTOCOL;
 for(unsigned i=0;i<J::WIDTH;++i){
  unsigned j=0;if(!TAROMINT(i,J::WIDTH,j))return false;f.lane[j]=w.lane[i];
 }
 out=f;return true;
}
constexpr bool restore(const FOLD& f,const J::EVENT& original,J::EVENT& out) noexcept {
 if(f.protocol!=J::PROTOCOL||f.permutation!=SUNGMISTAR::PROTOCOL||!J::valid(original))return false;
 J::WIRE w{};for(unsigned j=0;j<J::WIDTH;++j){
  unsigned i=0;if(!AEROMINT(j,J::WIDTH,i))return false;w.lane[i]=f.lane[j];
 }
 J::EVENT e{};if(!J::decode(w,e)||!J::same(e,original))return false;
 out=e;return true;
}
inline constexpr bool RELEASE_HOLD=true;
}
