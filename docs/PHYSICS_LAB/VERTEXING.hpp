// SPDX-License-Identifier: 0BSD
#pragma once
#include "COOKBOOK_QUALIFIED_ROUTES.hpp"
#include "../../shared/DONBASS.hpp"
namespace VERTEXING {
using U64=unsigned long long;
struct Point { long long x,y,z; };
struct Length { U64 value; bool valid; };
constexpr bool bounded(Point p) noexcept {
 return p.x>=-1000000000LL && p.x<=1000000000LL &&
 p.y>=-1000000000LL && p.y<=1000000000LL &&
 p.z>=-1000000000LL && p.z<=1000000000LL;
}
constexpr U64 magnitude(long long n) noexcept {
 return n<0?static_cast<U64>(-(n+1))+1:static_cast<U64>(n);
}
constexpr Length segment(Point a,Point b) noexcept {
 if(!bounded(a)||!bounded(b)) return {};
 return {magnitude(a.x-b.x)+magnitude(a.y-b.y)+magnitude(a.z-b.z),true};
}
struct Route { Point points[9]; unsigned count; };
constexpr Length length(const Route& r) noexcept {
 if(r.count<2||r.count>9) return {};
 U64 n=0;
 for(unsigned i=1;i<r.count;++i){
  const auto s=segment(r.points[i-1],r.points[i]);
  if(!s.valid||s.value>~0ULL-n) return {};
  n+=s.value;
 }
 return {n,true};
}
inline constexpr Point vertices[9]={{500,0,0},{500,100,0},
 {500,100,100},{500,0,100},{500,-100,100},{500,-100,0},
 {500,-100,-100},{500,0,-100},{500,100,-100}};
constexpr Route reference(unsigned v,bool reverse=false) noexcept {
 if(v>=9) return {};
 return {{reverse?Point{1000,0,0}:Point{0,0,0},vertices[v],
 reverse?Point{0,0,0}:Point{1000,0,0}},3};
}
struct Recipe { unsigned vertex; COOKBOOK_QUALIFIED::Recipe signal; };
constexpr bool eligible(Recipe r) noexcept {
 const auto d=static_cast<unsigned>(r.signal.direction);
 if(d>=10||r.signal.observer!=(d==9?32u:23u)) return false;
 const auto tx=length(reference(r.vertex)),rx=length(reference(r.vertex,true));
 return tx.valid&&rx.valid&&
 LIKEGETSLIKE::polar_reaches(r.signal.tx,2,1,tx.value,r.signal.tx_folds)&&
 LIKEGETSLIKE::polar_reaches(r.signal.rx,2,1,rx.value,r.signal.rx_folds);
}
struct Registry { Recipe entries[880]; unsigned count; bool valid; };
constexpr Registry generate() noexcept {
 Registry a{};
 for(unsigned v=0;v<9;++v)
 for(unsigned d=0;d<10;++d)
 for(unsigned t=0;t<2;++t)
 for(unsigned r=0;r<2;++r)
 for(unsigned f=0;f<3;++f)
 for(unsigned g=0;g<3;++g){
  Recipe x{v,{static_cast<COOKBOOK_QUALIFIED::Direction>(d),
   static_cast<LIKEGETSLIKE::Polarity>(t),static_cast<LIKEGETSLIKE::Polarity>(r),
   f,g,d==9?32u:23u}};
  if(eligible(x)){if(a.count>=880)return {};a.entries[a.count++]=x;}
 }
 a.valid=a.count==880;return a;
}
inline constexpr auto experimental=generate();
static_assert(length(reference(0)).value==1000);
static_assert(length(reference(1)).value==1200);
static_assert(length(reference(2)).value==1400);
static_assert(length(reference(2,true)).value==1400);
static_assert(!length(reference(9)).valid);
static_assert(experimental.valid&&experimental.count==880);
static_assert(COOKBOOK_QUALIFIED::active.count==160);

// VEC9A bridge: maintained DONBASS owns field order, timing and self-binding.
// The retired cousin_6ndy is provenance only; never include archive source.
// No floating-point result is converted into canonical integer geometry.
struct Cousin6DAM {
 Point canonical;
 ::SWE::DONBASS::SLOT slot;
 bool ready{};
 constexpr Cousin6DAM() noexcept=default;
 Cousin6DAM(const Cousin6DAM&)=delete;
 Cousin6DAM& operator=(const Cousin6DAM&)=delete;
 Cousin6DAM(Cousin6DAM&&)=delete;
 Cousin6DAM& operator=(Cousin6DAM&&)=delete;
};
constexpr bool bind_vec9a(Cousin6DAM& dst,Point p,
 ::SWE::DONBASS::CascadeContext& clock) noexcept {
 if(dst.ready||dst.slot.occupied||!bounded(p)||
 p.x< -1000000LL||p.x>1000000LL||
 p.y< -1000000LL||p.y>1000000LL||
 p.z< -1000000LL||p.z>1000000LL) return false;
 auto* v=::SWE::DONBASS::COSMICIK(&clock,dst.slot,nullptr,
 static_cast<double>(p.z),static_cast<double>(p.x),static_cast<double>(p.y));
 if(!v)return false;
 dst.canonical=p;dst.ready=true;return true;
}
struct ExactCousin { long long z,x,y; U64 denominator; bool valid; };
// Corrected maintained cousin kernel: coordinate / (1 + x*x+y*y+z*z).
// Common rational denominator retained, no rounding or truncation.
constexpr ExactCousin cousin_6dam(Point p) noexcept {
 if(!bounded(p))return {};
 const U64 x=magnitude(p.x),y=magnitude(p.y),z=magnitude(p.z);
 return {p.z,p.x,p.y,1+x*x+y*y+z*z,true};
}
constexpr bool verify_vec9a() noexcept {
 Cousin6DAM v{};::SWE::DONBASS::CascadeContext c{100,100};
 if(!bind_vec9a(v,{3,4,5},c))return false;
 const auto& b=v.slot.value.base;
 return b.B==&b && b.x==3 && b.y==4 && b.z==5 &&
 b.x2==9 && b.y2==16 && b.Q==1 && b.zQ==4 && b.b==3 &&
 c.current_cycle==104 && !bind_vec9a(v,{1,2,3},c);
}
static_assert(verify_vec9a());
static_assert(cousin_6dam({3,4,5}).denominator==51);
static_assert(cousin_6dam({-3,4,-5}).z==-5);
static_assert(!cousin_6dam({1000000001LL,0,0}).valid);
// 6DAM is a new local adapter name, not a recovered legacy identifier.
// The exact rational view and maintained floating-point witness are distinct.
// Coordinate units must be specified by each consuming physical model.

// Coordinates in dimensionless Manhattan cost units. Direction/observer
// labels are preserved but not yet geometric transforms. Independent TX/RX
// routes can be measured with length; physical propagation is not implied.
// Reach-only registry, not actual return qualification. No native build yet.
}
