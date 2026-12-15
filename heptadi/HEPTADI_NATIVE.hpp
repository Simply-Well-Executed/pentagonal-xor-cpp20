// SPDX-License-Identifier: 0BSD
#pragma once
// Source: heptadi/HeptaDiLua3L.lua, blob 1053f24c0af8f0c3dffe885552fa0c9b0615cbba.
// Historical source preserved; no foreign runtime used.
namespace SWE::HEPTADI {
using U=unsigned;
constexpr bool xor_byte(U left,U right,U& out) noexcept {
 if(left>255||right>255)return false;
 U value=0,place=1;
 while(left||right){
  const U a=left%2,b=right%2;
  if(a!=b)value+=place;
  left=(left-a)/2;right=(right-b)/2;place*=2;
 }
 out=value;return true;
}
constexpr bool forward(U source,U& out) noexcept {
 U inner{};return xor_byte(105,source,inner)&&xor_byte(150,inner,out);
}
constexpr bool reverse(U source,U& out) noexcept {
 U inner{};return xor_byte(150,source,inner)&&xor_byte(105,inner,out);
}
constexpr bool verify() noexcept {
 U laps=0;
 for(U byte=0;byte<=255;++byte){
  U nested{},restored{};
  if(!forward(byte,nested)||nested!=255-byte||
     !reverse(nested,restored)||restored!=byte)return false;
  ++laps;
 }
 U original{},mutated{};
 return forward(219,original)&&forward(223,mutated)&&
 original==36&&mutated==32&&laps==256;
}
static_assert(verify());
inline constexpr bool RELEASE_HOLD=true;
}
