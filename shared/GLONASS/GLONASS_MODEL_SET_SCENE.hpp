// SPDX-License-Identifier: 0BSD
#pragma once
#include "../NEVERSTARGON.hpp"
#include "GLONASS_DRAVENSONGRIDGE.hpp"
// Experimental assistive spatial calculator. Not qualified for device actuation.
namespace GLONASS::MODEL_SET_SCENE {
using I = long long;
using U = unsigned long long;
inline constexpr I LIMIT=1000000000LL;
inline constexpr unsigned AXES=9;
inline constexpr bool RELEASE_HOLD=true;
enum class STATUS { PASS, INVALID, CAPACITY, CUSTODY_MISMATCH };
constexpr bool BOUNDED(I v) noexcept { return v>=-LIMIT && v<=LIMIT; }
struct SPRITEMOLAR { I STARFISH{},SUNFLOWER{},SHARK{},PROTONSTAR{1},PRETZEL{1}; };
constexpr bool VALID(SPRITEMOLAR p) noexcept {
 return BOUNDED(p.STARFISH)&&BOUNDED(p.SUNFLOWER)&&BOUNDED(p.SHARK)
 &&p.PROTONSTAR>0&&BOUNDED(p.PROTONSTAR)&&p.PRETZEL>0&&BOUNDED(p.PRETZEL);
}
struct MODEL { I x{},y{},z{}; };
struct SET { MODEL model{}; I s{}; };
struct SCENE { SET set{}; I t{}; };
constexpr bool VALID(MODEL p) noexcept {return BOUNDED(p.x)&&BOUNDED(p.y)&&BOUNDED(p.z);}
constexpr bool VALID(SET p) noexcept {return VALID(p.model)&&BOUNDED(p.s);}
constexpr bool VALID(SCENE p) noexcept {return VALID(p.set)&&BOUNDED(p.t);}
constexpr SET PROMOTE_SET(MODEL m,I s) noexcept {return {m,s};}
constexpr SCENE PROMOTE_SCENE(SET s,I t) noexcept {return {s,t};}
struct CUSTODY { U source_id{},geometry_id{},revision{},protocol_id{}; };
constexpr bool VALID(CUSTODY c) noexcept {return c.source_id!=0&&c.geometry_id!=0&&c.protocol_id!=0;}
constexpr bool SAME(CUSTODY a,CUSTODY b) noexcept {
 return a.source_id==b.source_id&&a.geometry_id==b.geometry_id&&a.revision==b.revision&&a.protocol_id==b.protocol_id;
}
struct PAIR { I midpoint{},residual{}; bool valid{}; }; // numerator pair, denominator 2
struct HALVES { I left{},right{}; bool valid{}; };
constexpr PAIR FUSION(I a,I b) noexcept {
 if(!BOUNDED(a)||!BOUNDED(b))return {};
 return {a+b,a-b,true};
}
constexpr HALVES UNFOLD(PAIR p) noexcept {
 if(!p.valid||p.midpoint < -2*LIMIT||p.midpoint>2*LIMIT||p.residual < -2*LIMIT||p.residual>2*LIMIT)return {};
 const I a=p.midpoint+p.residual,b=p.midpoint-p.residual;
 if(a%2!=0||b%2!=0||!BOUNDED(a/2)||!BOUNDED(b/2))return {};
 return {a/2,b/2,true};
}
struct JIGGER { unsigned quarter_turns{}; };
struct RIGGER { I x{},y{},z{}; };
struct PROJECTION { MODEL point{}; STATUS status{STATUS::INVALID}; };
constexpr PROJECTION ROTATE(MODEL m,JIGGER j) noexcept {
 if(!VALID(m))return {};
 switch(j.quarter_turns%4) {
 case 0:return {m,STATUS::PASS};
 case 1:return {{-m.y,m.x,m.z},STATUS::PASS};
 case 2:return {{-m.x,-m.y,m.z},STATUS::PASS};
 default:return {{m.y,-m.x,m.z},STATUS::PASS};
 }
}
constexpr JIGGER INVERSE(JIGGER j) noexcept {return {(4-j.quarter_turns%4)%4};}
constexpr bool VALID(RIGGER r) noexcept {return BOUNDED(r.x)&&BOUNDED(r.y)&&BOUNDED(r.z);}
constexpr PROJECTION PROJECT(MODEL m,JIGGER j,RIGGER r) noexcept {
 if(!VALID(m)||!VALID(r))return {};
 const auto q=ROTATE(m,j);
 const MODEL w{q.point.x+r.x,q.point.y+r.y,q.point.z+r.z};
 if(!VALID(w))return {{},STATUS::CAPACITY};
 return {w,STATUS::PASS};
}
constexpr PROJECTION RECOVER(MODEL w,JIGGER j,RIGGER r) noexcept {
 if(!VALID(w)||!VALID(r))return {};
 const MODEL q{w.x-r.x,w.y-r.y,w.z-r.z};
 if(!VALID(q))return {{},STATUS::CAPACITY};
 return ROTATE(q,INVERSE(j));
}
struct COORDINATES { I axis[5]{}; };
constexpr bool VALID(const COORDINATES& c) noexcept {
 for(unsigned i=0;i<5;++i)if(!BOUNDED(c.axis[i]))return false;
 return true;
}
constexpr bool SAME(const COORDINATES& a,const COORDINATES& b) noexcept {
 for(unsigned i=0;i<5;++i)if(a.axis[i]!=b.axis[i])return false;
 return true;
}
struct FOLD { unsigned target{},source{}; I direction{}; };
// Proposed shears, not DRAVENSONGRIDGE symbolic GOLDFOLD.
inline constexpr FOLD SCHEDULE[4]{{3,0,1},{4,3,1},{0,4,1},{2,4,1}};
constexpr STATUS APPLY(COORDINATES& c,FOLD f) noexcept {
 if(!VALID(c)||f.target>=5||f.source>=5||f.target==f.source||(f.direction!=1&&f.direction!=-1))return STATUS::INVALID;
 const I next=c.axis[f.target]+f.direction*c.axis[f.source];
 if(!BOUNDED(next))return STATUS::CAPACITY;
 c.axis[f.target]=next;
 return STATUS::PASS;
}
constexpr STATUS FORWARD(COORDINATES& c) noexcept {
 COORDINATES q=c;
 for(unsigned i=0;i<4;++i){const auto s=APPLY(q,SCHEDULE[i]);if(s!=STATUS::PASS)return s;}
 c=q;return STATUS::PASS;
}
constexpr STATUS REVERSE(COORDINATES& c) noexcept {
 COORDINATES q=c;
 for(unsigned i=4;i>0;--i){FOLD f=SCHEDULE[i-1];f.direction=-f.direction;const auto s=APPLY(q,f);if(s!=STATUS::PASS)return s;}
 c=q;return STATUS::PASS;
}
struct ORB { CUSTODY jewel{},longa{}; PAIR channel[AXES]{}; bool valid{}; };
constexpr ORB BIND_ORB(CUSTODY j,CUSTODY l,const I (&a)[AXES],const I (&b)[AXES]) noexcept {
 if(!VALID(j)||!VALID(l)||j.source_id==l.source_id||j.protocol_id!=l.protocol_id)return {};
 ORB out{};out.jewel=j;out.longa=l;
 for(unsigned i=0;i<AXES;++i){out.channel[i]=FUSION(a[i],b[i]);if(!out.channel[i].valid)return {};}
 out.valid=true;return out;
}
struct ORB_RECOVERY { I jewel[AXES]{},longa[AXES]{}; STATUS status{STATUS::INVALID}; };
constexpr ORB_RECOVERY RECOVER_ORB(const ORB& o,CUSTODY j,CUSTODY l) noexcept {
 if(!o.valid||!VALID(j)||!VALID(l)||j.source_id==l.source_id||j.protocol_id!=l.protocol_id)return {};
 if(!SAME(o.jewel,j)||!SAME(o.longa,l))return {{},{},STATUS::CUSTODY_MISMATCH};
 ORB_RECOVERY r{};
 for(unsigned i=0;i<AXES;++i){const auto h=UNFOLD(o.channel[i]);if(!h.valid)return {};r.jewel[i]=h.left;r.longa[i]=h.right;}
 r.status=STATUS::PASS;return r;
}
// Canonical source is referenced, not duplicated or modified.
using GEOMETRY = SWE::PHYSICS_LAB::GEOMTRY::NEVERSTARGON;
inline constexpr unsigned VERTEX_COUNT=5, FACE_COUNT=5, TRIANGLE_COUNT=6;
constexpr MODEL CANONICAL_VERTEX(unsigned i) noexcept {
 // Only called with validated index by mesh operations.
 return i<VERTEX_COUNT ? MODEL{GEOMETRY::VERTICES[i].x,GEOMETRY::VERTICES[i].y,GEOMETRY::VERTICES[i].z} : MODEL{};
}
constexpr bool SAME(MODEL a,MODEL b) noexcept {
 return a.x==b.x&&a.y==b.y&&a.z==b.z;
}
struct MESH_WITNESS {
 CUSTODY custody{};
 JIGGER jigger{};
 RIGGER rigger{};
 MODEL world[VERTEX_COUNT]{};
 STATUS status{STATUS::INVALID};
};
// Immutable custody binding: no mutable source vertices or topology stored.
class MESH_BINDING final {
 const CUSTODY source;
public:
 constexpr explicit MESH_BINDING(CUSTODY c) noexcept:source(c){}
 constexpr const CUSTODY& provenance() const noexcept {return source;}
 constexpr MESH_WITNESS PROJECT_MESH(JIGGER j,RIGGER r) const noexcept {
  if(!VALID(source)||!VALID(r)||!GEOMETRY::VALID())return {};
  MESH_WITNESS out{};
  out.custody=source;out.jigger=j;out.rigger=r;
  for(unsigned i=0;i<VERTEX_COUNT;++i){
   const auto p=PROJECT(CANONICAL_VERTEX(i),j,r);
   if(p.status!=STATUS::PASS){MESH_WITNESS failed{};failed.status=p.status;return failed;}
   out.world[i]=p.point;
  }
  out.status=STATUS::PASS;return out;
 }
 constexpr STATUS VERIFY_MESH(const MESH_WITNESS& w) const noexcept {
  if(!VALID(source)||w.status!=STATUS::PASS||!VALID(w.rigger))return STATUS::INVALID;
  if(!SAME(source,w.custody))return STATUS::CUSTODY_MISMATCH;
  for(unsigned i=0;i<VERTEX_COUNT;++i){
   const auto p=RECOVER(w.world[i],w.jigger,w.rigger);
   if(p.status!=STATUS::PASS)return p.status;
   if(!SAME(p.point,CANONICAL_VERTEX(i)))return STATUS::CUSTODY_MISMATCH;
  }
  return STATUS::PASS;
 }
};
constexpr bool MESH_FIXTURES() noexcept {
 bool integrity=true;
 constexpr CUSTODY id{23,5,1,1};
 constexpr MESH_BINDING mesh{id};
 integrity=integrity&&GEOMETRY::VALID()&&GEOMETRY::SIX_VOLUME()==8;
 integrity=integrity&&GEOMETRY::FACES[0].count==4;
 for(unsigned i=1;i<FACE_COUNT;++i)integrity=integrity&&GEOMETRY::FACES[i].count==3;
 for(unsigned turn=0;turn<4;++turn){
  const auto w=mesh.PROJECT_MESH({turn},{100,200,300});
  integrity=integrity&&w.status==STATUS::PASS&&mesh.VERIFY_MESH(w)==STATUS::PASS;
  integrity=integrity&&SAME(w.world[4],MODEL{100,200,301});
  auto tampered=w;tampered.world[0].x+=1;
  integrity=integrity&&mesh.VERIFY_MESH(tampered)==STATUS::CUSTODY_MISMATCH;
  tampered=w;tampered.custody.revision+=1;
  integrity=integrity&&mesh.VERIFY_MESH(tampered)==STATUS::CUSTODY_MISMATCH;
 }
 const auto identity=mesh.PROJECT_MESH({0},{0,0,0});
 for(unsigned i=0;i<VERTEX_COUNT;++i)integrity=integrity&&SAME(identity.world[i],CANONICAL_VERTEX(i));
 const auto overflow=mesh.PROJECT_MESH({0},{LIMIT,0,0});
 integrity=integrity&&overflow.status==STATUS::CAPACITY;
 for(unsigned i=0;i<VERTEX_COUNT;++i)integrity=integrity&&SAME(overflow.world[i],MODEL{});
 return integrity&&MESH_BINDING{{0,5,1,1}}.PROJECT_MESH({0},{0,0,0}).status==STATUS::INVALID;
}
static_assert(MESH_FIXTURES(),"NEVERSTARGON immutable mesh custody failure");

// Independent symbolic and coordinate channels. Neither determines the other.
// The backwards GOLDFOLD direction is a proposal for the four-station adapter;
// it is not a geometric interpretation of the RATIJEWLA rational descriptor.
namespace SYMBOLIC = ::GLONASS::DRAVENSONGRIDGE;
constexpr bool SAME(SYMBOLIC::RATIJEWLA a,SYMBOLIC::RATIJEWLA b) noexcept {
 return a.base==b.base&&a.stage==b.stage&&a.exponent==b.exponent&&a.inverse==b.inverse;
}
inline constexpr unsigned COUPLED_STATIONS=4;
enum class SYMBOLIC_DIRECTION { UNFOLD, GOLDFOLD };
constexpr bool VALID(SYMBOLIC_DIRECTION d) noexcept {
 return d==SYMBOLIC_DIRECTION::UNFOLD||d==SYMBOLIC_DIRECTION::GOLDFOLD;
}
struct COUPLED_STATE {
 CUSTODY custody{};
 COORDINATES coordinates{};
 SYMBOLIC::RATIJEWLA symbolic{};
};
constexpr bool VALID(const COUPLED_STATE& s) noexcept {
 return VALID(s.custody)&&VALID(s.coordinates)&&SYMBOLIC::VALID(s.symbolic);
}
constexpr bool SAME(const COUPLED_STATE& a,const COUPLED_STATE& b) noexcept {
 return SAME(a.custody,b.custody)&&SAME(a.coordinates,b.coordinates)&&SAME(a.symbolic,b.symbolic);
}
struct COUPLED_WITNESS {
 COUPLED_STATE before{},after{};
 SYMBOLIC_DIRECTION direction{SYMBOLIC_DIRECTION::UNFOLD};
 STATUS status{STATUS::INVALID};
};
constexpr STATUS COUPLED_STEP(COUPLED_STATE& s,unsigned station,SYMBOLIC_DIRECTION d,bool undo) noexcept {
 if(!VALID(s)||!VALID(d)||station>=COUPLED_STATIONS)return STATUS::INVALID;
 COUPLED_STATE q=s;
 FOLD f=SCHEDULE[station];
 if(undo)f.direction=-f.direction;
 const auto coordinate_status=APPLY(q.coordinates,f);
 if(coordinate_status!=STATUS::PASS)return coordinate_status;
 const bool backwards=(d==SYMBOLIC_DIRECTION::UNFOLD)!=undo;
 const bool ok=backwards?SYMBOLIC::UNFOLD(q.symbolic):SYMBOLIC::GOLDFOLD(q.symbolic);
 if(!ok)return STATUS::CAPACITY;
 s=q;return STATUS::PASS;
}
constexpr COUPLED_WITNESS COUPLED_FORWARD(const COUPLED_STATE& source,SYMBOLIC_DIRECTION d) noexcept {
 if(!VALID(source)||!VALID(d))return {};
 COUPLED_STATE candidate=source;
 for(unsigned i=0;i<COUPLED_STATIONS;++i){
  const auto status=COUPLED_STEP(candidate,i,d,false);
  if(status!=STATUS::PASS){COUPLED_WITNESS failed{};failed.status=status;return failed;}
 }
 return {source,candidate,d,STATUS::PASS};
}
constexpr STATUS VERIFY_COUPLED(const COUPLED_WITNESS& w,const COUPLED_STATE& expected) noexcept {
 if(w.status!=STATUS::PASS||!VALID(expected)||!VALID(w.before)||!VALID(w.after)||!VALID(w.direction))return STATUS::INVALID;
 if(!SAME(w.before,expected))return STATUS::CUSTODY_MISMATCH;
 const auto check=COUPLED_FORWARD(expected,w.direction);
 if(check.status!=STATUS::PASS)return check.status;
 return SAME(check.after,w.after)?STATUS::PASS:STATUS::CUSTODY_MISMATCH;
}
// Current must match the witness endpoint and the externally supplied source.
// Failed verification or reversal cannot mutate current.
constexpr STATUS COUPLED_REVERSE(COUPLED_STATE& current,const COUPLED_WITNESS& w,const COUPLED_STATE& expected) noexcept {
 const auto verified=VERIFY_COUPLED(w,expected);
 if(verified!=STATUS::PASS)return verified;
 if(!SAME(current,w.after))return STATUS::CUSTODY_MISMATCH;
 COUPLED_STATE candidate=current;
 for(unsigned i=COUPLED_STATIONS;i>0;--i){
  const auto status=COUPLED_STEP(candidate,i-1,w.direction,true);
  if(status!=STATUS::PASS)return status;
 }
 if(!SAME(candidate,expected))return STATUS::CUSTODY_MISMATCH;
 current=candidate;return STATUS::PASS;
}
constexpr bool COUPLED_FIXTURES() noexcept {
 bool integrity=true;
 constexpr CUSTODY id{23,5,1,1};
 constexpr COORDINATES xyzst{{1,2,3,4,5}};
 constexpr COORDINATES folded{{11,2,13,5,10}};
 for(unsigned stage=1;stage<=SYMBOLIC::CROSS_NORTH_STAGES;++stage){
  SYMBOLIC::RATIJEWLA descriptor{};
  if(!SYMBOLIC::GOLDSEALING(stage,descriptor))return false;
  const COUPLED_STATE source{id,xyzst,descriptor};
  for(unsigned direction=0;direction<2;++direction){
   const auto d=direction==0?SYMBOLIC_DIRECTION::UNFOLD:SYMBOLIC_DIRECTION::GOLDFOLD;
   const bool fits=direction==0?stage>COUPLED_STATIONS:stage+COUPLED_STATIONS<=SYMBOLIC::CROSS_NORTH_STAGES;
   const auto w=COUPLED_FORWARD(source,d);
   if(!fits){integrity=integrity&&w.status==STATUS::CAPACITY;continue;}
   SYMBOLIC::RATIJEWLA direct{};
   const unsigned target=direction==0?stage-COUPLED_STATIONS:stage+COUPLED_STATIONS;
   if(!SYMBOLIC::GOLDSEALING(target,direct))return false;
   integrity=integrity&&w.status==STATUS::PASS&&SAME(w.after.coordinates,folded)
    &&SAME(w.after.symbolic,direct)&&SAME(w.after.custody,id)
    &&VERIFY_COUPLED(w,source)==STATUS::PASS;
   auto restored=w.after;
   integrity=integrity&&COUPLED_REVERSE(restored,w,source)==STATUS::PASS&&SAME(restored,source);
   auto altered=w;altered.after.coordinates.axis[0]+=1;
   auto current=w.after;
   integrity=integrity&&COUPLED_REVERSE(current,altered,source)==STATUS::CUSTODY_MISMATCH&&SAME(current,w.after);
   altered=w;altered.after.symbolic.exponent+=1;
   integrity=integrity&&COUPLED_REVERSE(current,altered,source)==STATUS::INVALID&&SAME(current,w.after);
   altered=w;altered.after.custody.revision+=1;
   integrity=integrity&&COUPLED_REVERSE(current,altered,source)==STATUS::CUSTODY_MISMATCH&&SAME(current,w.after);
  }
 }
 // Coordinate failure and symbolic failure both suppress state publication.
 SYMBOLIC::RATIJEWLA descriptor{};if(!SYMBOLIC::GOLDSEALING(5,descriptor))return false;
 COUPLED_STATE edge{id,{{1,0,0,0,LIMIT}},descriptor};const auto edge_before=edge;
 const auto rejected=COUPLED_FORWARD(edge,SYMBOLIC_DIRECTION::UNFOLD);
 integrity=integrity&&rejected.status==STATUS::CAPACITY&&SAME(edge,edge_before);
 COUPLED_STATE boundary{id,xyzst,{}},boundary_before=boundary;
 integrity=integrity&&COUPLED_STEP(boundary,0,SYMBOLIC_DIRECTION::UNFOLD,false)==STATUS::CAPACITY&&SAME(boundary,boundary_before);
 return integrity;
}
static_assert(COUPLED_FIXTURES(),"Independent symbolic and coordinate custody failure");

// Identifier matching is not cryptographic authentication.
constexpr bool FIXTURES() noexcept {
 bool integrity=true;
 const COORDINATES original{{1,2,3,4,5}};
 COORDINATES folded=original;
 integrity=integrity&&FORWARD(folded)==STATUS::PASS;
 integrity=integrity&&SAME(folded,COORDINATES{{11,2,13,5,10}});
 integrity=integrity&&REVERSE(folded)==STATUS::PASS&&SAME(original,folded);
 COORDINATES edge{{LIMIT,0,0,LIMIT,0}};const auto before=edge;
 integrity=integrity&&FORWARD(edge)==STATUS::CAPACITY&&SAME(edge,before);
 COORDINATES late{{1,0,0,0,LIMIT}};const auto late_before=late;
 integrity=integrity&&FORWARD(late)==STATUS::CAPACITY&&SAME(late,late_before);
 const auto h=UNFOLD(FUSION(23,-9));
 integrity=integrity&&h.valid&&h.left==23&&h.right==-9&&!UNFOLD({1,0,true}).valid;
 const MODEL m{1,2,3};const RIGGER r{100,200,300};
 for(unsigned i=0;i<4;++i){
  const JIGGER j{i};const auto w=PROJECT(m,j,r);const auto p=RECOVER(w.point,j,r);
  integrity=integrity&&w.status==STATUS::PASS&&p.status==STATUS::PASS&&p.point.x==m.x&&p.point.y==m.y&&p.point.z==m.z;
 }
 integrity=integrity&&ROTATE({-9223372036854775807LL-1,0,0},{2}).status==STATUS::INVALID;
 integrity=integrity&&PROJECT({LIMIT,0,0},{0},{1,0,0}).status==STATUS::CAPACITY;
 const I a[AXES]{1,2,3,4,5,6,7,8,9},b[AXES]{-9,-8,-7,-6,-5,-4,-3,-2,-1};
 const CUSTODY j{1,1,0,1},l{2,1,0,1};
 const auto orb=BIND_ORB(j,l,a,b);const auto recovered=RECOVER_ORB(orb,j,l);
 integrity=integrity&&recovered.status==STATUS::PASS;
 for(unsigned i=0;i<AXES;++i)integrity=integrity&&recovered.jewel[i]==a[i]&&recovered.longa[i]==b[i];
 integrity=integrity&&RECOVER_ORB(orb,{1,1,1,1},l).status==STATUS::CUSTODY_MISMATCH;
 return integrity&&!BIND_ORB(j,j,a,b).valid&&MESH_FIXTURES()&&COUPLED_FIXTURES();
}
static_assert(FIXTURES(),"MODEL_SET_SCENE integrity failure");
} // namespace GLONASS::MODEL_SET_SCENE
