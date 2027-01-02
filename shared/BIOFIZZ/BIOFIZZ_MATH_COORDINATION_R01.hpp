/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "BIOFIZZ_MATH_OMEGA_R01.hpp"
// Bounded exact geometry. No rendering, device I/O, RF or optical measurement.
namespace SWE::BIOFIZZ::MATH_COORDINATION_R01 {
namespace O=MATH_OMEGA_R01;
using W=O::W;using U=O::U;using Ratio=O::Ratio;
static_assert(sizeof(W)==8&&sizeof(U)==8);
inline constexpr W LIMIT=100LL;
constexpr bool coordinate(W x) noexcept {return x>=-LIMIT&&x<=LIMIT;}
constexpr bool positive(W x) noexcept {return x>=1LL&&x<=LIMIT;}
struct V3 {W x{},y{},z{};};
// Exact 2D direction, signed cosine and sine over common positive denominator.
struct Direction {W c{},s{},d{};};
constexpr bool direction(Direction a) noexcept {
 return a.d>=1LL&&a.d<=10LL&&a.c>=-a.d&&a.c<=a.d&&a.s>=-a.d&&a.s<=a.d&&
 a.c*a.c+a.s*a.s==a.d*a.d;
}
enum class Jig:U {standard=1ULL,slow=2ULL,fast=3ULL};
struct Triangle {Jig jig{};W known{};Direction angle{};Ratio adjacent{},opposite{},hypotenuse{};};
// STANDARD/SLOW known hypotenuse; FAST known adjacent. Acute angles only.
constexpr bool triangle(Jig jig,W known,Direction a,Triangle& out) noexcept {
 if(!positive(known)||!direction(a)||a.c<=0LL||a.s<=0LL)return false;
 Triangle t{jig,known,a};
 switch(jig){
 case Jig::standard:case Jig::slow:
  t.adjacent={known*a.c,a.d};t.opposite={known*a.s,a.d};t.hypotenuse={known,1LL};break;
 case Jig::fast:
  t.adjacent={known,1LL};t.opposite={known*a.s,a.c};t.hypotenuse={known*a.d,a.c};break;
 default:return false;
 }
 out=t;return true;
}
struct Cube {W face_diagonal{};Ratio edge_squared{},body_diagonal_squared{},face_area{};};
// edge = positive sqrt(edge_squared); volume = edge_squared * edge (symbolic).
constexpr bool perspective(W diagonal,Cube& out) noexcept {
 if(!positive(diagonal))return false;
 const W d2=diagonal*diagonal;out={diagonal,{d2,2LL},{3LL*d2,2LL},{d2,2LL}};return true;
}
// Half angle and earlier 2/9/6 harmonic experiment are distinct operations.
enum class Form:U {zero=0ULL,one=1ULL,root2_half=2ULL,small=3ULL,large=4ULL,
 root2_minus_one=5ULL,root2_plus_one=6ULL};
struct Exact {W sign{};Form form{};};
struct HalfAngle {W source_quarts{};O::WorkingOmega angle{};Exact sine{},cosine{},tangent{};bool pole{};};
constexpr bool half_angle(W q,HalfAngle& out) noexcept {
 if(q< -1000000LL||q>1000000LL)return false;
 HalfAngle h{};h.source_quarts=q;
 if(!O::working_omega(O::Unit::quart,{q,2LL},h.angle))return false;
 W k=q%16LL;if(k<0LL)k+=16LL;
 constexpr Exact s[16]={{0LL,Form::zero},{1LL,Form::small},{1LL,Form::root2_half},
 {1LL,Form::large},{1LL,Form::one},{1LL,Form::large},{1LL,Form::root2_half},{1LL,Form::small},
 {0LL,Form::zero},{-1LL,Form::small},{-1LL,Form::root2_half},{-1LL,Form::large},
 {-1LL,Form::one},{-1LL,Form::large},{-1LL,Form::root2_half},{-1LL,Form::small}};
 h.sine=s[k];h.cosine=s[(k+4LL)%16LL];h.pole=h.cosine.sign==0LL;
 if(!h.pole&&h.sine.sign!=0LL){
  const W m=k%8LL;
  h.tangent={h.sine.sign*h.cosine.sign,(m==1LL||m==7LL)?Form::root2_minus_one:
   (m==3LL||m==5LL)?Form::root2_plus_one:Form::one};
 }
 out=h;return true;
}
struct RadicalSum {W unit{},root2_half{};};
struct Harmonics {W source_quarts{};O::Trig samples[3]{};RadicalSum sine{},cosine{};bool denominator_zero{},numerator_zero{};};
constexpr bool harmonics(W q,Harmonics& out) noexcept {
 if(q< -1000000LL||q>1000000LL)return false;
 Harmonics h{};h.source_quarts=q;constexpr W multipliers[3]={2LL,9LL,6LL};
 for(U i=0ULL;i<3ULL;++i){
  if(!O::trig(O::Unit::quart,{q*multipliers[i],1LL},h.samples[i]))return false;
  const auto s=h.samples[i].sine,c=h.samples[i].cosine;
  if(s.form==O::Form::unit)h.sine.unit+=s.sign;
  if(s.form==O::Form::radical)h.sine.root2_half+=s.sign;
  if(c.form==O::Form::unit)h.cosine.unit+=c.sign;
  if(c.form==O::Form::radical)h.cosine.root2_half+=c.sign;
 }
 h.denominator_zero=h.cosine.unit==0LL&&h.cosine.root2_half==0LL;
 h.numerator_zero=h.sine.unit==0LL&&h.sine.root2_half==0LL;
 out=h;return true;
}
// Cone local jacket and quartic witness; all length coordinates share units.
struct Cone {V3 point{};Ratio slope{};W range{},quadratic{},quartic{};Ratio volume_over_pi{};bool forward{},covered{};};
constexpr bool slope(Ratio s) noexcept {return s.n>=1LL&&s.n<=10LL&&s.d>=1LL&&s.d<=10LL&&s.n<=s.d;}
constexpr bool cone(V3 p,Ratio s,W range,Cone& out) noexcept {
 if(!coordinate(p.x)||!coordinate(p.y)||!coordinate(p.z)||!slope(s)||!positive(range))return false;
 const W n2=s.n*s.n,d2=s.d*s.d;
 const W q=d2*(p.x*p.x+p.y*p.y)-n2*p.z*p.z;
 const bool f=p.z>0LL&&p.z<=range;
 out={p,s,range,q,q*q,{n2*range*range*range,3LL*d2},f,f&&q<=0LL};return true;
}
// FREE-PTZ: exact signed pan/tilt direction ratios, zoom slope, axial range.
// world displacement from PEACH; no physical antenna gain inferred.
struct PTZ {Direction pan{},tilt{};Ratio zoom{};W range{};};
struct Projection {PTZ source{};V3 point{},axis_n{};W axis_d{},depth_n{},quadratic{};bool forward{},covered{};};
constexpr bool project(PTZ in,V3 p,Projection& out) noexcept {
 if(!direction(in.pan)||!direction(in.tilt)||!slope(in.zoom)||!positive(in.range)||
 !coordinate(p.x)||!coordinate(p.y)||!coordinate(p.z))return false;
 const W d=in.pan.d*in.tilt.d;
 const V3 a{in.pan.c*in.tilt.c,in.pan.s*in.tilt.c,in.tilt.s*in.pan.d};
 const W k=p.x*a.x+p.y*a.y+p.z*a.z;
 const W norm=p.x*p.x+p.y*p.y+p.z*p.z;
 const W n2=in.zoom.n*in.zoom.n,d2=in.zoom.d*in.zoom.d;
 const W q=d2*norm*d*d-(d2+n2)*k*k;
 const bool f=k>0LL&&k<=in.range*d;
 out={in,p,a,d,k,q,f,f&&q<=0LL};return true;
}
// Ideal plane mirror at axial distance H. slope t=tan(mirror tilt), |t|<1.
// Return displacement = 2H*t/(1-t^2); return path = H*(1+t^2)/(1-t^2).
struct Reflection {W distance{},aperture{};Ratio tilt_slope{},offset{},return_path{},roundtrip_seconds{};
 W jacket{};bool spatial_catch{};};
inline constexpr W VACUUM_C=299792458LL;
constexpr bool reflect(W h,W aperture,Ratio t,Reflection& out) noexcept {
 if(!positive(h)||!positive(aperture)||t.d<1LL||t.d>100LL||t.n<=-t.d||t.n>=t.d)return false;
 const W n2=t.n*t.n,d2=t.d*t.d,d=d2-n2;
 const W x=2LL*h*t.n*t.d,r=aperture*d;
 const W q=x*x-r*r;
 out={h,aperture,t,{x,d},{h*(d2+n2),d},{2LL*h*d2,d*VACUUM_C},q,q<=0LL};
 return true;
}
inline constexpr bool NATIVE_QUALIFIED=false,RELEASE_HOLD=true;
}
