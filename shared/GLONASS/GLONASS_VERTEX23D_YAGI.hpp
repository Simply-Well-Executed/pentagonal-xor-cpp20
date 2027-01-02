// SPDX-License-Identifier: 0BSD
#pragma once
#include "../NEVERSTARGON.hpp"
namespace GLONASS::VERTEX23D::YAGI {
using I=long long;
using U=unsigned long long;
static_assert(sizeof(I)==8);
using GEOMETRY=::SWE::PHYSICS_LAB::GEOMTRY::NEVERSTARGON;
inline constexpr I LIMIT=1000000, SCALE=1000;
inline constexpr unsigned MAX_SAMPLES=32;
struct POINT { I x{},y{},z{}; };
constexpr bool BOUNDED(I v) noexcept {return v>=-LIMIT&&v<=LIMIT;}
constexpr bool VALID(POINT p) noexcept {return BOUNDED(p.x)&&BOUNDED(p.y)&&BOUNDED(p.z);}
constexpr I DOT(POINT a,POINT b) noexcept {return a.x*b.x+a.y*b.y+a.z*b.z;}
enum class DIRECTION:unsigned { NORTH=0,EAST,SOUTH,WEST };
enum class PROJECTION:unsigned { PERSPECTIVE=1,ORTHOGRAPHIC };
struct CAMERA {
 POINT origin{};
 DIRECTION direction=DIRECTION::NORTH;
 PROJECTION projection=PROJECTION::PERSPECTIVE;
 I near_plane=1,far_plane=LIMIT;
 I horizontal=1000,vertical=750; // tangent of half-angle in units of 1/1000, or half extent in orthographic units
};
constexpr bool VALID(const CAMERA& c) noexcept {
 return VALID(c.origin)&&static_cast<unsigned>(c.direction)<4&&
 (c.projection==PROJECTION::PERSPECTIVE||c.projection==PROJECTION::ORTHOGRAPHIC)&&
 c.near_plane>0&&c.far_plane>=c.near_plane&&c.far_plane<=LIMIT&&
 c.horizontal>0&&c.horizontal<=LIMIT&&c.vertical>0&&c.vertical<=LIMIT;
}
enum class VISIBILITY:unsigned { INVALID=1,OUTSIDE,INSIDE };
struct VIEW { VISIBILITY status=VISIBILITY::INVALID; I right{},up{},depth{}; };
constexpr VIEW CLASSIFY(const CAMERA& c,POINT world) noexcept {
 if(!VALID(c)||!VALID(world))return {};
 // Exact signed permutation of axes; horizontal ground plane XY, up Z.
 I x=world.x-c.origin.x,y=world.y-c.origin.y,z=world.z-c.origin.z;
 I r{},d{};
 switch(c.direction){
 case DIRECTION::NORTH:r=x;d=y;break;
 case DIRECTION::EAST:r=-y;d=x;break;
 case DIRECTION::SOUTH:r=-x;d=-y;break;
 case DIRECTION::WEST:r=y;d=-x;break;
 default:return {};
 }
 I ar=r<0?-r:r,az=z<0?-z:z;
 bool inside=d>=c.near_plane&&d<=c.far_plane;
 if(c.projection==PROJECTION::PERSPECTIVE)
  inside=inside&&ar*SCALE<=d*c.horizontal&&az*SCALE<=d*c.vertical;
 else inside=inside&&ar<=c.horizontal&&az<=c.vertical;
 return {inside?VISIBILITY::INSIDE:VISIBILITY::OUTSIDE,r,z,d};
}
// Exact screen coordinates in normalized device space, no rounding or pixel conversion.
struct RATIO { I numerator{},denominator{}; };
struct SCREEN { RATIO x{},y{}; bool awaits_projection=true; };
constexpr SCREEN PROJECT(const CAMERA& c,POINT p) noexcept {
 auto v=CLASSIFY(c,p);if(v.status!=VISIBILITY::INSIDE)return {};
 if(c.projection==PROJECTION::PERSPECTIVE)
  return {{v.right*SCALE,v.depth*c.horizontal},{v.up*SCALE,v.depth*c.vertical},false};
 return {{v.right,c.horizontal},{v.up,c.vertical},false};
}
// Game authority must independently admit visibility; frustum inclusion alone never reveals hidden units.
enum class ACCESS:unsigned { UNKNOWN=0,DENIED,AUTHORIZED };
struct SAMPLE { POINT position{}; I signal{},weight{}; U receipt{}; ACCESS access=ACCESS::UNKNOWN; };
struct ARRAY { SAMPLE samples[MAX_SAMPLES]{}; unsigned count{}; };
struct COMBINATION { RATIO value{}; unsigned admitted{}; bool awaits_reconciliation=true; };
constexpr COMBINATION DARNING(const CAMERA& c,const ARRAY& a) noexcept {
 if(!VALID(c)||!a.count||a.count>MAX_SAMPLES)return {};
 I numerator=0,denominator=0;unsigned admitted=0;
 for(unsigned i=0;i<a.count;++i){
  const auto& s=a.samples[i];
  if(!VALID(s.position)||!s.receipt||s.signal<-65535||s.signal>65535||s.weight<0||s.weight>65535||
     static_cast<unsigned>(s.access)>2)return {};
  for(unsigned j=0;j<i;++j)if(a.samples[j].receipt==s.receipt)return {};
  if(s.access!=ACCESS::AUTHORIZED||CLASSIFY(c,s.position).status!=VISIBILITY::INSIDE||!s.weight)continue;
  numerator+=s.signal*s.weight;denominator+=s.weight;++admitted;
 }
 if(!denominator)return {};
 return {{numerator,denominator},admitted,false};
}
// Exact detail enhancement; fractional output retained, clipping rejected.
struct ENHANCEMENT { RATIO value{}; bool awaits_admission=true; };
constexpr ENHANCEMENT GAIN(I input,I baseline,I numerator=9,I denominator=5) noexcept {
 if(input<0||input>65535||baseline<0||baseline>65535||numerator<1||numerator>16||denominator<1||denominator>16)return {};
 I result=baseline*denominator+(input-baseline)*numerator;
 if(result<0||result>65535*denominator)return {};
 return {{result,denominator},false};
}
static_assert(GEOMETRY::VALID());
static_assert(CLASSIFY(CAMERA{},{1,1,0}).status==VISIBILITY::INSIDE);
static_assert(CLASSIFY(CAMERA{},{2,1,0}).status==VISIBILITY::OUTSIDE);
static_assert(GAIN(120,100).value.numerator==680);
}
