// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_PIPELINE_FEARMYID.hpp"
namespace GLONASS::PIPELINE::FEARYRAGON {
namespace F=::GLONASS::PIPELINE::FEARMYID;
using U=unsigned long long;
using D=unsigned int;
static_assert(sizeof(U)==8&&sizeof(D)==4);
enum class METHOD:unsigned { CORE=32,YIN=64,AIRGAP=69,YANG=96 };
struct WORD { D low{},middle{},high{}; };
constexpr bool SAME(WORD a,WORD b) noexcept {
 return a.low==b.low&&a.middle==b.middle&&a.high==b.high;
}
constexpr bool FITS(WORD w,METHOD m) noexcept {
 switch(m){
  case METHOD::CORE:return !w.middle&&!w.high;
  case METHOD::YIN:return !w.high;
  case METHOD::AIRGAP:return w.high<=31u;
  case METHOD::YANG:return true;
  default:return false;
 }
}
// 32 + 64 concatenates disjoint limbs, not numeric addition.
constexpr WORD FUSION(D core,U yin) noexcept {
 return {core,static_cast<D>(yin),static_cast<D>(yin>>32)};
}
constexpr void SPLIT(WORD w,D& core,U& yin) noexcept {
 core=w.low;yin=(U(w.high)<<32)|U(w.middle);
}
constexpr bool CONVERT(WORD w,METHOD from,METHOD to,WORD& out) noexcept {
 if(!FITS(w,from)||!FITS(w,to))return false;
 out=w;return true;
}
// Reversible 69-bit view of a 96-bit word retains the 27-bit remainder.
// AIRGAP is a named logical split; not a physical network isolation claim.
struct FOLD69 { WORD airgap{}; D remainder{}; };
constexpr FOLD69 FOLD(WORD w) noexcept {
 return {{w.low,w.middle,w.high&31u},w.high>>5};
}
constexpr bool UNFOLD(FOLD69 f,WORD& out) noexcept {
 if(!FITS(f.airgap,METHOD::AIRGAP)||f.remainder>0x07ffffffu)return false;
 out={f.airgap.low,f.airgap.middle,f.airgap.high|(f.remainder<<5)};return true;
}
namespace COREAO {
struct WITNESS { D core{}; U yin{}; WORD yang{}; FOLD69 airgap{}; };
struct REPORT { bool awaits_reconciliation=true; unsigned mismatches{}; };
constexpr WITNESS PREPARE(WORD source) noexcept {
 WITNESS w{};SPLIT(source,w.core,w.yin);w.yang=source;w.airgap=FOLD(source);return w;
}
constexpr REPORT INSPECT(WORD source,const WITNESS& w) noexcept {
 unsigned n=0;WORD restored{};
 if(!SAME(source,w.yang))++n;
 if(!SAME(source,FUSION(w.core,w.yin)))++n;
 if(!UNFOLD(w.airgap,restored)||!SAME(source,restored))++n;
 return {n!=0,n};
}
}
using POINT=F::POINT;
// FEARMYID tetrahedron remains canonical for four obligation vertices.
// Separate square pyramid view: four methods + derived FEARYRAGON apex.
inline constexpr METHOD METHODS[4]={METHOD::CORE,METHOD::YIN,METHOD::AIRGAP,METHOD::YANG};
inline constexpr POINT PYRAMID[5]={{-1,-1,0},{1,-1,0},{1,1,0},{-1,1,0},{0,0,1}};
constexpr int EDGE2(unsigned i,unsigned j) noexcept {
 if(i>=5||j>=5)return -1;
 auto a=PYRAMID[i],b=PYRAMID[j];
 int x=a.x-b.x,y=a.y-b.y,z=a.z-b.z;return x*x+y*y+z*z;
}
constexpr bool GEOMETRY() noexcept {
 if(!F::GEOMETRY())return false;
 for(unsigned i=0;i<4;++i)
  if(EDGE2(i,(i+1)%4)!=4||EDGE2(i,4)!=3)return false;
 return EDGE2(0,2)==8&&EDGE2(1,3)==8;
}
struct REPORT { COREAO::REPORT arithmetic{}; F::REPORT custody{}; bool awaits_admission=true; };
constexpr REPORT QUALIFY(WORD source,const COREAO::WITNESS& w,const F::T::FOOTBALL& f,
 const F::T::QUALIFICATION& q,const F::FUNSION& s) noexcept {
 auto a=COREAO::INSPECT(source,w);auto c=F::RECONCILE(f,q,s);
 return {a,c,a.awaits_reconciliation||c.state!=F::RESULT::THROW_ELIGIBLE};
}
// Structural qualification only; no new submission path or gate override.
static_assert(GEOMETRY());
static_assert(SAME(FUSION(0xffffffffu,~U(0)),{0xffffffffu,0xffffffffu,0xffffffffu}));
static_assert(FITS({0,0,31},METHOD::AIRGAP)&&!FITS({0,0,32},METHOD::AIRGAP));
static_assert(!COREAO::INSPECT({1,2,3},COREAO::PREPARE({1,2,3})).awaits_reconciliation);
}
