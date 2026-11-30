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
