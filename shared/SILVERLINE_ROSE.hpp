// SPDX-License-Identifier: 0BSD
#pragma once
namespace GLONASS::SILVERLINE::ROSE {
using U=unsigned long long;
// Technical routing coordinates only; no authority over people.
// CENTRAL_EXECUTIVE is terminal, not a parent of another executive.
enum class LEVEL {AREA,CENTRAL_EXECUTIVE};
struct AREA {U id{},executive{},extent{};};
template<unsigned N> struct TOPOLOGY {
 static_assert(N>0&&N<=4096);
 U executive{};
 AREA areas[N]{};
};
template<unsigned N> constexpr bool extent(const TOPOLOGY<N>& t,U& out) noexcept {
 if(!t.executive)return false;
 U total=0;
 for(unsigned j=0;j<N;++j){
  const auto& a=t.areas[j];
  if(!a.id||a.id==t.executive||a.executive!=t.executive||
     a.extent>~U(0)-total)return false;
  for(unsigned k=0;k<j;++k)if(t.areas[k].id==a.id)return false;
  total+=a.extent;
 }
 out=total;return true;
}
template<unsigned N> constexpr bool route(const TOPOLOGY<N>& t,U area,U& executive) noexcept {
 U total=0;if(!extent(t,total))return false;
 for(const auto& a:t.areas)if(a.id==area){executive=t.executive;return true;}
 return false;
}
inline constexpr bool RELEASE_HOLD=true;
}
