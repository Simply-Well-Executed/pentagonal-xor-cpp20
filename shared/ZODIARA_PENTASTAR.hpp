// SPDX-License-Identifier: 0BSD
#pragma once
#include "ZODIARA.hpp"
namespace GLONASS::ZODIARA::PENTASTAR {
enum class STAR { QUIS,NEXUS,VERITAS,TEMPUS,LOCUS };
constexpr bool owns(STAR s,unsigned a) noexcept {
 switch(s){
 case STAR::QUIS:return a==0||a==5;
 case STAR::NEXUS:return a==1;
 case STAR::VERITAS:return a==2||a==6||a==7;
 case STAR::TEMPUS:return a==3||a==8||a==9;
 case STAR::LOCUS:return a==4||a==10;
 }
 return false;
}
// Predicate adapters return false for incorrect group or malformed input.
// UNKNOWN is a legitimate truth value, not an adapter failure.
constexpr bool apply(STAR s,const NODE& n,const S::ROW& r,TRUTH& out) noexcept {
 if(n.op!=P::OP::PREDICATE||!owns(s,n.axis)||!S::valid(r))return false;
 const unsigned a=n.axis;
 if(n.unknown){if((a!=8&&a!=9&&a!=10)||n.value)return false;}
 else {
  if((a==8||a==9)&&(!n.value||n.value>2000001))return false;
  if(a!=3&&a!=7&&n.value>0xffffffffULL)return false;
  if(a!=3&&a!=4&&!n.value)return false;
 }
 const U x=S::axis(r,a);const bool missing=a>=8&&!x;
 out=n.unknown?(missing?TRUTH::TRUE_VALUE:TRUTH::FALSE_VALUE):
 missing?TRUTH::UNKNOWN:x==n.value?TRUTH::TRUE_VALUE:TRUTH::FALSE_VALUE;
 return true;
}
constexpr bool QUIS(const NODE& n,const S::ROW& r,TRUTH& t) noexcept{return apply(STAR::QUIS,n,r,t);}
constexpr bool NEXUS(const NODE& n,const S::ROW& r,TRUTH& t) noexcept{return apply(STAR::NEXUS,n,r,t);}
constexpr bool VERITAS(const NODE& n,const S::ROW& r,TRUTH& t) noexcept{return apply(STAR::VERITAS,n,r,t);}
constexpr bool TEMPUS(const NODE& n,const S::ROW& r,TRUTH& t) noexcept{return apply(STAR::TEMPUS,n,r,t);}
constexpr bool LOCUS(const NODE& n,const S::ROW& r,TRUTH& t) noexcept{return apply(STAR::LOCUS,n,r,t);}
constexpr bool dispatch(const NODE& n,const S::ROW& r,TRUTH& t) noexcept {
 switch(n.axis){
 case 0:case 5:return QUIS(n,r,t);
 case 1:return NEXUS(n,r,t);
 case 2:case 6:case 7:return VERITAS(n,r,t);
 case 3:case 8:case 9:return TEMPUS(n,r,t);
 case 4:case 10:return LOCUS(n,r,t);
 default:return false;
 }
}
}
