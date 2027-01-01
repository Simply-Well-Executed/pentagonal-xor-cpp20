// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_RETURN_03.hpp"
namespace GLONASS::RETURN_04 {
namespace R=RETURN_03;
using I=R::I;
using POINT=R::POINT;
using COEFFICIENT=R::COEFFICIENT;
// Immutable checked organizer. Coefficients cannot be forged independently.
class ABBY {
 const COEFFICIENT source;
 const bool ready;
 const I A,AB,D;
public:
 constexpr explicit ABBY(COEFFICIENT c) noexcept
 :source(c),ready(R::admissible(c)),
 A(ready?c.a*c.d:0),AB(ready?c.a*c.b:0),D(ready?c.d*c.d:0){}
 constexpr bool valid() const noexcept {return ready;}
 constexpr COEFFICIENT provenance() const noexcept {return source;}
 constexpr POINT STEP(POINT p) const noexcept {
  if(!ready||!R::admissible(p))return {};
  return R::canonical(A*p.x-AB*p.y,AB*p.x+A*p.y,D*p.d);
 }
 constexpr POINT REVERSE(POINT p) const noexcept {
  return ready?R::REVERSE(p,source):POINT{};
 }
 constexpr R::RADIAL REGIME() const noexcept {return R::REGIME(source);}
};
constexpr bool EQUIVALENT(POINT p,COEFFICIENT c) noexcept {
 auto original=R::STEP(p,c);
 auto organized=ABBY(c).STEP(p);
 return original.valid&&organized.valid&&R::same(original,organized);
}
constexpr bool fixtures() noexcept {
 constexpr POINT p{1,0,1,true};
 constexpr COEFFICIENT c{92,23,100};
 constexpr ABBY plan(c);
 auto q=plan.STEP(p);
 if(!EQUIVALENT(p,c)||!R::same(q,{2300,529,2500,true})||!R::same(plan.REVERSE(q),p))return false;
 if(!R::same(plan.STEP(q),{5010159,2433400,6250000,true}))return false;
 constexpr POINT signed_seed{-3,7,11,true};
 auto signed_next=plan.STEP(signed_seed);
 if(!R::same(signed_next,{-10603,14513,27500,true})||!R::same(plan.REVERSE(signed_next),signed_seed))return false;
 if(!R::same(ABBY({97,50,100}).STEP({R::LIMIT,0,1,true}),{970000000,485000000,1,true}))return false;
 if(!EQUIVALENT({-3,7,11,true},c)||!EQUIVALENT({0,0,1,true},c))return false;
 if(!EQUIVALENT(p,{99,23,100})||ABBY({99,23,100}).REGIME()!=R::RADIAL::EXPAND)return false;
 if(!EQUIVALENT(p,{92,-23,100})||!EQUIVALENT(q,c))return false;
 if(ABBY({0,23,100}).valid()||ABBY({1,0,0}).STEP(p).valid)return false;
 return !plan.STEP({0,0,0,true}).valid&&
 !ABBY({97,50,100}).STEP({R::LIMIT,1,1,true}).valid;
}
static_assert(fixtures());
}
// Exact bounded organizer; no benchmark or native build claim.
