// SPDX-License-Identifier: 0BSD
#pragma once
#include "../../docs/PHYSICS_LAB/VERTEXING.hpp"
namespace GLONASS::PIPELINE::LOT16 {
namespace V=::VERTEXING;
namespace D=::SWE::DONBASS;
using U=unsigned long long;
using I=long long;
using POINT=V::Point;
struct CUSTODY { U source{},identity{},revision{},protocol{},unit{},frame{}; };
constexpr bool VALID(CUSTODY c) noexcept {
 return c.source&&c.identity&&c.revision&&c.protocol&&c.unit&&c.frame;
}
constexpr bool SAME(CUSTODY a,CUSTODY b) noexcept {
 return a.source==b.source&&a.identity==b.identity&&a.revision==b.revision&&
 a.protocol==b.protocol&&a.unit==b.unit&&a.frame==b.frame;
}
constexpr bool COMPATIBLE(CUSTODY a,CUSTODY b) noexcept {
 return a.protocol==b.protocol&&a.unit==b.unit&&a.frame==b.frame;
}
constexpr bool BOUNDED(POINT p) noexcept {
 return p.x>=-1000000LL&&p.x<=1000000LL&&p.y>=-1000000LL&&
 p.y<=1000000LL&&p.z>=-1000000LL&&p.z<=1000000LL;
}
constexpr bool SAME(POINT a,POINT b) noexcept {
 return a.x==b.x&&a.y==b.y&&a.z==b.z;
}
struct RECORD { CUSTODY custody{}; POINT point{}; };
constexpr bool VALID(RECORD r) noexcept {
 return VALID(r.custody)&&BOUNDED(r.point);
}
// VEC9A self-binding is retained in the maintained noncopyable slot.
// No floating-point result is converted back into canonical coordinates.
class VEC9A {
 V::Cousin6DAM witness_{};
 RECORD record_{};
public:
 constexpr VEC9A() noexcept=default;
 VEC9A(const VEC9A&)=delete;
 VEC9A& operator=(const VEC9A&)=delete;
 constexpr bool BIND(RECORD r,D::CascadeContext& clock) noexcept {
  if(!VALID(r)||!V::bind_vec9a(witness_,r.point,clock))return false;
  record_=r;return true;
 }
 constexpr bool READ(RECORD& r) const noexcept {
  if(!witness_.ready)return false;
  const auto& v=witness_.slot.value.base;
  if(v.B!=&v||v.x!=static_cast<double>(record_.point.x)||
     v.y!=static_cast<double>(record_.point.y)||
     v.z!=static_cast<double>(record_.point.z))return false;
  r=record_;return true;
 }
};
// New reconstruction: 6x6 address space of maintained Point records.
// A cell is not a physical dimension or an independent empirical witness.
class VE66A {
 RECORD cells_[36]{};
 bool occupied_[36]{};
public:
 constexpr bool PUT(unsigned row,unsigned col,RECORD r) noexcept {
  if(row>=6||col>=6||!VALID(r))return false;
  const unsigned k=row*6+col;
  if(occupied_[k])return false;
  cells_[k]=r;occupied_[k]=true;return true;
 }
 constexpr bool READ(unsigned row,unsigned col,RECORD& r) const noexcept {
  if(row>=6||col>=6||!occupied_[row*6+col])return false;
  r=cells_[row*6+col];return true;
 }
};
enum class STATE { HOLD, UNION, FUSED };
struct UNION_RESULT { RECORD left{},right{}; STATE state=STATE::HOLD; };
constexpr UNION_RESULT UNION(const VEC9A& a,const VE66A& b,
 unsigned row,unsigned col) noexcept {
 RECORD l{},r{};
 if(!a.READ(l)||!b.READ(row,col,r))return {};
 // Distinct identity/source pairs are required; not proof of independence.
 if(l.custody.source==r.custody.source&&l.custody.identity==r.custody.identity)return {};
 return {l,r,STATE::UNION};
}
constexpr UNION_RESULT FUSE(const VEC9A& a,const VE66A& b,
 unsigned row,unsigned col) noexcept {
 auto r=UNION(a,b,row,col);
 if(r.state!=STATE::UNION||!COMPATIBLE(r.left.custody,r.right.custody)||
    !SAME(r.left.point,r.right.point))return {};
 r.state=STATE::FUSED;return r;
}
struct TWEAK_RESULT { RECORD before{},after{}; bool valid{}; };
constexpr TWEAK_RESULT TWEAK(RECORD old,POINT delta,U next_revision) noexcept {
 if(!VALID(old)||!BOUNDED(delta)||next_revision<=old.custody.revision)return {};
 // Both operands bounded by 1e6; addition cannot overflow signed 64-bit.
 POINT p{old.point.x+delta.x,old.point.y+delta.y,old.point.z+delta.z};
 if(!BOUNDED(p))return {};
 RECORD next=old;next.point=p;next.custody.revision=next_revision;
 return {old,next,true};
}
constexpr bool FIXTURES() noexcept {
 RECORD a{{1,1,1,1,1,1},{3,4,5}},b{{2,2,1,1,1,1},{3,4,5}};
 D::CascadeContext clock{100,100};VEC9A v;VE66A grid;
 if(!v.BIND(a,clock)||clock.current_cycle!=104||v.BIND(a,clock))return false;
 if(!grid.PUT(5,5,b)||grid.PUT(5,5,b)||grid.PUT(6,0,b))return false;
 auto f=FUSE(v,grid,5,5);
 if(f.state!=STATE::FUSED||!SAME(f.left.custody,a.custody)||
    !SAME(f.right.custody,b.custody))return false;
 b.custody.frame=2;
 if(!grid.PUT(0,0,b)||UNION(v,grid,0,0).state!=STATE::UNION||
    FUSE(v,grid,0,0).state!=STATE::HOLD)return false;
 if(!grid.PUT(0,1,a)||UNION(v,grid,0,1).state!=STATE::HOLD)return false;
 auto t=TWEAK(a,{-3,2,1},2);
 if(!t.valid||!SAME(t.after.point,{0,6,6})||!SAME(t.before.point,a.point)||
    t.after.custody.revision!=2||TWEAK(a,{0,0,0},1).valid)return false;
 a.point={1000000,0,0};
 return !TWEAK(a,{1,0,0},2).valid&&!TWEAK(a,{1000001,0,0},2).valid;
}
static_assert(FIXTURES());
}
// Structural witnesses only; no authentication, persistence or native qualification.
