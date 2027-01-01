// SPDX-License-Identifier: 0BSD
#pragma once
#include "PRINTEXAS_GARDEN_POLICY.hpp"
namespace PRINTEXAS::STANDARDS {
// Exploratory five lateral faces plus a pentagonal base. I precedes
// interpretation; its mathematical meaning is intentionally undefined.
// No physical law or release authority follows from this topology.
using U=unsigned long long;using S=long long;
enum class FACE:unsigned {GARDEN,Vec9a,ARCASANNING,COREAOAOAOA,HYDROMASTER};
struct TRIANGLE {FACE id;unsigned a,b,apex;};
inline constexpr TRIANGLE FACES[5]={
 {FACE::GARDEN,0,1,5},{FACE::Vec9a,1,2,5},{FACE::ARCASANNING,2,3,5},
 {FACE::COREAOAOAOA,3,4,5},{FACE::HYDROMASTER,4,0,5}};
// All garden is exterior. The adjacent parcel is not inside a building.
struct ALLOCATION {U built{},house_parcel_garden{},outer_garden{};};
constexpr bool garden(U total,ALLOCATION& out) noexcept {
 GARDEN_POLICY::NESTED n{};
 if(!GARDEN_POLICY::nested(total,n))return false;
 out={n.house_parcel.built,n.house_parcel.garden,n.outer_garden};return true;
}
// Integer direction and exact squared norm; no rounded unit vector.
// The nine directions and projection are a proposed viewing convention.
struct VECTOR {int x,y,z;};
inline constexpr VECTOR ROUTES[9]={{1,0,0},{-1,0,0},{0,1,0},{0,-1,0},
 {0,0,1},{0,0,-1},{1,1,0},{1,0,1},{0,-1,-1}};
struct SCAN {VECTOR direction;unsigned norm_squared;int screen_x,screen_y;};
constexpr bool arcasanning(unsigned route,SCAN& out) noexcept {
 if(route>=9)return false;
 auto v=ROUTES[route];out={v,unsigned(v.x*v.x+v.y*v.y+v.z*v.z),80*v.x+55*v.z,-80*v.y-35*v.z};return true;
}
// HYDROMASTER: exact molecular accounting for the balanced equation
// 2 H2 + O2 -> 2 H2O. No kinetics, reaction conditions, or claim that
// water originates from fire. Caller specifies an abstract extent.
struct WATER {U h2{},o2{},h2o{};};
constexpr bool water_balance(WATER in,U extent,WATER& out) noexcept {
 if(extent>in.h2/2||extent>in.o2||extent>(~U{0}-in.h2o)/2)return false;
 out={in.h2-2*extent,in.o2-extent,in.h2o+2*extent};return true;
}
// Exact symbolic pi is not a finite rational. Numerical values require
// certified outward bounds and an explicit requested maximum width.
inline constexpr U SCALE=100000000000000000ULL;
struct INTERVAL {S lo{},hi{};};
constexpr bool atan_bound(U q,unsigned terms,INTERVAL& out) noexcept {
 if((q!=5&&q!=239)||!terms||terms>(q==5?12u:3u))return false;
 U power=q;INTERVAL a{};
 for(unsigned k=0;k<=terms;++k){
  U odd=2ULL*k+1;if(power>~U{0}/odd)return false;
  U d=power*odd;S l=S(SCALE/d),h=l+S(SCALE%d!=0);
  if(k==terms){if(k%2)a.lo-=h;else a.hi+=h;break;}
  if(k%2){a.lo-=h;a.hi-=l;}else{a.lo+=l;a.hi+=h;}
  if(power>~U{0}/(q*q))return false;power*=q*q;
 }
 out=a;return true;
}
constexpr bool pi_bound(U maximum_width,INTERVAL& out) noexcept {
 if(!maximum_width)return false;
 INTERVAL a{},b{};
 if(!atan_bound(5,12,a)||!atan_bound(239,3,b))return false;
 INTERVAL p{16*a.lo-4*b.hi,16*a.hi-4*b.lo};
 if(p.lo>p.hi||U(p.hi-p.lo)>maximum_width)return false;
 out=p;return true;
}
inline constexpr bool RELEASE_HOLD=true;
}
