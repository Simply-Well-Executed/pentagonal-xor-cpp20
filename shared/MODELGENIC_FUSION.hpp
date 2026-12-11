// SPDX-License-Identifier: 0BSD
#pragma once
#include "DOUBLE_CLEFT.hpp"
namespace GLONASS::MODELGENIC_FUSION {
namespace D=::GLONASS::DOUBLE_CLEFT;
namespace C=D::C;namespace M=D::M;namespace S=D::S;
using U=C::U;
enum class AXIS { VERTICAL,HORIZONTAL };
enum class STATE { HOLD,SOURCE,VERTICAL_FOLDED,HORIZONTAL_FOLDED,FUSED,ACTIVE,REVERSE_VERIFIED,FROZEN };
struct COMPONENT {U identity{},revision{},source{},protocol{};M::Point point{};};
constexpr bool valid(const COMPONENT& c) noexcept {
 return c.identity&&c.revision&&c.source&&c.protocol&&M::valid(c.point)&&C::equal(c.point.z,C::make(0,1));
}
constexpr bool same(const COMPONENT& a,const COMPONENT& b) noexcept {
 return a.identity==b.identity&&a.revision==b.revision&&a.source==b.source&&a.protocol==b.protocol&&M::equal(a.point,b.point);
}
struct PLAN {U identity{},revision{};COMPONENT member[2]{};AXIS axis{};};
constexpr bool valid(const PLAN& p) noexcept {
 return p.identity&&p.revision&&valid(p.member[0])&&valid(p.member[1])&&
 p.member[0].identity!=p.member[1].identity&&p.member[0].protocol==p.member[1].protocol&&
 (p.axis==AXIS::VERTICAL||p.axis==AXIS::HORIZONTAL);
}
constexpr unsigned mask(AXIS a) noexcept {return a==AXIS::VERTICAL?1u:a==AXIS::HORIZONTAL?3u:4u;}
struct RECORD {PLAN plan{};M::Point folded[2]{},fusion{};M::Route order{};unsigned selectors{};U activation_receipt{};STATE state=STATE::HOLD;};
// Fusion is an exact coordinate midpoint, not a biological event.
// Midpoint alone is lossy. Both original components and their folded copies
// remain in custody. Reverse validation reconstructs each original separately.
constexpr bool midpoint(M::Point a,M::Point b,M::Point& out) noexcept {
 M::Point p{C::mul(C::add(a.x,b.x),C::make(1,2)),C::mul(C::add(a.y,b.y),C::make(1,2)),C::make(0,1)};
 if(!M::valid(a)||!M::valid(b)||!C::equal(a.z,p.z)||!C::equal(b.z,p.z)||!M::valid(p))return false;
 out=p;return true;
}
constexpr bool verify(const RECORD& r,const PLAN& expected) noexcept {
 if(!valid(expected)||!valid(r.plan)||r.plan.identity!=expected.identity||r.plan.revision!=expected.revision||
 r.plan.axis!=expected.axis||!same(r.plan.member[0],expected.member[0])||!same(r.plan.member[1],expected.member[1])||
 !r.activation_receipt||r.selectors!=mask(expected.axis))return false;
 M::Route order{};if(!M::push(order,M::Op::checker))return false;
 if(expected.axis==AXIS::HORIZONTAL&&!M::push(order,M::Op::dutch))return false;
 if(r.order.code!=order.code||r.order.depth!=order.depth)return false;
 for(unsigned i=0;i<2;++i){
  M::Point f{},back{},reference{};
  if(!D::fold(expected.member[i].point,r.selectors,reference)||
 !M::tx_route(expected.member[i].point,order,f)||!M::equal(f,reference)||!M::equal(f,r.folded[i])||
 !D::unfold(f,r.selectors,back)||!M::equal(back,expected.member[i].point)||
 !M::rx_route(f,order,back)||!M::equal(back,expected.member[i].point))return false;
 }
 M::Point center{};return midpoint(r.folded[0],r.folded[1],center)&&M::equal(center,r.fusion);
}
class MODEL {
 RECORD r_{};
public:
 constexpr explicit MODEL(const PLAN& p) noexcept {
  if(valid(p)){r_.plan=p;r_.state=STATE::SOURCE;}
 }
 MODEL(const MODEL&)=delete;MODEL& operator=(const MODEL&)=delete;
 constexpr STATE state() const noexcept{return r_.state;}
 constexpr bool vertical() noexcept {
  if(r_.state!=STATE::SOURCE)return false;
  auto n=r_;unsigned m=0;if(!D::select(D::config(1),m)||!M::push(n.order,M::Op::checker))return false;
  for(unsigned i=0;i<2;++i)if(!D::fold(n.plan.member[i].point,m,n.folded[i]))return false;
  n.selectors=m;n.state=STATE::VERTICAL_FOLDED;r_=n;return true;
 }
 constexpr bool horizontal() noexcept {
  if(r_.state!=STATE::VERTICAL_FOLDED||r_.plan.axis!=AXIS::HORIZONTAL)return false;
  auto n=r_;unsigned m=0;if(!D::select(D::config(2),m)||!M::push(n.order,M::Op::dutch))return false;
  for(unsigned i=0;i<2;++i)if(!D::fold(n.folded[i],m,n.folded[i]))return false;
  n.selectors|=m;n.state=STATE::HORIZONTAL_FOLDED;r_=n;return true;
 }
 constexpr bool fuse() noexcept {
  if((r_.plan.axis==AXIS::VERTICAL&&r_.state!=STATE::VERTICAL_FOLDED)||
     (r_.plan.axis==AXIS::HORIZONTAL&&r_.state!=STATE::HORIZONTAL_FOLDED)||!valid(r_.plan))return false;
  auto n=r_;if(!midpoint(n.folded[0],n.folded[1],n.fusion))return false;
  n.state=STATE::FUSED;r_=n;return true;
 }
 constexpr bool activate(U receipt) noexcept {
  if(r_.state!=STATE::FUSED||!receipt)return false;
  r_.activation_receipt=receipt;r_.state=STATE::ACTIVE;return true;
 }
 constexpr bool reverse_validate() noexcept {
  if(r_.state!=STATE::ACTIVE||!verify(r_,r_.plan))return false;
  r_.state=STATE::REVERSE_VERIFIED;return true;
 }
 constexpr bool freeze() noexcept {
  if(r_.state!=STATE::REVERSE_VERIFIED||!verify(r_,r_.plan))return false;
  r_.state=STATE::FROZEN;return true;
 }
 constexpr bool read_frozen(RECORD& out) const noexcept {
  if(r_.state!=STATE::FROZEN)return false;
  out=r_;return true;
 }
};
constexpr bool recover(const RECORD& r,const PLAN& expected,PLAN& out) noexcept {
 if(r.state!=STATE::FROZEN||!verify(r,expected))return false;
 out=r.plan;return true;
}
inline constexpr bool NATIVE_QUALIFIED=false,BIOLOGICAL_LIFE_CLAIM=false,RELEASE_AUTHORIZED=false;
}
