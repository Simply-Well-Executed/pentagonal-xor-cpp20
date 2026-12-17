// SPDX-License-Identifier: 0BSD
#pragma once
#include "CONCERTO_SOUP.hpp"
#include "TIMETHARVING.hpp"
namespace GLONASS::CONCERTO::GRAPHICS::STAR {
namespace K=::GLONASS::TIMETHARVING;
namespace B=K::B;
using WITNESS=K::WITNESS;
// Historical JAUNDIS spelling for exploratory flexibility only.
// Force maxim and CALCI reciprocal are defined in CONCERTO_JAUNDIS_CALCI.hpp.
// Exploratory quarter-loss model: retain 3/4 of previous flexibility
// per dimension step. Not a measured or universal physical law.
constexpr STATUS jaundis(unsigned dimension,const Q& radians,Q& out) noexcept {
 if(dimension<1||dimension>3||!R::accounting(radians)||radians.negative)return STATUS::REJECTED;
 Q q=radians,f{};if(R::make(false,3,4,f)!=R::STATE::EXACT)return STATUS::HOLD;
 for(unsigned i=1;i<dimension;++i)if(R::product(q,f,q)!=R::STATE::EXACT)return STATUS::HOLD;
 out=q;return STATUS::EXACT;
}
constexpr STATUS joint(unsigned dimension,const Q& radians,Q& out) noexcept {
 return jaundis(dimension,radians,out); // historical compatibility
}
// P1 SOUP, P2 OIF, P3 NTZ, P4 MUE, P5 REEL_TIME.
// Q1 independent fidelity evidence, Q2 independent provenance evidence.
// XY uses established P permutation; XX reverses the two Q coordinates
// in this local protocol only. Both are involutions; no gate changes meaning.
constexpr unsigned coordinate(unsigned i) noexcept {
 return i<5?K::coordinate(K::FOLD::XY,i):i==5?6:5;
}
constexpr void fold(const WITNESS(&in)[7],WITNESS(&out)[7]) noexcept {
 WITNESS temp[7]{};
 for(unsigned i=0;i<7;++i)temp[coordinate(i)]=in[i];
 for(unsigned i=0;i<7;++i)out[i]=temp[i];
}
struct REPORT {WITNESS canonical[7]{},folded[7]{};B::RESULT five{},seven{};};
constexpr REPORT qualify(const WITNESS(&in)[7]) noexcept {
 REPORT r{};for(unsigned i=0;i<7;++i)r.canonical[i]=in[i];
 fold(in,r.folded);r.five=K::combine(r.folded,5);r.seven=K::combine(r.folded,7);return r;
}
inline constexpr bool PHYSICAL_VALIDATED=false,RELEASE_HOLD=true;
}
