// SPDX-License-Identifier: 0BSD
#pragma once
#include "RAINBOW64.hpp"
// STICKYSLIDINGLONGA: proposed local name; no existing exact-name match
// located on main. Bounded window, sticky origin and resumable finite steps.
namespace GLONASS::STICKYSLIDINGLONGA {
namespace R=::GLONASS::RAINBOW64;
using U=R::U;
inline constexpr unsigned CAPACITY=65;
inline constexpr U MAX_STEP=~0ULL;
enum class STATUS { HOLD,READY,EXHAUSTED,INVALID };
struct CHASE {
 R::P::PHAESTAR source{};
 R::FOLD forward{},reverse{};
 R::STATE origin{},frames[CAPACITY]{};
 U step{};
 unsigned count{};
 STATUS status=STATUS::HOLD;
};
constexpr CHASE make(const R::P::PHAESTAR& p,const R::FOLD& f) noexcept {
 CHASE c{};
 if(!R::seed(p,c.origin)||!R::valid(f)||f.axes.dimension!=p.dimension||
 !R::inverse(f,c.reverse)){c.status=STATUS::INVALID;return c;}
 c.source=p;c.forward=f;c.frames[0]=c.origin;c.count=1;c.status=STATUS::READY;
 return c;
}
constexpr bool same_fold(const R::FOLD& a,const R::FOLD& b) noexcept {
 if(!GLONASS::RAINBOWQAEASER::equal_fold(a.axes,b.axes))return false;
 for(unsigned i=0;i<5;++i)if(a.offset[i]!=b.offset[i])return false;
 return true;
}
// Compose second(first(s)); exact bounded offset arithmetic.
constexpr bool compose(const R::FOLD& a,const R::FOLD& b,R::FOLD& out) noexcept {
 if(!R::valid(a)||!R::valid(b)||a.axes.dimension!=b.axes.dimension)return false;
 R::FOLD f{};
 if(!qaeaser::compose(a.axes,b.axes,f.axes))return false;
 for(unsigned i=0;i<f.axes.dimension;++i)
  f.offset[i]=(R::sign(a.offset[b.axes.source[i]],b.axes.negative[i])+b.offset[i])%64;
 out=f;return true;
}
// Random access / full rewind witness without storing every past frame.
constexpr bool at(const R::FOLD& f,const R::STATE& origin,U n,R::STATE& out) noexcept {
 if(!R::valid(f)||!R::valid(origin,f.axes.dimension))return false;
 R::FOLD acc{};acc.axes=qaeaser::identity(f.axes.dimension);
 auto base=f;
 while(n){
  if((n&1ULL)&&!compose(acc,base,acc))return false;
  n>>=1;
  if(n&&!compose(base,base,base))return false;
 }
 return R::apply(acc,origin,out);
}
constexpr unsigned expected_count(U n) noexcept {
 return n>=64?CAPACITY:static_cast<unsigned>(n)+1;
}
constexpr bool verify(const CHASE& c) noexcept {
 if(c.status!=STATUS::READY&&c.status!=STATUS::EXHAUSTED)return false;
 if((c.status==STATUS::EXHAUSTED)!=(c.step==MAX_STEP)||
 c.count!=expected_count(c.step)||c.forward.axes.dimension!=c.source.dimension)return false;
 R::STATE origin{},expected{};R::FOLD rev{};
 if(!R::seed(c.source,origin)||!R::equal(origin,c.origin)||
 !R::inverse(c.forward,rev)||!same_fold(rev,c.reverse))return false;
 const U first=c.step-(c.count-1);
 if(!at(c.forward,c.origin,first,expected))return false;
 for(unsigned i=0;i<c.count;++i){
  const U n=first+i;
  if(!R::equal(expected,c.frames[n%CAPACITY]))return false;
  if(i+1<c.count&&!R::apply(c.forward,expected,expected))return false;
 }
 return true;
}
// Transactional single step. The caller owns scheduling, pause and durable
// checkpoint publication. Never silently wrap an absolute counter.
constexpr bool advance(CHASE& c) noexcept {
 if(c.status!=STATUS::READY||!verify(c)||c.step==MAX_STEP)return false;
 R::STATE next{};
 if(!R::apply(c.forward,c.frames[c.step%CAPACITY],next))return false;
 const U n=c.step+1;
 c.frames[n%CAPACITY]=next;c.step=n;c.count=expected_count(n);
 if(n==MAX_STEP)c.status=STATUS::EXHAUSTED;
 return true;
}
// Reconstruct a window at any representable absolute step. O(log n + 65).
constexpr CHASE seek(const R::P::PHAESTAR& p,const R::FOLD& f,U n) noexcept {
 auto c=make(p,f);if(c.status!=STATUS::READY)return c;
 c.step=n;c.count=expected_count(n);
 const U first=n-(c.count-1);
 R::STATE state{};
 if(!at(f,c.origin,first,state)){c.status=STATUS::INVALID;return c;}
 for(unsigned i=0;i<c.count;++i){
  c.frames[(first+i)%CAPACITY]=state;
  if(i+1<c.count&&!R::apply(f,state,state)){c.status=STATUS::INVALID;return c;}
 }
 c.status=n==MAX_STEP?STATUS::EXHAUSTED:STATUS::READY;
 return c;
}
constexpr bool rewind(const CHASE& c,unsigned& q) noexcept {
 if(!verify(c))return false;
 R::STATE origin{};
 return at(c.reverse,c.frames[c.step%CAPACITY],c.step,origin)&&
 R::equal(origin,c.origin)&&R::P::recover(c.source,q);
}
inline constexpr bool RELEASE_HOLD=true;
}
