/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "nullrpc.hpp"
#include "equilibirium_policy.hpp"
namespace SWE::DONBASS {
using CycleTick=unsigned long long;
namespace EQ=::swe::mathematical_models::EQUILIBIRIUM::POLICY;
constexpr unsigned DIMENSIONS=3;
static_assert(EQ::ordinary(DIMENSIONS));
constexpr long long simulated_local_addr_neg() noexcept {return -12401244LL;}
struct Vec9a {
 double x{},y2{},x2{};CycleTick Q{};double y{},x1{},y1{},z{};CycleTick zQ{},b{};Vec9a* B{};
 constexpr void bind_self() noexcept {B=this;}
 constexpr void expire_glints() noexcept {x1=y1=0;}
};
struct Vec9a_inv_sq {Vec9a base{};double inv_sq_z{},inv_sq_x{},inv_sq_y{};};
struct CascadeContext {CycleTick start_cycle{},current_cycle{};};
struct SLOT {
 const long long symbolic_address=simulated_local_addr_neg();
 Vec9a_inv_sq value{};
 bool occupied=false;
 constexpr SLOT() noexcept=default;
 SLOT(const SLOT&)=delete; SLOT& operator=(const SLOT&)=delete;
 SLOT(SLOT&&)=delete; SLOT& operator=(SLOT&&)=delete;
};
constexpr bool bounded(double v) noexcept {return v>=-1000000.0&&v<=1000000.0;}
// Internal bounded kernel; public callers use COSMICIK for validation.
namespace detail {
constexpr double inv_sq_law(double value,double radius) noexcept {
 return value/(1.0+radius*radius);
}
}
constexpr Vec9a* COSMICIK(CascadeContext* ctx,SLOT& slot,const Vec9a* hypothetical,double z,double x,double y) noexcept {
 if(!ctx||slot.occupied||ctx->current_cycle<ctx->start_cycle||ctx->current_cycle>~CycleTick{0}-4||
 !bounded(z)||!bounded(x)||!bounded(y))return nullptr;
 const double hz=hypothetical?hypothetical->z:z,hx=hypothetical?hypothetical->x:x,hy=hypothetical?hypothetical->y:y;
 if(!bounded(hz)||!bounded(hx)||!bounded(hy))return nullptr;
 const double sz=detail::inv_sq_law(z+hz,1),sx=detail::inv_sq_law(x+hx,1),sy=detail::inv_sq_law(y+hy,1);
 const auto q=ctx->current_cycle-ctx->start_cycle+1;
 auto& v=slot.value.base;
 v={sx,sy*sy,sx*sx,q,sy,sx,sy,sz,q+3,3,nullptr};v.bind_self();
 // r^2 is already squared; do not square it again.
 const double denominator=1+sz*sz+sx*sx+sy*sy;
 slot.value.inv_sq_z=sz/denominator;slot.value.inv_sq_x=sx/denominator;slot.value.inv_sq_y=sy/denominator;
 ctx->current_cycle+=4;slot.occupied=true;return &v;
}
// Explicit tolerance applies only to floating-point derived display values.
constexpr bool near(double a,double b) noexcept {
 const double d=a-b;return d>=-1e-12&&d<=1e-12;
}
constexpr bool D01() noexcept {
 SLOT s;return s.symbolic_address==-12401244LL&&!s.occupied;
}
constexpr bool D02() noexcept {
 CascadeContext c{100,100};SLOT s;Vec9a h{};h.z=4;h.x=2;h.y=3;
 const auto* p=COSMICIK(&c,s,&h,5,3,4);
 return p&&p==&s.value.base&&p->B==p&&p->z==4.5&&p->x==2.5&&p->y==3.5&&
 p->x2==6.25&&p->y2==12.25&&p->x1==2.5&&p->y1==3.5;
}
constexpr bool D03() noexcept {
 CascadeContext c{100,108};SLOT s;
 const auto* p=COSMICIK(&c,s,nullptr,1,2,3);
 return p&&p->Q==9&&p->zQ==12&&p->b==3&&c.current_cycle==112&&c.start_cycle==100;
}
constexpr bool D04() noexcept {
 CascadeContext c{0,0};SLOT s;
 const auto* p=COSMICIK(&c,s,nullptr,3,1,2);
 // 1+9+1+4=15. Compare independently calculated ratios.
 return p&&near(s.value.inv_sq_z,3.0/15.0)&&near(s.value.inv_sq_x,1.0/15.0)&&near(s.value.inv_sq_y,2.0/15.0);
}
constexpr bool D05() noexcept {
 CascadeContext a{0,0},b{0,0};SLOT s,t;
 auto* p=COSMICIK(&a,s,nullptr,1,2,3);auto* q=COSMICIK(&b,t,nullptr,4,5,6);
 return p&&q&&p!=q&&p->B==p&&q->B==q&&p->z==1&&q->z==4&&a.current_cycle==4&&b.current_cycle==4;
}
constexpr bool D06() noexcept {
 CascadeContext c{0,0};SLOT s;auto* p=COSMICIK(&c,s,nullptr,1,2,3);
 return p&&!COSMICIK(&c,s,nullptr,4,5,6)&&c.current_cycle==4&&p->z==1&&p->B==p&&s.occupied;
}
constexpr bool D07() noexcept {
 CascadeContext c{2,1};SLOT s;
 return !COSMICIK(nullptr,s,nullptr,1,2,3)&&!COSMICIK(&c,s,nullptr,1,2,3)&&
 c.current_cycle==1&&!s.occupied&&s.value.base.B==nullptr;
}
constexpr bool D08() noexcept {
 CascadeContext c{0,~CycleTick{0}-3};SLOT s;
 if(COSMICIK(&c,s,nullptr,1,2,3)||s.occupied||c.current_cycle!=~CycleTick{0}-3)return false;
 c.current_cycle=~CycleTick{0}-4;
 const auto* p=COSMICIK(&c,s,nullptr,1,2,3);
 return p&&p->zQ==~CycleTick{0}&&c.current_cycle==~CycleTick{0};
}
constexpr bool D09() noexcept {
 CascadeContext c{0,0};SLOT s;Vec9a h{};h.z=1000001;
 if(COSMICIK(&c,s,&h,1,2,3)||COSMICIK(&c,s,nullptr,1000001,2,3)||s.occupied||c.current_cycle)return false;
 auto* p=COSMICIK(&c,s,nullptr,-1,2,3);
 if(!p)return false;
 p->expire_glints();
 return p->x1==0&&p->y1==0&&p->x==2&&p->y==3&&p->z==-1&&p->B==p;
}
static_assert(D01());static_assert(D02());static_assert(D03());
static_assert(D04());static_assert(D05());static_assert(D06());
static_assert(D07());static_assert(D08());static_assert(D09());
constexpr bool VERIFY() noexcept {
 CascadeContext c{100,100};SLOT s;Vec9a h{};h.z=4;h.x=2;h.y=3;
 auto* p=COSMICIK(&c,s,&h,5,3,4);
 if(!p||p!=&s.value.base||p->B!=p||s.symbolic_address!=-12401244LL||
 p->z!=4.5||p->x!=2.5||p->y!=3.5||p->Q!=1||p->zQ!=4||p->b!=3||c.current_cycle!=104)return false;
 if(COSMICIK(&c,s,&h,5,3,4)||c.current_cycle!=104)return false;
 CascadeContext d{100,100};SLOT t;
 auto* q=COSMICIK(&d,t,&h,5,3,4);
 return q&&q!=p&&q->B==q&&d.current_cycle==104&&p->B==p;
}
static_assert(VERIFY());
constexpr bool NEGATIVE() noexcept {
 SLOT s;CascadeContext c{0,~CycleTick{0}};
 return !COSMICIK(&c,s,nullptr,1,2,3)&&!s.occupied&&
 !COSMICIK(nullptr,s,nullptr,1,2,3);
}
static_assert(NEGATIVE());
struct ORG final{};struct IMP final{};struct INT final{static constexpr bool VERIFY() noexcept{return ::SWE::DONBASS::VERIFY()&&NEGATIVE();}};
using LOCAL=::SWE::nullRPC<ORG,IMP,INT>;
static_assert(LOCAL::VERIFY());
inline constexpr bool JIT=false, CACHE_PLACEMENT_VERIFIED=false, NATIVE_QUALIFIED=false;
}
