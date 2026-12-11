// SPDX-License-Identifier: 0BSD
#pragma once
#include "TOTUMKHAF.hpp"
#include "RULER.hpp"
namespace GLONASS::THAILON_ECG_VCG {
namespace T=::GLONASS::TOTUMKHAF;
namespace R=::SWE::physical_sciences::RULER;
using U=T::U;using I=long long;
inline constexpr unsigned BIOLOGY_AXIS=23,LEADS=8,COMPONENTS=3;
inline constexpr I INPUT_LIMIT=1000000000LL,COEFFICIENT_DENOMINATOR=1000;
inline constexpr char MATRIX_SOURCE[]="https://doi.org/10.3390/s19143072";
inline constexpr char MATRIX_REVISION[]="Sensors-2019-19-3072-Tables-1-2-R01";
enum class LEAD:unsigned { I_LEAD,II_LEAD,V1,V2,V3,V4,V5,V6 };
enum class METHOD:unsigned { KORS_REGRESSION,INVERSE_DOWER };
enum class STATUS { HOLD,EXACT,INVALID,CONTRADICTED };
inline constexpr int KORS[3][8]={{380,-70,-130,50,-10,140,60,540},
 {-70,930,60,-20,-50,60,-170,130},{110,-230,-430,-60,-140,-200,-110,310}};
inline constexpr int DOWER[3][8]={{156,-10,-172,-74,122,231,239,194},
 {-227,887,57,-19,-106,-22,41,48},{22,102,-229,-310,-246,-63,55,108}};
struct PROVENANCE {U recording{},device{},clock{},protocol{},calibration{},source_record{},preprocessing{},sample_index{},tick_ns{};};
constexpr bool valid(PROVENANCE p) noexcept {
 return p.recording&&p.device&&p.clock&&p.protocol&&p.calibration&&p.source_record&&p.preprocessing;
}
constexpr bool same(PROVENANCE a,PROVENANCE b) noexcept {
 return a.recording==b.recording&&a.device==b.device&&a.clock==b.clock&&a.protocol==b.protocol&&
 a.calibration==b.calibration&&a.source_record==b.source_record&&a.preprocessing==b.preprocessing&&
 a.sample_index==b.sample_index&&a.tick_ns==b.tick_ns;
}
struct CHANNEL {LEAD lead{};PROVENANCE provenance{};I microvolts{};bool present=false;bool artifact=false;};
struct ECG {PROVENANCE provenance{};CHANNEL channel[LEADS]{};};
struct VCG {METHOD method{};I nanovolts[3]{};};
struct RECEIPT {ECG original{};VCG kors{},dower{};T::ROUTE route{};T::D::NODE node{};STATUS state=STATUS::HOLD;};
constexpr STATUS validate(const ECG& e) noexcept {
 if(!valid(e.provenance))return STATUS::INVALID;
 for(unsigned i=0;i<LEADS;++i){const auto& c=e.channel[i];
  if(!c.present||c.artifact)return STATUS::HOLD;
  if(static_cast<unsigned>(c.lead)!=i||!same(c.provenance,e.provenance))return STATUS::CONTRADICTED;
  if(c.microvolts<-INPUT_LIMIT||c.microvolts>INPUT_LIMIT)return STATUS::INVALID;
 }
 return STATUS::EXACT;
}
constexpr STATUS transform(const ECG& e,METHOD method,VCG& out) noexcept {
 if(static_cast<unsigned>(method)>1)return STATUS::INVALID;
 auto s=validate(e);if(s!=STATUS::EXACT)return s;
 VCG v{};v.method=method;
 const auto& m=method==METHOD::KORS_REGRESSION?KORS:DOWER;
 // Integer microvolts times coefficient/1000 equals integer nanovolts.
 // Bound: 8*1000*1e9=8e12, safely within signed 64-bit.
 for(unsigned j=0;j<3;++j)for(unsigned i=0;i<8;++i)v.nanovolts[j]+=I(m[j][i])*e.channel[i].microvolts;
 out=v;return STATUS::EXACT;
}
constexpr R::VALUE voltage(I nanovolts,PROVENANCE p) noexcept {
 if(!valid(p)||nanovolts<-8000000000000LL||nanovolts>8000000000000LL)return {};
 return {REDUX::fraction(U(nanovolts<0?-nanovolts:nanovolts),1000000000ULL,nanovolts<0),
 R::UNIT::VOLT,{{2,1,-3,-1,0,0,0}},R::KIND::CALCULATED,p.source_record,p.protocol,0,p.calibration};
}
constexpr bool same(const ECG& a,const ECG& b) noexcept {
 if(!same(a.provenance,b.provenance))return false;
 for(unsigned i=0;i<8;++i){const auto& x=a.channel[i];const auto& y=b.channel[i];
 if(x.lead!=y.lead||!same(x.provenance,y.provenance)||x.microvolts!=y.microvolts||
 x.present!=y.present||x.artifact!=y.artifact)return false;}
 return true;
}
constexpr bool same(const VCG& a,const VCG& b) noexcept {
 return a.method==b.method&&a.nanovolts[0]==b.nanovolts[0]&&a.nanovolts[1]==b.nanovolts[1]&&a.nanovolts[2]==b.nanovolts[2];
}
constexpr STATUS build(const ECG& e,const T::D::REGISTRY& registry,const T::ROUTE& route,
 const T::RECEIPT& custody,const T::O::OMNI& n,const T::O::BOOLEANSTAR& gate,RECEIPT& out) noexcept {
 if(route.axis_id!=BIOLOGY_AXIS||route.protocol!=e.provenance.protocol)return STATUS::INVALID;
 T::ROUTE restored{};auto t=T::recover(custody,registry,route,n,gate,restored);
 if(t==T::STATUS::HOLD)return STATUS::HOLD;
 if(t!=T::STATUS::EXACT)return STATUS::CONTRADICTED;
 auto node=T::lookup(registry,route);if(!node)return STATUS::INVALID;
 RECEIPT r{};auto s=transform(e,METHOD::KORS_REGRESSION,r.kors);if(s!=STATUS::EXACT)return s;
 s=transform(e,METHOD::INVERSE_DOWER,r.dower);if(s!=STATUS::EXACT)return s;
 r.original=e;r.route=route;r.node=*node;r.state=STATUS::EXACT;out=r;return STATUS::EXACT;
}
// Recovery is source retention and recomputation, not inverse 3-to-8 reconstruction.
constexpr STATUS recover(const RECEIPT& w,const ECG& expected,const T::D::REGISTRY& registry,
 const T::ROUTE& route,const T::RECEIPT& custody,const T::O::OMNI& n,
 const T::O::BOOLEANSTAR& gate,ECG& out) noexcept {
 RECEIPT r{};auto s=build(expected,registry,route,custody,n,gate,r);if(s!=STATUS::EXACT)return s;
 if(w.state!=STATUS::EXACT||!same(w.original,expected)||!same(w.kors,r.kors)||!same(w.dower,r.dower)||
 !T::same(w.route,route)||!T::D::same(w.node,r.node))return STATUS::CONTRADICTED;
 out=w.original;return STATUS::EXACT;
}
static_assert(T::axis(BIOLOGY_AXIS).family==T::D::FAMILY::biology);
inline constexpr bool CLINICAL_QUALIFIED=false,RELEASE_AUTHORIZED=false;
}
