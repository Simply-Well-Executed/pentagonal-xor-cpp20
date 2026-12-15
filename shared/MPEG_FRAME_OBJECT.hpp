// SPDX-License-Identifier: 0BSD
#pragma once
#include "MPEGd.hpp"
#include "PARTITION_OBJECT.hpp"
namespace GLONASS::MPEG_FRAME_OBJECT {
namespace D=::GLONASS::MPEGd;
namespace S=::SUNGMICALIFORNIA;
namespace P=::GLONASS::PARTITION::OBJECTS;
enum class PART:unsigned { MPEGp,MPEGi,MPEGb,MPEGd };
struct OBJECT {
 P::OBJECT<3> group{};
 D::OBJECTID drawing{};
 D::REFERENCE refs[3]{};
};
constexpr bool bind(const P::KEY key,const D::OBJECTID drawing,
 const D::REFERENCE (&refs)[3],OBJECT& out) noexcept {
 if(!D::valid(drawing))return false;
 const D::REEL_KIND kinds[]={D::REEL_KIND::MPEGp,D::REEL_KIND::MPEGi,D::REEL_KIND::MPEGb};
 for(unsigned i=0;i<3;++i)
  if(refs[i].kind!=kinds[i]||!refs[i].reel||!D::same(refs[i].object,drawing))return false;
 OBJECT o{};const P::U members[]={1,2,3,4},lengths[]={1,1,1,1};
 if(!P::group<3>(key,members,lengths,o.group))return false;
 o.drawing=drawing;for(unsigned i=0;i<3;++i)o.refs[i]=refs[i];
 out=o;return true;
}
// References share a drawing ID, not an asserted codec equivalence.
// Existing sparse composite and raster are independently verified.
// Caller supplies the expected frame binding; no new MPEG standard claimed.
template<unsigned N> constexpr S::STATUS inspect(const OBJECT& o,
 const D::SUPERSPOOL<N>& spool,D::OBJECTID expected_drawing,
 const S::MPEGc& composite,const S::J::RECORD& expected,
 const S::J::RECORD* left,const S::J::RECORD* right,const S::J::EVIDENCE& evidence) noexcept {
 if(!P::valid(o.group)||!D::same(o.drawing,expected_drawing))return S::STATUS::REJECTED;
 OBJECT canonical{};
 if(!bind(o.group.key,o.drawing,o.refs,canonical))return S::STATUS::REJECTED;
 for(unsigned i=0;i<4;++i)
  if(o.group.member[i]!=canonical.group.member[i]||
     o.group.map.part[i].begin!=canonical.group.map.part[i].begin||
     o.group.map.part[i].length!=canonical.group.map.part[i].length)return S::STATUS::REJECTED;
 if(!spool.resolve(expected_drawing))return S::STATUS::HOLD;
 return S::inspect(composite,expected,left,right,evidence);
}
inline constexpr bool RELEASE_HOLD=true;
}
