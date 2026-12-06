/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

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
 SLOT()=default;
 SLOT(const SLOT&)=delete; SLOT& operator=(const SLOT&)=delete;
};
constexpr bool bounded(double v) noexcept {return v>=-1000000.0&&v<=1000000.0;}
constexpr double inv_sq_law(double value,double radius) noexcept {
 return value/(1.0+radius*radius);
}
constexpr Vec9a* COSMICIK(CascadeContext* ctx,SLOT& slot,const Vec9a* hypothetical,double z,double x,double y) noexcept {
 if(!ctx||slot.occupied||ctx->current_cycle<ctx->start_cycle||ctx->current_cycle>~CycleTick{0}-4||
 !bounded(z)||!bounded(x)||!bounded(y))return nullptr;
 const double hz=hypothetical?hypothetical->z:z,hx=hypothetical?hypothetical->x:x,hy=hypothetical?hypothetical->y:y;
 if(!bounded(hz)||!bounded(hx)||!bounded(hy))return nullptr;
 const double sz=inv_sq_law(z+hz,1),sx=inv_sq_law(x+hx,1),sy=inv_sq_law(y+hy,1);
 const auto q=ctx->current_cycle-ctx->start_cycle+1;
 auto& v=slot.value.base;
 v={sx,sy*sy,sx*sx,q,sy,sx,sy,sz,q+3,3,nullptr};v.bind_self();
 // r^2 is already squared; do not square it again.
 const double denominator=1+sz*sz+sx*sx+sy*sy;
 slot.value.inv_sq_z=sz/denominator;slot.value.inv_sq_x=sx/denominator;slot.value.inv_sq_y=sy/denominator;
 ctx->current_cycle+=4;slot.occupied=true;return &v;
}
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
