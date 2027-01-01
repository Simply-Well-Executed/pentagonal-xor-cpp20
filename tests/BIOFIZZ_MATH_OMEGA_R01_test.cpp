/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#if !defined(_MSC_VER) || defined(__clang__) || !defined(_WIN32) || \
 (!defined(_M_IX86) && !defined(_M_X64)) || !defined(_MSVC_LANG) || _MSVC_LANG < 202002L
#error Native Windows MSVC C++20 required
#endif
#include "../shared/BIOFIZZ/BIOFIZZ_OMEGA_BRIDGE_R01.hpp"
namespace {
namespace B=SWE::BIOFIZZ::OMEGA_BRIDGE_R01;
namespace M=B::M;namespace L=B::L;
using W=M::W;using U=M::U;using Unit=M::Unit;
constexpr bool same(M::Ratio a,M::Ratio b) noexcept {return a.n==b.n&&a.d==b.d;}
constexpr bool same(const M::WorkingOmega& a,const M::WorkingOmega& b) noexcept {
 return a.unit==b.unit&&same(a.source,b.source)&&same(a.degrees,b.degrees)&&
 same(a.pi_multiple,b.pi_multiple)&&same(a.quarts,b.quarts)&&
 same(a.phase8,b.phase8)&&same(a.phase16,b.phase16);
}
constexpr bool same(M::Trig a,M::Trig b) noexcept {
 return a.state==b.state&&a.sine.sign==b.sine.sign&&a.sine.form==b.sine.form&&
 a.cosine.sign==b.cosine.sign&&a.cosine.form==b.cosine.form&&a.tangent==b.tangent;
}
constexpr bool equivalent(M::Ratio a,M::Ratio b) noexcept {
 // Only used for small bounded test inputs.
 return a.d>0LL&&b.d>0LL&&a.n*b.d==b.n*a.d;
}
constexpr bool degrees(W d) noexcept {
 M::WorkingOmega a{},b{},c{};
 if(!M::working_omega(Unit::degrees,{d,1LL},a)||
 !M::working_omega(Unit::pi_multiple,a.pi_multiple,b)||
 !M::working_omega(Unit::quart,a.quarts,c))return false;
 W g=d;while(g<0LL)g+=360LL;while(g>=360LL)g-=360LL;
 W h=d;while(h<0LL)h+=720LL;while(h>=720LL)h-=720LL;
 return same(a.source,{d,1LL})&&a.unit==Unit::degrees&&
 same(a.degrees,{d,1LL})&&equivalent(a.pi_multiple,{d,180LL})&&
 equivalent(a.quarts,{d,45LL})&&equivalent(a.phase8,{g,45LL})&&
 equivalent(a.phase16,{h,45LL})&&same(a.degrees,b.degrees)&&same(a.degrees,c.degrees)&&
 same(a.pi_multiple,b.pi_multiple)&&same(a.pi_multiple,c.pi_multiple)&&
 same(a.quarts,b.quarts)&&same(a.quarts,c.quarts)&&same(a.phase8,b.phase8)&&
 same(a.phase8,c.phase8)&&same(a.phase16,b.phase16)&&same(a.phase16,c.phase16);
}
constexpr bool grid() noexcept {
 constexpr W s[8]={0LL,1LL,1LL,1LL,0LL,-1LL,-1LL,-1LL};
 constexpr W c[8]={1LL,1LL,0LL,-1LL,-1LL,-1LL,0LL,1LL};
 constexpr U sf[8]={0ULL,2ULL,1ULL,2ULL,0ULL,2ULL,1ULL,2ULL};
 constexpr U cf[8]={1ULL,2ULL,0ULL,2ULL,1ULL,2ULL,0ULL,2ULL};
 constexpr W tangent[8]={0LL,1LL,0LL,-1LL,0LL,1LL,0LL,-1LL};
 for(W q=-16LL;q<=16LL;++q){
  const W k=(q+16LL)%8LL;M::Trig t{};
  if(!M::trig(Unit::quart,{q,1LL},t)||t.sine.sign!=s[k]||
    t.cosine.sign!=c[k]||U(t.sine.form)!=sf[k]||U(t.cosine.form)!=cf[k]||
    t.state!=(c[k]==0LL?M::TrigState::pole:M::TrigState::exact)||
    t.tangent!=tangent[k])return false;
 }
 return true;
}
constexpr bool controls() noexcept {
 M::WorkingOmega w{};
 if(!M::working_omega(Unit::degrees,{45LL,2LL},w)||
 !same(w.pi_multiple,{1LL,8LL})||!same(w.quarts,{1LL,2LL}))return false;
 if(!M::working_omega(Unit::degrees,{-45LL,2LL},w)||
 !same(w.phase8,{15LL,2LL})||!same(w.phase16,{31LL,2LL}))return false;
 if(!M::working_omega(Unit::pi_multiple,{M::MAX_N,1LL},w)||
 !same(w.degrees,{180000000000000LL,1LL}))return false;
 if(!M::working_omega(Unit::degrees,{1LL,M::MAX_D},w)||
 !same(w.pi_multiple,{1LL,180000000000LL}))return false;
 if(!M::working_omega(Unit::quart,{-M::MAX_N,1LL},w)||
 !same(w.degrees,{-45000000000000LL,1LL}))return false;
 const auto seed=w;
 if(M::working_omega(Unit::degrees,{0LL,0LL},w)||!same(w,seed)||
 M::working_omega(Unit::degrees,{0LL,-1LL},w)||!same(w,seed)||
 M::working_omega(Unit::degrees,{M::MAX_N+1LL,1LL},w)||!same(w,seed)||
 M::working_omega(Unit::degrees,{-M::MAX_N-1LL,1LL},w)||!same(w,seed)||
 M::working_omega(Unit::degrees,{1LL,M::MAX_D+1LL},w)||!same(w,seed)||
 M::working_omega(Unit{}, {1LL,1LL},w)||!same(w,seed))return false;
 M::Trig t{};
 if(!M::trig(Unit::degrees,{90LL,1LL},t)||t.state!=M::TrigState::pole)return false;
 const auto ts=t;
 if(M::trig(Unit::quart,{1LL,0LL},t)||!same(t,ts))return false;
 return M::trig(Unit::degrees,{30LL,1LL},t)&&t.state==M::TrigState::off_grid;
}
constexpr bool bridge() noexcept {
 B::RouteWitness w{};B::RouteRequest r{101ULL,102ULL,L::Wireless::n,L::Wireless::g,Unit::degrees,{45LL,1LL}};
 if(!B::route_orientation(r,w)||w.route.derived!=L::Wireless::a||w.route.numeric_defined||
 !same(w.orientation.quarts,{1LL,1LL})||w.trig.state!=M::TrigState::exact||w.trig.tangent!=1LL)return false;
 r.to=L::Wireless::b;r.angle={720LL,1LL};
 if(!B::route_orientation(r,w)||w.route.derived!=L::Wireless::ac||w.route.numeric_defined||
 !same(w.orientation.quarts,{16LL,1LL})||!same(w.orientation.phase16,{0LL,1LL}))return false;
 const auto seed=w;r.angle_source=r.route_source;
 if(B::route_orientation(r,w)||!same(w.orientation,seed.orientation)||!same(w.trig,seed.trig)||
 w.source.angle_source!=seed.source.angle_source||w.route.derived!=seed.route.derived)return false;
 r.angle_source=102ULL;r.from=L::Wireless::g;
 if(B::route_orientation(r,w)||!same(w.orientation,seed.orientation))return false;
 r.from=L::Wireless::n;r.angle.d=0LL;
 if(B::route_orientation(r,w)||!same(w.orientation,seed.orientation))return false;
 W inside=0LL;
 for(W radius=0LL;radius<=7LL;++radius)for(W x=1LL;x<=15LL;++x){
  B::LayoutWitness a{};const W t=x-8LL;
  if(!B::layout(x,radius,a)||a.aperture.point.slot!=x||
    a.aperture.point.ordinate!=t*t||!same(a.angle.quarts,{t,1LL})||
    !same(a.angle.degrees,{45LL*t,1LL})||
    a.aperture.inside!=(x>=8LL-radius&&x<=8LL+radius))return false;
  if(a.aperture.inside)++inside;
 }
 B::LayoutWitness a{};
 if(!B::layout(8LL,0LL,a))return false;
 const auto as=a;
 return inside==64LL&&!B::layout(0LL,0LL,a)&&!B::layout(8LL,8LL,a)&&
 same(a.angle,as.angle)&&same(a.trig,as.trig)&&a.aperture.point.slot==8LL;
}
static_assert(degrees(-720LL)&&degrees(-45LL)&&degrees(0LL)&&degrees(45LL)&&degrees(360LL)&&degrees(720LL));
static_assert(grid()&&controls()&&bridge());
static_assert(M::RELEASE_HOLD&&!M::NATIVE_QUALIFIED&&B::RELEASE_HOLD&&!B::PHYSICAL_PHASE_DEFINED);
}
int main(){
 volatile W start=-720LL;
 const W first=start;
 if(first< -720LL||first>720LL)return 2;
 for(W k=0LL;k<=1440LL;++k){
  const W d=(first+720LL+k)%1441LL-720LL;
  if(!degrees(d))return 1;
 }
 return grid()&&controls()&&bridge()?0:1;
}
