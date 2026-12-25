// SPDX-License-Identifier: 0BSD
#pragma once
#include "CISTIRN_TRAPEZOID_WITNESS_R01.hpp"
// Exploratory successor. E is a scalar area-derived witness, not a fifth
// polygon vertex. Regularized self-application is not physical inverse square.
namespace SWE::CISTIRN::THREADED_R02 {
namespace T=::SWE::CISTIRN::TRAPEZOID_R01;
using S64=long long;
static_assert(sizeof(S64)==8);
inline constexpr S64 LIMIT=10000;
struct FRACTION { S64 numerator{},denominator{1}; };
struct RECORD {
 T::SHAPE source{}; // A,B,C,D retained verbatim; E is a separate scalar
 FRACTION area{},E{};
};
constexpr bool same(FRACTION a,FRACTION b) noexcept {
 return a.numerator==b.numerator&&a.denominator==b.denominator;
}
constexpr bool bounded(T::POINT p) noexcept {
 return p.x>=1&&p.x<=LIMIT&&p.y>=-LIMIT&&p.y<=LIMIT;
}
constexpr bool valid(const T::SHAPE& s) noexcept {
 return bounded(s.upper_left)&&bounded(s.upper_right)&&
 bounded(s.base_left)&&bounded(s.base_right)&&T::valid(s)&&
 T::same(s.upper_left,T::GOLDEN.upper_left)&&
 T::same(s.upper_right,T::GOLDEN.upper_right);
}
// n <= 8*LIMIT^2 = 800000000; n^2 + 800^2 < 2^63.
// Area coordinate is dimensionless (units of the declared unit square).
// Retain raw fractions; no decimal rounding or alternate physical law.
constexpr bool self_regularize(FRACTION s,FRACTION& out) noexcept {
 if(s.denominator!=2*T::SCALE*T::SCALE||s.numerator<=0||
    s.numerator>8*LIMIT*LIMIT)return false;
 const S64 n=s.numerator,d=s.denominator;
 out={n*d,d*d+n*n};return true;
}
constexpr bool construct(const T::SHAPE& s,RECORD& out) noexcept {
 if(!valid(s))return false;
 T::AREA raw{};if(!T::area(s,raw))return false;
 RECORD v{};v.source=s;v.area={raw.numerator,raw.denominator};
 if(!self_regularize(v.area,v.E))return false;
 out=v;return true;
}
enum LANE:unsigned { A,B,C,D,E };
struct REPORT {
 bool lane[5]{}; // no evidence is not PASS
 constexpr bool parity()const noexcept {
  return lane[A]^lane[B]^lane[C]^lane[D]^lane[E];
 }
 constexpr bool complete()const noexcept {
  return lane[A]&&lane[B]&&lane[C]&&lane[D]&&lane[E];
 }
};
// Separate reference and area algorithm. E includes both area and response.
// This is deterministic verification, not independent authentication.
constexpr REPORT audit(const T::SHAPE& reference,const RECORD& observed) noexcept {
 REPORT p{};
 if(!valid(reference))return p;
 p.lane[A]=T::same(reference.upper_left,observed.source.upper_left);
 p.lane[B]=T::same(reference.upper_right,observed.source.upper_right);
 p.lane[C]=T::same(reference.base_left,observed.source.base_left);
 p.lane[D]=T::same(reference.base_right,observed.source.base_right);
 T::AREA raw{};if(!T::shoelace(reference,raw))return p;
 const FRACTION s{raw.numerator,raw.denominator};
 FRACTION e{};if(!self_regularize(s,e))return p;
 p.lane[E]=same(s,observed.area)&&same(e,observed.E);
 return p;
}
// User's .45 sharpness convention, exact and nonnegative in this profile.
// It classifies the fractional part, not derivative, pitch or physical sharpness.
constexpr bool sharp45(FRACTION s) noexcept {
 if(s.denominator!=2*T::SCALE*T::SCALE||s.numerator<0||
    s.numerator>8*LIMIT*LIMIT)return false;
 return 20*(s.numerator%s.denominator)==9*s.denominator;
}
constexpr bool truth_table() noexcept {
 unsigned odd=0,complete=0;
 for(unsigned mask=0;mask<32;++mask){
  REPORT p{};unsigned ones=0;
  for(unsigned i=0;i<5;++i){p.lane[i]=(mask&(1u<<i))!=0;ones+=p.lane[i]?1u:0u;}
  if(p.parity()!=(ones%2!=0)||p.complete()!=(mask==31))return false;
  odd+=p.parity()?1u:0u;complete+=p.complete()?1u:0u;
 }
 return odd==16&&complete==1;
}
constexpr bool fixture() noexcept {
 RECORD r{};
 if(!construct(T::GOLDEN,r)||!same(r.area,{1960,800})||
    !same(r.E,{1568000,4481600})||!sharp45(r.area)||
    !audit(T::GOLDEN,r).complete())return false;
 auto bad=r;bad.E.numerator+=1;
 if(audit(T::GOLDEN,bad).lane[E]||audit(T::GOLDEN,bad).parity())return false;
 bad.source.base_left.x+=1;
 const auto p=audit(T::GOLDEN,bad);
 if(p.lane[C]||p.lane[E]||!p.parity()||p.complete())return false;
 bad=r;bad.area.numerator+=1;
 if(audit(T::GOLDEN,bad).lane[E])return false;
 auto invalid=T::GOLDEN;invalid.base_right.x=LIMIT+1;
 if(construct(invalid,r)||!audit(T::GOLDEN,r).complete())return false;
 FRACTION e{7,9};
 if(self_regularize({8*LIMIT*LIMIT+1,800},e)||!same(e,{7,9}))return false;
 if(self_regularize({1960,0},e)||!same(e,{7,9}))return false;
 if(sharp45({1959,800})||sharp45({1961,800}))return false;
 // Another baseline; both original golden points remain fixed.
 auto alternate=T::GOLDEN;alternate.base_left.y=-17;alternate.base_right.y=-17;
 alternate.base_left.x=1;alternate.base_right.x=49;
 if(!construct(alternate,r)||!same(r.area,{1950,800})||
    !audit(alternate,r).complete()||sharp45(r.area))return false;
 return truth_table();
}
static_assert(fixture());
inline constexpr bool NATIVE_QUALIFIED=false,RELEASE_HOLD=true;
}
