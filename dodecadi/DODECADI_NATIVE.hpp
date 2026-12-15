// SPDX-License-Identifier: 0BSD
#pragma once
// Historical source: dodecadi/DoDecaDi.pl, blob fa3745ec383b406c6c5c677bba5cf0763d9531ca.
// Source-derived mathematical migration; no foreign runtime invoked.
namespace SWE::DODECADI {
using U=unsigned;
constexpr bool shell(U value,U& out) noexcept {
 if(value>255)return false;
 out=0x96u^(0x69u^value);return true;
}
constexpr bool inverse(U value,U& out) noexcept {
 if(value>255)return false;
 out=0x69u^(0x96u^value);return true;
}
constexpr bool verify() noexcept {
 U count=0;
 for(U value=0;value<256;++value){
  U result{},restored{};
  if(!shell(value,result)||result!=(value^0xffu)||
     !inverse(result,restored)||restored!=value)return false;
  ++count;
 }
 if(count!=256)return false;
 U original{},mutated{};
 return shell(0xdbu,original)&&shell(0xdfu,mutated)&&
 original!=mutated&&(original|0x24u)==(mutated|0x24u);
}
static_assert(verify());
inline constexpr bool RELEASE_HOLD=true;
}
