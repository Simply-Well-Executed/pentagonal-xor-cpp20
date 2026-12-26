// SPDX-License-Identifier: 0BSD
#pragma once
#include "CISTIRN_COREAO_REVERSE_AD_R01.hpp"
// Isolated five-face catalog and paired derivative reconciliation.
// Does not execute the middle three scheduling policies or alter PRINTEXAS HYPERNION.
namespace SWE::CISTIRN::SUNSPURN_R01 {
namespace AD=SWE::CISTIRN::COREAO_REVERSE_AD_R01;
using U64=AD::U64;
enum class FACE:unsigned { FORWARD_AD=1,VAMPIRE=2,GOLDEN_VAMPIRE=3,
 VAMPIRE_GOLD=4,REVERSE_AD=5 };
enum class SIDE:unsigned { HYPERNION,QUEEFANT };
struct ORDER { FACE face[5]{}; };
inline constexpr ORDER BASE{{FACE::FORWARD_AD,FACE::VAMPIRE,
 FACE::GOLDEN_VAMPIRE,FACE::VAMPIRE_GOLD,FACE::REVERSE_AD}};
constexpr bool valid(const ORDER& a) noexcept {
 unsigned mask=0;
 for(auto f:a.face){
  const unsigned n=static_cast<unsigned>(f);
  if(n<1||n>5)return false;
  const unsigned bit=1u<<(n-1);
  if(mask&bit)return false;
  mask|=bit;
 }
 return mask==31;
}
constexpr bool same(const ORDER& a,const ORDER& b) noexcept {
 for(unsigned i=0;i<5;++i)if(a.face[i]!=b.face[i])return false;
 return true;
}
constexpr ORDER mirror(const ORDER& a) noexcept {
 ORDER b{};for(unsigned i=0;i<5;++i)b.face[i]=a.face[4-i];return b;
}
constexpr bool less(const ORDER& a,const ORDER& b) noexcept {
 for(unsigned i=0;i<5;++i){
  const unsigned x=static_cast<unsigned>(a.face[i]),y=static_cast<unsigned>(b.face[i]);
  if(x!=y)return x<y;
 }
 return false;
}
struct A_SEED { AD::A_SEED operands{}; U64 session{},generation{},protocol{}; };
constexpr bool same(const A_SEED& a,const A_SEED& b) noexcept {
 return a.operands.x==b.operands.x&&a.operands.y==b.operands.y&&
 a.session==b.session&&a.generation==b.generation&&a.protocol==b.protocol;
}
constexpr bool valid(const A_SEED& a) noexcept {
 return a.session&&a.generation&&a.protocol&&
 a.operands.x<=AD::INPUT_MAX&&a.operands.y<=AD::INPUT_MAX;
}
constexpr bool same(AD::E_GRADIENT a,AD::E_GRADIENT b) noexcept {
 return a.value==b.value&&a.dx==b.dx&&a.dy==b.dy;
}
// Separate forward tangent sweeps; frozen graph and checked arithmetic reused.
constexpr bool forward_sweep(AD::A_SEED seed,unsigned input,U64& value,U64& tangent) noexcept {
 if(seed.x>AD::INPUT_MAX||seed.y>AD::INPUT_MAX||input>1)return false;
 U64 v[AD::N]{},d[AD::N]{};
 v[0]=seed.x;v[1]=seed.y;v[2]=3;d[input]=1;
 for(unsigned i=3;i<AD::N;++i){
  const auto n=AD::graph[i];const unsigned l=n.left,r=n.right;
  if(l>=i||r>=i)return false;
  if(n.op==AD::OP::ADD){
   if(!AD::add(v[l],v[r],v[i])||!AD::add(d[l],d[r],d[i]))return false;
  }else if(n.op==AD::OP::MUL){
   U64 p{},q{};
   if(!AD::mul(v[l],v[r],v[i])||!AD::mul(d[l],v[r],p)||
      !AD::mul(v[l],d[r],q)||!AD::add(p,q,d[i]))return false;
  }else return false;
 }
 value=v[AD::N-1];tangent=d[AD::N-1];return true;
}
constexpr bool forward(AD::A_SEED seed,AD::E_GRADIENT& out) noexcept {
 AD::E_GRADIENT e{};U64 other{};
 if(!forward_sweep(seed,0,e.value,e.dx)||!forward_sweep(seed,1,other,e.dy)||
    e.value!=other)return false;
 out=e;return true;
}
struct FRAME { SIDE side{}; A_SEED A{}; ORDER order{}; AD::E_GRADIENT E{}; };
constexpr bool same(const FRAME& a,const FRAME& b) noexcept {
 return a.side==b.side&&same(a.A,b.A)&&same(a.order,b.order)&&same(a.E,b.E);
}
struct SUNSPURN { FRAME hypernion{},queefant{}; ORDER orbit_key{}; AD::E_GRADIENT common{}; };
constexpr bool same(const SUNSPURN& a,const SUNSPURN& b) noexcept {
 return same(a.hypernion,b.hypernion)&&same(a.queefant,b.queefant)&&
 same(a.orbit_key,b.orbit_key)&&same(a.common,b.common);
}
// Separately supplied expected seed and two observations required.
// Collapsing the mirror orbit is an index operation; neither source is discarded.
constexpr bool reconcile(const A_SEED& expected,const FRAME& h,const FRAME& q,SUNSPURN& out) noexcept {
 if(!valid(expected)||h.side!=SIDE::HYPERNION||q.side!=SIDE::QUEEFANT||
    !same(expected,h.A)||!same(expected,q.A)||!valid(h.order)||!valid(q.order)||
    !same(mirror(h.order),q.order))return false;
 AD::E_GRADIENT f{};AD::RECORD rev{};
 if(!forward(expected.operands,f)||!AD::evaluate(expected.operands,rev)||
    !same(f,h.E)||!same(rev.E,q.E)||!same(f,rev.E))return false;
 SUNSPURN s{h,q,less(h.order,q.order)?h.order:q.order,f};
 out=s;return true;
}
constexpr bool fixture() noexcept {
 const A_SEED a{{2,3},1,2,3};
 const FRAME h{SIDE::HYPERNION,a,BASE,{88,140,24}};
 const FRAME q{SIDE::QUEEFANT,a,mirror(BASE),{88,140,24}};
 SUNSPURN out{};
 if(!valid(BASE)||!same(mirror(mirror(BASE)),BASE)||same(BASE,q.order)||
    !reconcile(a,h,q,out)||!same(out.common,h.E)||!same(out.orbit_key,BASE))return false;
 const auto saved=out;
 auto bad=q;bad.E.dx++;
 if(reconcile(a,h,bad,out)||!same(saved,out))return false;
 bad=q;bad.order=BASE;
 if(reconcile(a,h,bad,out)||!same(saved,out))return false;
 bad=q;bad.A.generation++;
 if(reconcile(a,h,bad,out)||!same(saved,out))return false;
 bad=q;bad.order.face[0]=bad.order.face[1];
 if(reconcile(a,h,bad,out)||!same(saved,out))return false;
 auto invalid=a;invalid.operands.x=17;
 return !reconcile(invalid,h,q,out)&&same(saved,out);
}
static_assert(fixture());
// Catalog order is not a runnable task schedule; dependency qualification separate.
inline constexpr unsigned CATALOG_ORDERS=120,MIRROR_ORBITS=60;
inline constexpr bool NETWORK=false,PARALLEL_EXECUTED=false,AUTHENTICATED=false,
 NATIVE_QUALIFIED=false,RELEASE_HOLD=true;
}
