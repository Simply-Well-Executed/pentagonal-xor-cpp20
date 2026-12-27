/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "ARRI_TPS_R29.hpp"
#include "../labs/MILLETSTONED/CALCI.hpp"
#include "../labs/MILLETSTONED/CALCU.hpp"
// R30: scoped D-phase, exact rational reference frame and exit preview.
namespace SWE::ARRI_RATIONAL_D_R30 {
namespace T=ARRI_TPS_R29;namespace B=T::B;namespace D=T::D;
using I=T::I;using U=T::U;using Result=T::Result;using Point=T::Coordinate;
enum class Phase:unsigned {TPS,TOPAZ,D_EXIT};
enum class Domain:unsigned {D1_ZED=1,D2_CALCU=2,D3_TOPAZ=3,D4_EXIT=4};
struct Rational {I n{};U d{};};
constexpr U gcd(U a,U b) noexcept {while(b){const U t=a%b;a=b;b=t;}return a;}
constexpr Rational ratio(I n,U d) noexcept {
 const U mag=static_cast<U>(n<0?-n:n),g=gcd(mag,d);
 return {n/static_cast<I>(g),d/g};
}
constexpr bool same(Rational a,Rational b) noexcept {return a.n==b.n&&a.d==b.d;}
constexpr bool same(Point a,Point b) noexcept {return a.x==b.x&&a.y==b.y&&a.z==b.z;}
constexpr bool bounded(I n) noexcept {return n>=-1004&&n<=1004;}
constexpr bool bounded(Point p) noexcept {return bounded(p.x)&&bounded(p.y)&&bounded(p.z);}
struct Frame {U source{},frame{},archive{};Point origin{};};
struct Witness {
 U source{};unsigned id{},parent=B::none;
 Point delta{};Rational x{},y{},z{},xy2{},zy2{},xyz2{};
};
struct Candidate {Frame frame{};Witness node[63]{};unsigned count{};bool reverse{};};
struct Receipt {
 Frame frame{};Domain domain[4]{};Phase phase=Phase::TPS;
 unsigned checked{},active{},retired{},custody{},edges{};
 bool shadow_required{},exit_authorized{},publish_authorized{},native_accepted{};
};
constexpr bool same(const Frame& a,const Frame& b) noexcept {
 return a.source==b.source&&a.frame==b.frame&&a.archive==b.archive&&same(a.origin,b.origin);
}
constexpr bool same(const Witness& a,const Witness& b) noexcept {
 return a.source==b.source&&a.id==b.id&&a.parent==b.parent&&same(a.delta,b.delta)&&
 same(a.x,b.x)&&same(a.y,b.y)&&same(a.z,b.z)&&same(a.xy2,b.xy2)&&
 same(a.zy2,b.zy2)&&same(a.xyz2,b.xyz2);
}
// ZED displacement fixes the frame before the calculations. The historic
// Sun-centered quadrant-three ZED function is not invoked or redefined.
constexpr bool witness(const T::Node& n,const Frame& f,Witness& out) noexcept {
 if(!f.source||!f.frame||!f.archive||n.source!=f.source||!n.id||n.id>63||
 !bounded(n.point)||!bounded(f.origin))return false;
 const milletstoned::Point o{f.origin.x,f.origin.y},p{n.point.x,n.point.y};
 const milletstoned::Point oz{f.origin.z,f.origin.y},pz{n.point.z,n.point.y};
 milletstoned::Point a{},b{};I xy{},zy{};
 if(!milletstoned::displacement(o,p,a)||!milletstoned::displacement(oz,pz,b)||
 a.y!=b.y||!milletstoned::calci(o,o,p,xy)||!milletstoned::calcu(oz,pz,zy))return false;
 const I x=a.x,y=a.y,z=b.x,xyz=xy+zy-y*y;
 if(xy!=x*x+y*y||zy!=z*z+y*y||xyz!=x*x+y*y+z*z||
 x+f.origin.x!=n.point.x||y+f.origin.y!=n.point.y||z+f.origin.z!=n.point.z)return false;
 out={n.source,n.id,n.parent,{x,y,z},ratio(x,1024),ratio(y,1024),ratio(z,1024),
 ratio(xy,1048576),ratio(zy,1048576),ratio(xyz,1048576)};return true;
}
constexpr Result propose(const B::Map& m,const D::Snapshot& s,const T::Request& req,
 Frame f,bool reverse,Candidate& out) noexcept {
 if(!B::valid(m)||!f.frame||!f.archive||f.source!=m.record[0].source||!bounded(f.origin))return Result::REJECTED;
 T::Active v{};const auto st=T::build(m,s,req,v);if(st!=Result::PASS)return st;
 Candidate c{};c.frame=f;c.count=v.count;c.reverse=reverse;
 for(unsigned i=0;i<v.count;++i)
  if(!witness(v.node[i],f,c.node[reverse?v.count-1-i:i]))return Result::HOLD;
 out=c;return Result::PASS;
}
// TOPAZ is a reversible orientation candidate; incomplete coverage cannot
// certify exit. Rebuild independently from inputs, do not trust flags.
constexpr Result verify(const B::Map& m,const D::Snapshot& s,const T::Request& req,
 Frame expected,const Candidate& c,unsigned budget,bool exit_requested,Receipt& out) noexcept {
 if(c.count!=63||!same(expected,c.frame)||budget>63)return Result::REJECTED;
 Candidate ref{};const auto st=propose(m,s,req,expected,false,ref);if(st!=Result::PASS)return st;
 Receipt r{};r.frame=expected;r.domain[0]=Domain::D1_ZED;r.domain[1]=Domain::D2_CALCU;
 r.domain[2]=Domain::D3_TOPAZ;r.domain[3]=Domain::D4_EXIT;
 for(unsigned i=0;i<budget;++i){
  if(!same(ref.node[i],c.node[c.reverse?62-i:i]))return Result::REJECTED;
  ++r.checked;
 }
 r.phase=budget?Phase::TOPAZ:Phase::TPS;
 r.active=63;r.retired=1;r.custody=64;r.edges=62;
 if(budget==63&&exit_requested){r.phase=Phase::D_EXIT;r.exit_authorized=true;out=r;return Result::PASS;}
 out=r;return Result::HOLD;
}
// Pure candidate/receipt only; no process termination, erase, publishing,
// authentication, or next-law authority. No historical SHADOW input.
inline constexpr bool ACCEPTED=false,RELEASE_HOLD=true;
}
