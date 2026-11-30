/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
// ALONZ: synthetic animation armature, not clinical anatomy or physical rigging.
namespace SWE::PHYSICS_LAB::ALONZ {
enum JOINT : unsigned { PELVIS, SPINE, NECK, HEAD,
 LEFT_SHOULDER, LEFT_ELBOW, LEFT_WRIST, LEFT_HAND,
 RIGHT_SHOULDER, RIGHT_ELBOW, RIGHT_WRIST, RIGHT_HAND,
 LEFT_HIP, LEFT_KNEE, LEFT_ANKLE, LEFT_FOOT,
 RIGHT_HIP, RIGHT_KNEE, RIGHT_ANKLE, RIGHT_FOOT, COUNT };
struct POINT { int x,y,z; };
struct BONE { unsigned parent; POINT offset; };
struct RIGGING { BONE bone[COUNT]; };
inline constexpr unsigned ROOT=COUNT;
// Synthetic integer units; x subject's right, y superior, z anterior.
// Anatomical standing reference, not measured population proportions.
inline constexpr RIGGING REFERENCE{{
 {ROOT,{0,0,0}}, {PELVIS,{0,4,0}}, {SPINE,{0,3,0}}, {NECK,{0,2,0}},
 {SPINE,{-3,2,0}}, {LEFT_SHOULDER,{0,-3,0}}, {LEFT_ELBOW,{0,-3,0}}, {LEFT_WRIST,{0,-1,0}},
 {SPINE,{3,2,0}}, {RIGHT_SHOULDER,{0,-3,0}}, {RIGHT_ELBOW,{0,-3,0}}, {RIGHT_WRIST,{0,-1,0}},
 {PELVIS,{-2,0,0}}, {LEFT_HIP,{0,-5,0}}, {LEFT_KNEE,{0,-5,0}}, {LEFT_ANKLE,{0,0,2}},
 {PELVIS,{2,0,0}}, {RIGHT_HIP,{0,-5,0}}, {RIGHT_KNEE,{0,-5,0}}, {RIGHT_ANKLE,{0,0,2}}
}};
constexpr bool BOUNDED(POINT p) noexcept {
 return p.x>=-1000&&p.x<=1000&&p.y>=-1000&&p.y<=1000&&p.z>=-1000&&p.z<=1000;
}
constexpr bool VALID(const RIGGING& r) noexcept {
 if(r.bone[0].parent!=ROOT)return false;
 for(unsigned i=0;i<COUNT;++i){
  const auto b=r.bone[i];
  if(!BOUNDED(b.offset))return false;
  if(i&&(b.parent!=REFERENCE.bone[i].parent||b.parent>=i||
     (!b.offset.x&&!b.offset.y&&!b.offset.z)))return false;
 }
 return true;
}
enum class TURN:unsigned { ZERO,QUARTER,HALF,THREE_QUARTERS };
struct POSE { TURN joint[COUNT]; };
constexpr POINT ROTATE(POINT p,unsigned t) noexcept {
 switch(t%4){case 1:return {-p.y,p.x,p.z};case 2:return {-p.x,-p.y,p.z};
 case 3:return {p.y,-p.x,p.z};default:return p;}
}
constexpr POINT ADD(POINT a,POINT b) noexcept {return {a.x+b.x,a.y+b.y,a.z+b.z};}
struct RIGGER { RIGGING source;POSE pose;POINT world[COUNT];unsigned orientation[COUNT];bool valid; };
constexpr RIGGER SOLVE(const RIGGING& r,const POSE& p) noexcept {
 RIGGER out{r,p,{},{},false};
 if(!VALID(r))return out;
 for(unsigned i=0;i<COUNT;++i)if(static_cast<unsigned>(p.joint[i])>3)return out;
 for(unsigned i=0;i<COUNT;++i){
  const auto local=static_cast<unsigned>(p.joint[i]);
  if(!i){out.world[i]=r.bone[i].offset;out.orientation[i]=local;continue;}
  const auto parent=r.bone[i].parent;
  out.world[i]=ADD(out.world[parent],ROTATE(r.bone[i].offset,out.orientation[parent]));
  out.orientation[i]=(out.orientation[parent]+local)%4;
 }
 out.valid=true;return out;
}
constexpr bool SAME(POINT a,POINT b) noexcept {return a.x==b.x&&a.y==b.y&&a.z==b.z;}
constexpr bool VERIFY(const RIGGER& r) noexcept {
 if(!r.valid)return false;
 const auto expected=SOLVE(r.source,r.pose);
 if(!expected.valid)return false;
 for(unsigned i=0;i<COUNT;++i)
  if(!SAME(expected.world[i],r.world[i])||expected.orientation[i]!=r.orientation[i])return false;
 return true;
}
}
namespace SWE::PHYSICS_LAB::APEX_CRYSTAL {
enum class STATUS:unsigned { HOLD,PASS,FAIL };
constexpr STATUS RECONCILE(STATUS a,STATUS b) noexcept {
 if(a==STATUS::FAIL||b==STATUS::FAIL)return STATUS::FAIL;
 return a==STATUS::PASS&&b==STATUS::PASS?STATUS::PASS:STATUS::HOLD;
}
struct PYRAMID { STATUS evidence=STATUS::HOLD; };
struct PYRAMID2 { PYRAMID left,right; constexpr STATUS VERIFY() const noexcept {
 return RECONCILE(left.evidence,right.evidence); } };
struct PYRAMID4 { PYRAMID2 left,right; constexpr STATUS VERIFY() const noexcept {
 return RECONCILE(left.VERIFY(),right.VERIFY()); } };
struct SHARK { PYRAMID4 foundation;STATUS independent=STATUS::HOLD;
 constexpr STATUS VERIFY() const noexcept {return RECONCILE(foundation.VERIFY(),independent);} };
}

namespace SWE::PHYSICS_LAB::APEX_CRYSTAL {
using PYRAMID1=PYRAMID;
struct PYRAMID3 {
 PYRAMID first,second,third;
 constexpr STATUS VERIFY() const noexcept {
  return RECONCILE(RECONCILE(first.evidence,second.evidence),third.evidence);
 }
};
constexpr STATUS VERIFY(PYRAMID1 p) noexcept {return RECONCILE(p.evidence,STATUS::PASS);}
constexpr STATUS VERIFY(PYRAMID2 p) noexcept {return p.VERIFY();}
constexpr STATUS VERIFY(PYRAMID3 p) noexcept {return p.VERIFY();}
constexpr STATUS VERIFY(PYRAMID4 p) noexcept {return p.VERIFY();}
template<class P> struct PAIRED {P left,right;};
using PYRAMID1_PAIR=PAIRED<PYRAMID1>;
using PYRAMID2_PAIR=PAIRED<PYRAMID2>;
using PYRAMID3_PAIR=PAIRED<PYRAMID3>;
using PYRAMID4_PAIR=PAIRED<PYRAMID4>;
template<class P> constexpr STATUS VERIFY(PAIRED<P> p) noexcept {
 return RECONCILE(VERIFY(p.left),VERIFY(p.right));
}
struct PYRAMID0 {PYRAMID1 first;PYRAMID2 second;PYRAMID3 third;PYRAMID4 fourth;};
constexpr STATUS VERIFY(PYRAMID0 p) noexcept {
 return RECONCILE(RECONCILE(VERIFY(p.first),VERIFY(p.second)),
                  RECONCILE(VERIFY(p.third),VERIFY(p.fourth)));
}
struct SHARK0 {PYRAMID0 foundation;STATUS independent=STATUS::HOLD;};
constexpr STATUS VERIFY(SHARK0 s) noexcept {return RECONCILE(VERIFY(s.foundation),s.independent);}

using u32=unsigned int;
using u64=unsigned long long;
static_assert(sizeof(u32)==4&&sizeof(u64)==8);
enum class BASE_FORM {SQUARE,EQUILATERAL_RHOMBUS};
struct YIN {u32 width,height;};
struct YANG {u32 width;};
struct WANG {u32 total_clearance;};
struct THAILON {YANG yang;WANG wang;};
struct TEMO {THAILON foundation;BASE_FORM form;};
constexpr bool PING(TEMO t) noexcept {
 return t.foundation.yang.width>0&&t.foundation.wang.total_clearance>0&&
 (t.form==BASE_FORM::SQUARE||t.form==BASE_FORM::EQUILATERAL_RHOMBUS);
}
struct TING {YIN source;TEMO complement;};
constexpr bool VERIFY(TING t) noexcept {
 const auto w=t.complement.foundation.yang.width;
 return PING(t.complement)&&t.source.height>0&&w<t.source.width&&
 t.complement.foundation.wang.total_clearance==t.source.width-w;
}
template<class P> struct YIN_TEMO {P yin;TING temo;};
using PYRAMID1_TEMO=YIN_TEMO<PYRAMID1>;
using PYRAMID2_TEMO=YIN_TEMO<PYRAMID2>;
using PYRAMID3_TEMO=YIN_TEMO<PYRAMID3>;
using PYRAMID4_TEMO=YIN_TEMO<PYRAMID4>;
template<class P> constexpr STATUS VERIFY(YIN_TEMO<P> p) noexcept {
 return RECONCILE(VERIFY(p.yin),VERIFY(p.temo)?STATUS::PASS:STATUS::FAIL);
}
struct VARIANT {TING geometry;bool equivalent=false;};
constexpr bool QUALIFIED(VARIANT v) noexcept {return VERIFY(v.geometry)&&v.equivalent;}
constexpr bool SHARPER(VARIANT a,VARIANT b) noexcept {
 return QUALIFIED(a)&&QUALIFIED(b)&&a.geometry.complement.form==b.geometry.complement.form&&
 u64(a.geometry.complement.foundation.yang.width)*b.geometry.source.height<
 u64(b.geometry.complement.foundation.yang.width)*a.geometry.source.height;
}
struct OPTIMAL_RESULT {VARIANT selected;STATUS status;};
constexpr OPTIMAL_RESULT OPTIMAL(VARIANT a,VARIANT b) noexcept {
 if(!QUALIFIED(a)&&!QUALIFIED(b))return {a,STATUS::HOLD};
 if(!QUALIFIED(a))return {b,STATUS::PASS};
 if(!QUALIFIED(b))return {a,STATUS::PASS};
 if(a.geometry.source.width!=b.geometry.source.width||
 a.geometry.source.height!=b.geometry.source.height||
 a.geometry.complement.form!=b.geometry.complement.form)return {a,STATUS::HOLD};
 return {SHARPER(b,a)?b:a,STATUS::PASS};
}
}
namespace SWE::PHYSICS_LAB::ALONZ {
// Bounded software-rendering vector model. No hardware or material simulation.
struct VECTOR {double x,y,z;};
constexpr bool FINITE(VECTOR v) noexcept {
 return v.x>=-1000000&&v.x<=1000000&&v.y>=-1000000&&v.y<=1000000&&v.z>=-1000000&&v.z<=1000000;
}
constexpr double DOT(VECTOR a,VECTOR b) noexcept {return a.x*b.x+a.y*b.y+a.z*b.z;}
struct BiGamma {VECTOR incident,normal,reflected;bool valid;};
constexpr BiGamma SPOTLAMPING(VECTOR incident,VECTOR normal) noexcept {
 if(!FINITE(incident)||!FINITE(normal)||DOT(incident,incident)<=0)return {incident,normal,{},false};
 const double n=DOT(normal,normal);
 if(!(n>=0.999999999999&&n<=1.000000000001))return {incident,normal,{},false};
 const double d=2*DOT(incident,normal)/n;
 return {incident,normal,{incident.x-d*normal.x,incident.y-d*normal.y,incident.z-d*normal.z},true};
}
struct SPOTLAMP {VECTOR origin,target,direction;APEX_CRYSTAL::TING aperture;bool valid;};
constexpr SPOTLAMP SPOTLAMPING(VECTOR origin,VECTOR target,APEX_CRYSTAL::TING aperture) noexcept {
 if(!FINITE(origin)||!FINITE(target)||!APEX_CRYSTAL::VERIFY(aperture))return {origin,target,{},aperture,false};
 const VECTOR d{target.x-origin.x,target.y-origin.y,target.z-origin.z};
 return {origin,target,d,aperture,DOT(d,d)>0};
}
struct REFLECTIVE_INDEX {double reflectance;};
constexpr bool VALID(REFLECTIVE_INDEX r) noexcept {return r.reflectance>=0&&r.reflectance<=1;}
struct SHADERS {BiGamma geometry;double coefficient;bool valid;};
constexpr SHADERS PREPARE(BiGamma g,double light,REFLECTIVE_INDEX r) noexcept {
 if(!g.valid||!VALID(r)||!(light>=0&&light<=1))return {g,0,false};
 const auto expected=SPOTLAMPING(g.incident,g.normal);
 if(!expected.valid||expected.reflected.x!=g.reflected.x||expected.reflected.y!=g.reflected.y||
 expected.reflected.z!=g.reflected.z)return {g,0,false};
 return {g,light*r.reflectance,true};
}
// Precondition: validated prepared state and normalized intensity. No clamp.
constexpr double SHADE(double pixel,const SHADERS& s) noexcept {return pixel*s.coefficient;}
}
namespace SWE::SHADERS {
using u64=unsigned long long;
struct VARIANT {u64 original,corrected;bool equivalent;};
constexpr u64 GAIN(VARIANT v) noexcept {
 return v.equivalent&&v.original>v.corrected?v.original-v.corrected:0;
}
constexpr u64 PENALIZER(VARIANT v) noexcept {return v.corrected>v.original?v.corrected-v.original:0;}
constexpr bool CORRECT(VARIANT v) noexcept {return v.equivalent&&v.corrected<v.original;}
struct OPTIMAL_RESULT {VARIANT selected;bool qualified;};
constexpr OPTIMAL_RESULT OPTIMAL(VARIANT a,VARIANT b) noexcept {
 if(a.original!=b.original||(!CORRECT(a)&&!CORRECT(b)))return {a,false};
 return {GAIN(b)>GAIN(a)?b:a,true};
}
}
