// SPDX-License-Identifier: 0BSD
#pragma once
#include "PRINTEXAS_ANENA_PI.hpp"
namespace PRINTEXAS::BANJO {
namespace A=PRINTEXAS::anena;
namespace P=A::PI_REVIEW;
namespace M=P::M;
using U=A::U;using S=A::S;
// Educational dimensionless coordinate display only. The two profiles
// retain distinct semantics. No position, heading, navigation or control.
// Z is underdetermined without a caller-selected norm and sign.
inline constexpr U GRID=100000000ULL,MAX_RADIUS=10*GRID;
enum class BRANCH:unsigned {UNSELECTED,POSITIVE,NEGATIVE};
struct RANGE {S lo{},hi{};};
struct INPUT {A::ZED_FRAME frame{};U radius_grid{};BRANCH branch{};};
struct RESULT {
 INPUT input{};A::ZED_WITNESS frame_witness{};A::CALCI_TRACE trace{};
 REDUX::Ratio fastpi{};M::INTERVAL longpi{};
 RANGE x{},y{},z{};U z2_lo{},z2_hi{};
};
constexpr U ceil_div(U n,U d) noexcept {return n/d+U(n%d!=0);}
constexpr U root(U n) noexcept {
 U lo=0,hi=MAX_RADIUS;
 while(lo<hi){const U m=lo+(hi-lo+1)/2;if(m*m<=n)lo=m;else hi=m-1;}
 return lo;
}
// X = FASTPI (SUPINE label), Y = LONGPI (ALPINE label).
// Preserve full source precision; outward-project onto a common grid.
// CALCI/CALCU are inherited, not replaced by new arithmetic authority.
constexpr bool solve(const INPUT& in,RESULT& out) noexcept {
 if(!in.radius_grid||in.radius_grid>MAX_RADIUS||
    (in.branch!=BRANCH::POSITIVE&&in.branch!=BRANCH::NEGATIVE))return false;
 RESULT v{};v.input=in;P::INTERVAL alternative{};
 if(!A::zed(in.frame,v.frame_witness)||!A::calci(in.frame,v.trace)||
    !A::calcu(in.frame,v.trace,v.fastpi)||!M::pi_bound(192,v.longpi)||
    !P::alternate(alternative))return false;
 constexpr S lift=S(M::SCALE/P::SCALE);
 if(v.longpi.lo>alternative.hi*lift||v.longpi.hi<alternative.lo*lift)return false;
 const U x=v.fastpi.numerator*GRID,d=v.fastpi.denominator;
 const U xl=x/d,xh=ceil_div(x,d);
 constexpr U shift=M::SCALE/GRID;
 const U yl=U(v.longpi.lo)/shift,yh=ceil_div(U(v.longpi.hi),shift);
 v.x={S(xl),S(xh)};v.y={S(yl),S(yh)};
 const U rr=in.radius_grid*in.radius_grid;
 const U maximum=xh*xh+yh*yh,minimum=xl*xl+yl*yl;
 // Reject if strictly positive depth cannot be certified for the
 // entire source enclosure; never clamp a negative radicand.
 if(rr<=maximum)return false;
 v.z2_lo=rr-maximum;v.z2_hi=rr-minimum;
 const U zl=root(v.z2_lo),zh0=root(v.z2_hi);
 const U zh=zh0+U(zh0*zh0!=v.z2_hi);
 v.z=in.branch==BRANCH::POSITIVE?RANGE{S(zl),S(zh)}:RANGE{-S(zh),-S(zl)};
 out=v;return true;
}
constexpr bool equal(RANGE a,RANGE b) noexcept {return a.lo==b.lo&&a.hi==b.hi;}
constexpr bool validate(const INPUT& in,const RESULT& v) noexcept {
 RESULT w{};if(!solve(in,w))return false;
 const auto& a=in.frame;const auto& b=v.input.frame;
 return a.i==b.i&&a.source==b.source&&a.revision==b.revision&&a.protocol==b.protocol&&
 a.n==b.n&&a.d==b.d&&in.radius_grid==v.input.radius_grid&&in.branch==v.input.branch&&
 v.frame_witness.x_squared==w.frame_witness.x_squared&&v.frame_witness.y_squared==w.frame_witness.y_squared&&
 v.frame_witness.radius_squared==w.frame_witness.radius_squared&&
 v.trace.p==w.trace.p&&v.trace.q==w.trace.q&&v.trace.difference==w.trace.difference&&
 v.trace.numerator==w.trace.numerator&&v.trace.denominator==w.trace.denominator&&
 v.fastpi.status==w.fastpi.status&&v.fastpi.negative==w.fastpi.negative&&
 v.fastpi.numerator==w.fastpi.numerator&&v.fastpi.denominator==w.fastpi.denominator&&
 v.longpi.lo==w.longpi.lo&&v.longpi.hi==w.longpi.hi&&
 equal(v.x,w.x)&&equal(v.y,w.y)&&equal(v.z,w.z)&&v.z2_lo==w.z2_lo&&v.z2_hi==w.z2_hi;
}
// Signed elevation register, distinct from the nonnegative Euclidean norm.
// R(h) = datum_norm + h / millimetres_per_tick in model grid ticks.
// This is an explicit caller-selected affine calibration, NOT geodesy.
// Every signed 64-bit millimetre elevation is representable, including
// subterra. Mapping/solvability is conditional on the calibration.
namespace ELEVATION {
struct INPUT {
 A::ZED_FRAME frame{};U datum_id{},datum_norm_grid{},millimetres_per_tick{};
 S height_mm{};BRANCH branch{};
};
enum class LAYER:unsigned {SUBTERRA,DATUM,ABOVE_DATUM};
constexpr LAYER layer(S h) noexcept {
 return h<0?LAYER::SUBTERRA:h>0?LAYER::ABOVE_DATUM:LAYER::DATUM;
}
constexpr U magnitude(S h) noexcept {
 return h<0?U(-(h+1))+1:U(h);
}
constexpr bool radius(const INPUT& in,RANGE& out) noexcept {
 if(!in.datum_id||!in.datum_norm_grid||in.datum_norm_grid>MAX_RADIUS||
    !in.millimetres_per_tick)return false;
 const U h=magnitude(in.height_mm),d=in.millimetres_per_tick;
 const U lo=h/d,hi=ceil_div(h,d),base=in.datum_norm_grid;
 // Outward integer enclosure; no implicit saturation or sign erasure.
 if(in.height_mm<0){
  if(hi>=base)return false;
  out={S(base-hi),S(base-lo)};
 }else{
  if(hi>MAX_RADIUS-base)return false;
  out={S(base+lo),S(base+hi)};
 }
 return true;
}
struct RESULT {
 INPUT input{};LAYER height_layer{};RANGE radius_grid{},z{};
 BANJO::RESULT lower{},upper{};
};
// Z is monotone in positive R for the positive branch; reversed for
// negative branch. Keep both endpoint certificates and full datum.
constexpr bool solve(const INPUT& in,RESULT& out) noexcept {
 RESULT v{};v.input=in;v.height_layer=layer(in.height_mm);
 if(!radius(in,v.radius_grid)||
 !BANJO::solve({in.frame,U(v.radius_grid.lo),in.branch},v.lower)||
 !BANJO::solve({in.frame,U(v.radius_grid.hi),in.branch},v.upper))return false;
 v.z=in.branch==BRANCH::POSITIVE?RANGE{v.lower.z.lo,v.upper.z.hi}:
 RANGE{v.upper.z.lo,v.lower.z.hi};
 out=v;return true;
}
constexpr bool validate(const INPUT& in,const RESULT& v) noexcept {
 RESULT w{};if(!solve(in,w))return false;
 const auto& a=in.frame;const auto& b=v.input.frame;
 return a.i==b.i&&a.source==b.source&&a.revision==b.revision&&a.protocol==b.protocol&&
 a.n==b.n&&a.d==b.d&&in.datum_id==v.input.datum_id&&
 in.datum_norm_grid==v.input.datum_norm_grid&&
 in.millimetres_per_tick==v.input.millimetres_per_tick&&
 in.height_mm==v.input.height_mm&&in.branch==v.input.branch&&
 v.height_layer==w.height_layer&&equal(v.radius_grid,w.radius_grid)&&equal(v.z,w.z)&&
 BANJO::validate(w.lower.input,v.lower)&&BANJO::validate(w.upper.input,v.upper);
}
}
inline constexpr bool FLIGHT_AUTHORIZED=false,RELEASE_HOLD=true;
}
