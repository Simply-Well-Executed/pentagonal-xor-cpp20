// SPDX-License-Identifier: 0BSD
#pragma once
#include "TOOTIFRUITIRUBIJEWELA.hpp"
// Additive economic projection: existing dynastic ORB9D remains unchanged.
// Nine pairs preserve eighteen scalar coordinates, not a compression claim.
namespace GLONASS::TOOTIFRUITI_ORB9D {
namespace J=::GLONASS::TOOTIFRUITIRUBIJEWELA;
namespace R=J::R;
using I=J::I;using U=J::U;
struct JEWELA {
 U id{},protocol{};
 J::RECORD chroma[9]{};
};
constexpr bool valid(const JEWELA& j) noexcept {
 if(!j.id||!j.protocol)return false;
 for(unsigned i=0;i<9;++i){
  if(!J::valid(j.chroma[i])||unsigned(j.chroma[i].chroma)!=i)return false;
  for(unsigned k=0;k<i;++k)if(j.chroma[k].id==j.chroma[i].id)return false;
 }
 return true;
}
// Numerators are projected into ORB; denominator, known mask, units,
// population, source, period and evidence remain in the source sidecars.
// Different units must never be added as an economic statistic.
struct PROJECTION {
 JEWELA first{},second{};
 R::ORB orb{};
 unsigned first_known{},second_known{};
 bool valid=false;
};
constexpr unsigned mask(const JEWELA& j) noexcept {
 unsigned m=0;for(unsigned i=0;i<9;++i)if(j.chroma[i].value.known)m|=1u<<i;
 return m;
}
constexpr PROJECTION project(const JEWELA& a,const JEWELA& b) noexcept {
 if(!valid(a)||!valid(b)||a.id==b.id||a.protocol!=b.protocol)return {};
 R::JEWEL x{};R::LONGA y{};
 for(unsigned i=0;i<9;++i){
  // Pair only like-unit channels; populations and periods may differ,
  // so arithmetic midpoint is structural, never a pooled estimate.
  if(a.chroma[i].unit!=b.chroma[i].unit)return {};
  x.axis[i]=a.chroma[i].value.n;y.axis[i]=b.chroma[i].value.n;
 }
 auto orb=R::MAKE_ORB(a.id,b.id,x,y);
 return {a,b,orb,mask(a),mask(b),R::VALID(orb)};
}
constexpr bool verify(const PROJECTION& p) noexcept {
 if(!p.valid||!valid(p.first)||!valid(p.second)||!R::VALID(p.orb)||
 p.first.protocol!=p.second.protocol||p.orb.jewel_id!=p.first.id||
 p.orb.longa_id!=p.second.id||p.first_known!=mask(p.first)||
 p.second_known!=mask(p.second))return false;
 auto h=R::UNFOLD(p.orb.prime);
 if(!h.valid)return false;
 for(unsigned i=0;i<9;++i)
  if(p.first.chroma[i].unit!=p.second.chroma[i].unit||
     h.jewel.axis[i]!=p.first.chroma[i].value.n||
     h.longa.axis[i]!=p.second.chroma[i].value.n)return false;
 return true;
}
constexpr bool recover(const PROJECTION& p,JEWELA& a,JEWELA& b) noexcept {
 if(&a==&b||!verify(p))return false;
 const auto first=p.first,second=p.second;
 a=first;b=second;return true;
}
// Structural roundtrip only. Sidecar provenance is not cryptographically
// authenticated; caller must reconcile with immutable source records.
inline constexpr bool RELEASE_HOLD=true;
}
