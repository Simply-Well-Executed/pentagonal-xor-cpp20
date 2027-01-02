// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_RETURN_04.hpp"
namespace GLONASS::RETURN_05 {
namespace R=RETURN_03;
namespace A=RETURN_04;
using I=R::I;
using U=unsigned long long;
enum class STATUS { NOT_EVALUATED, PASS, INVALID, CAPACITY };
struct SOURCE {
 U id;
 unsigned arms;
 R::POINT origin;
 R::POINT seed; // local coordinate, not global origin
 R::COEFFICIENT coefficients;
};
struct WITNESS {
 U id;
 unsigned arms;
 U lap;
 R::POINT local;
 STATUS status;
};
constexpr bool admissible(const SOURCE& s) noexcept {
 return s.id!=0&&s.arms>0&&s.arms<=100&&
 R::admissible(s.origin)&&R::admissible(s.seed)&&
 R::admissible(s.coefficients);
}
constexpr R::POINT WORLD(const SOURCE& s,R::POINT local) noexcept {
 if(!admissible(s)||!R::admissible(local))return {};
 return R::canonical(s.origin.x*local.d+local.x*s.origin.d,
 s.origin.y*local.d+local.y*s.origin.d,s.origin.d*local.d);
}
class TRACK {
 const SOURCE source;
 WITNESS current;
public:
 constexpr explicit TRACK(SOURCE s) noexcept
 :source(s),current{s.id,s.arms,0,s.seed,
 admissible(s)?STATUS::PASS:STATUS::INVALID}{}
 constexpr const SOURCE& provenance() const noexcept {return source;}
 constexpr WITNESS view() const noexcept {return current;}
 constexpr STATUS STEP() noexcept {
  if(!admissible(source))return STATUS::INVALID;
  if(current.lap==~U(0))return STATUS::CAPACITY;
  auto next=A::ABBY(source.coefficients).STEP(current.local);
  if(!next.valid)return STATUS::CAPACITY;
  current.local=next;++current.lap;return STATUS::PASS;
 }
 constexpr STATUS REVERSE() noexcept {
  if(!admissible(source)||current.lap==0)return STATUS::INVALID;
  auto next=A::ABBY(source.coefficients).REVERSE(current.local);
  if(!next.valid)return STATUS::CAPACITY;
  current.local=next;--current.lap;return STATUS::PASS;
 }
};
class SINTOSATO {
 TRACK left,right;
 const bool ready;
public:
 constexpr SINTOSATO(SOURCE l,SOURCE r) noexcept
 :left(l),right(r),ready(admissible(l)&&admissible(r)&&l.id!=r.id){}
 constexpr bool valid() const noexcept {return ready;}
 constexpr const TRACK& LEFT() const noexcept {return left;}
 constexpr const TRACK& RIGHT() const noexcept {return right;}
 constexpr STATUS STEP_LEFT() noexcept {
  return ready?left.STEP():STATUS::INVALID;
 }
 constexpr STATUS STEP_RIGHT() noexcept {
  return ready?right.STEP():STATUS::INVALID;
 }
 constexpr STATUS REVERSE_LEFT() noexcept {
  return ready?left.REVERSE():STATUS::INVALID;
 }
 constexpr STATUS REVERSE_RIGHT() noexcept {
  return ready?right.REVERSE():STATUS::INVALID;
 }
};
constexpr bool fixtures() noexcept {
 constexpr SOURCE l{1,5,{-2,0,1,true},{1,0,1,true},{92,23,100}};
 constexpr SOURCE r{2,3,{2,0,1,true},{1,0,1,true},{97,-23,100}};
 SINTOSATO s(l,r);
 if(!s.valid()||s.STEP_LEFT()!=STATUS::PASS)return false;
 if(s.RIGHT().view().lap!=0||s.LEFT().view().lap!=1||
 !R::same(s.LEFT().view().local,{2300,529,2500,true}))return false;
 if(!R::same(s.RIGHT().view().local,r.seed))return false;
 if(s.STEP_RIGHT()!=STATUS::PASS||s.REVERSE_LEFT()!=STATUS::PASS)return false;
 if(s.RIGHT().view().lap!=1||s.LEFT().view().lap!=0||
 !R::same(s.RIGHT().view().local,{9700,-2231,10000,true})||!R::same(s.LEFT().view().local,l.seed))return false;
 if(!R::same(WORLD(l,l.seed),{-1,0,1,true}))return false;
 if(s.REVERSE_RIGHT()!=STATUS::PASS||s.REVERSE_RIGHT()!=STATUS::INVALID)return false;
 if(s.RIGHT().view().lap!=0||!R::same(s.RIGHT().view().local,r.seed))return false;
 SINTOSATO duplicate(l,l);
 if(duplicate.valid()||duplicate.STEP_LEFT()!=STATUS::INVALID)return false;
 constexpr SOURCE big{3,3,{0,0,1,true},{R::LIMIT,1,1,true},{97,50,100}};
 SINTOSATO failure(l,big);
 auto before=failure.RIGHT().view();
 if(failure.STEP_RIGHT()!=STATUS::CAPACITY||failure.RIGHT().view().lap!=before.lap||
 failure.RIGHT().view().id!=before.id||failure.RIGHT().view().arms!=before.arms||
 failure.RIGHT().view().status!=before.status||!R::same(failure.RIGHT().view().local,before.local))return false;
 return failure.STEP_LEFT()==STATUS::PASS&&
 R::same(failure.RIGHT().view().local,big.seed);
}
static_assert(fixtures());
}
// Arms are source metadata; exact regular-polygon seed construction,
// complete history storage and physical interpretations are not implemented.
