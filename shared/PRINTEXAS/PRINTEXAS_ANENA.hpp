// SPDX-License-Identifier: 0BSD
#pragma once
#include "../RULER.hpp"
#include "../SCANNINGSTAR.hpp"
#include "PRINTEXAS_HYPERNION.hpp"
namespace PRINTEXAS::anena {
namespace R=SWE::physical_sciences::RULER;
namespace B=GLONASS::SCANNINGSTAR;
namespace H=PRINTEXAS::HYPERNION;
using U=unsigned long long;using S=long long;
// Educational co-pilot display ONLY. No operational flight or control API.
// Five lateral faces and one pentagonal base; I precedes interpretation.
enum class FACE:unsigned {FASTPI=1,ZED,CALCI,CALCU,RULER};
struct TRIANGLE {FACE face;unsigned a,b,apex;};
inline constexpr TRIANGLE FACES[5]={
 {FACE::FASTPI,0,1,5},{FACE::ZED,1,2,5},{FACE::CALCI,2,3,5},
 {FACE::CALCU,3,4,5},{FACE::RULER,4,0,5}};
inline constexpr U LIMIT=1000000000ULL;
// Explicit QIII unit-circle witness: sine=-n/d, cosine=-sqrt(d*d-n*n)/d.
// This is a symbolic input, not an angle measurement or a pi computation.
struct ZED_FRAME {U i{},source{},revision{},protocol{},n{},d{};};
struct ZED_WITNESS {U x_squared{},y_squared{},radius_squared{};};
constexpr bool zed(const ZED_FRAME& f,ZED_WITNESS& out) noexcept {
 if(!f.i||!f.source||!f.revision||!f.protocol||!f.n||f.n>=f.d||f.d>LIMIT)return false;
 const U y=f.n*f.n,r=f.d*f.d;out={r-y,y,r};return true;
}
// Keep P and Q signed with a common denominator 2*d.
// Exact numerator uses the selected numerical baseline 3, not a conversion
// of an angle into a length or an actual mathematical constant pi.
struct CALCI_TRACE {S p{},q{},difference{},numerator{};U denominator{};};
constexpr bool calci(const ZED_FRAME& f,CALCI_TRACE& out) noexcept {
 ZED_WITNESS z{};if(!zed(f,z))return false;
 const S p=-3*S(f.n),q=-9*S(f.n),diff=p-q;
 out={p,q,diff,6*S(f.d)+diff,2*f.d};return true;
}
constexpr bool calcu(const ZED_FRAME& f,const CALCI_TRACE& a,REDUX::Ratio& out) noexcept {
 ZED_WITNESS z{};if(!zed(f,z))return false;
 if(a.denominator!=2*f.d||a.p!=-3*S(f.n)||a.q!=-9*S(f.n)||
    a.difference!=6*S(f.n)||a.numerator!=6*S(f.d+f.n))return false;
 const auto direct=REDUX::fraction(3*(f.d+f.n),f.d);
 const auto staged=REDUX::fraction(U(a.numerator),a.denominator);
 if(direct.status!=REDUX::Status::ok||staged.status!=REDUX::Status::ok||
 direct.numerator!=staged.numerator||direct.denominator!=staged.denominator)return false;
 out=direct;return true;
}
constexpr bool ruler(const ZED_FRAME& f,const REDUX::Ratio& candidate,R::VALUE& out) noexcept {
 if(candidate.status!=REDUX::Status::ok||candidate.negative||!candidate.denominator)return false;
 R::VALUE v{candidate,R::UNIT::RATIO,{},R::KIND::SYMBOLIC,f.source,f.protocol,0,0};
 if(!R::VALID(v))return false;out=v;return true;
}
// Two separately named decorative UZUMAKI wing paths. Phospholipid-tail
// and oxygen terms are design motifs, not molecular structures or lift.
enum class WING:unsigned {LEFT=1,RIGHT};
struct POINT {int x{},y{};};
struct WING_PATH {WING side;POINT points[5];};
inline constexpr WING_PATH WINGS[2]={
 {WING::LEFT,{{-1,0},{-2,1},{-3,1},{-3,2},{-4,3}}},
 {WING::RIGHT,{{1,0},{2,1},{3,1},{3,2},{4,3}}}};
struct RESULT {ZED_FRAME frame{};ZED_WITNESS z{};CALCI_TRACE trace{};R::VALUE measured{};H::MODEL review{};};
constexpr bool compose(const ZED_FRAME& f,const H::MODEL& review,RESULT& out) noexcept {
 RESULT w{};w.frame=f;w.review=review;
 REDUX::Ratio v{};
 const bool z=zed(f,w.z);
 const bool c=z&&calci(f,w.trace);
 const bool u=c&&calcu(f,w.trace,v);
 const bool fast=u&&v.status==REDUX::Status::ok;
 const bool r=fast&&ruler(f,v,w.measured);
 B::BOOLEANSTAR star;
 star.scan(0,fast);star.scan(1,z);star.scan(2,c);star.scan(3,u);star.scan(4,r);
 if(star.loopback0()!=B::STATE::PASS||!H::ready(review)||review.generation!=f.revision)return false;
 for(unsigned i=0;i<H::STATIONS;++i)if(review.station[i].p.revision!=f.revision)return false;
 out=w;return true;
}
// Structural HYPERNION witness checks do not authenticate reviewers.
inline constexpr bool PI_QUALIFIED=false;
inline constexpr bool FLIGHT_AUTHORIZED=false;
inline constexpr bool RELEASE_HOLD=true;
}
