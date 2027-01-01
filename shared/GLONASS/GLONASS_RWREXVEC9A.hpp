// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_MEMORYGON_TETRIS.hpp"
namespace GLONASS::rWREXvec9a {
namespace T=MEMORYGON_TETRIS;
using U=T::U;
inline constexpr unsigned VERSION=1,LANES=9;
inline constexpr bool NATIVE_QUALIFIED=false,SINGLE_JMP_VERIFIED=false,RELEASE_HOLD=true;
// FANON: restricted composition of modular translations. Not general VISTA math.
// Nine source steps retain order and provenance; no alias with other VEC9A types.
struct STEP {T::NORP operation{};U source{},revision{};};
struct VEC9A {STEP lane[LANES]{};};
class PLAN {
 VEC9A original_{};
 unsigned shift_{};
 bool ready_{};
public:
 constexpr PLAN() noexcept=default;
 constexpr bool prepare(const VEC9A& v) noexcept {
  if(ready_)return false;
  unsigned offset=0;
  for(unsigned i=0;i<LANES;++i){
   const auto& s=v.lane[i];
   if(!s.source||!s.revision||s.operation.operand!=0)return false;
   unsigned delta{};
   if(!T::ycombo(s.operation,delta))return false;
   offset=(offset+delta)%256;
  }
  original_=v;shift_=offset;ready_=true;return true;
 }
 constexpr bool source(VEC9A& out) const noexcept {
  if(!ready_)return false;out=original_;return true;
 }
 constexpr bool apply(unsigned x,unsigned& out) const noexcept {
  if(!ready_||x>=256)return false;
  out=(x+shift_)%256;return true;
 }
 constexpr bool inverse(unsigned x,unsigned& out) const noexcept {
  if(!ready_||x>=256)return false;
  out=(x+256-shift_)%256;return true;
 }
};
// Independent sequential baseline using existing TETRIS operations.
constexpr bool sequential(const VEC9A& v,unsigned x,unsigned& out) noexcept {
 if(x>=256)return false;
 for(const auto& s:v.lane){
  if(!s.source||!s.revision||s.operation.operand!=0)return false;
  auto n=s.operation;n.operand=x;
  if(!T::ycombo(n,x))return false;
 }
 out=x;return true;
}
constexpr VEC9A fixture(unsigned alpha,unsigned row,unsigned mask) noexcept {
 VEC9A v{};
 for(unsigned i=0;i<LANES;++i)
  v.lane[i]={{1,(alpha+i)%256,(row+3*i)%256,0,
    mask&(1u<<i)?T::OP::UNSTAGGER:T::OP::STAGGER},i+1,1};
 return v;
}
constexpr bool regression() noexcept {
 PLAN p;unsigned a=99,b=99,c=99;VEC9A v=fixture(255,251,341),copy{};
 if(p.apply(0,a)||p.inverse(0,a)||p.source(copy)||a!=99)return false;
 auto bad=v;bad.lane[8].source=0;
 if(p.prepare(bad)||p.apply(0,a))return false;
 bad=v;bad.lane[0].operation.operand=1;
 if(p.prepare(bad)||!p.prepare(v)||p.prepare(v)||!p.source(copy))return false;
 for(unsigned i=0;i<LANES;++i){
  const auto& x=v.lane[i];const auto& y=copy.lane[i];
  if(x.source!=y.source||x.revision!=y.revision||
   x.operation.version!=y.operation.version||x.operation.alpha!=y.operation.alpha||
   x.operation.row!=y.operation.row||x.operation.operand!=y.operation.operand||
   x.operation.op!=y.operation.op)return false;
 }
 for(unsigned x=0;x<256;++x)
  if(!p.apply(x,a)||!sequential(v,x,b)||a!=b||!p.inverse(a,c)||c!=x)return false;
 a=99;return !p.apply(256,a)&&!p.inverse(256,a)&&a==99;
}
static_assert(regression());
inline bool exhaustive() noexcept {
 for(unsigned mask=0;mask<512;++mask){
  const auto v=fixture(255,251,mask);PLAN p;
  if(!p.prepare(v))return false;
  for(unsigned x=0;x<256;++x){
   unsigned a{},b{},c{};
   if(!p.apply(x,a)||!sequential(v,x,b)||a!=b||!p.inverse(a,c)||c!=x)return false;
  }
 }return true;
}
}
