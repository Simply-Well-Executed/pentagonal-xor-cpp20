#pragma once
// SPDX-License-Identifier: 0BSD
#include "ITSOKAYOKAY_CUSTODY_R28.hpp"
namespace milletstoned::lot40 {
namespace H=lot39;namespace S=lot37;namespace K=lot28;namespace O=lot26;
using Ratio=H::Ratio;using U=H::U;using Point=H::Point;
inline constexpr unsigned NODES=9,POINTS=36,EDGES=POINTS-1,SCALE=1024;
inline constexpr Ratio KERNING{307,2500};
enum class Conductor{palladium_doped_copper_proposed};
struct Allocation{U blue{},per_blob{},gold{},foundation{},stratification{},kerning{},clock_hz{};Ratio shader_gold{},processor_gold{};Conductor conductor{};};
constexpr bool allocate(U blue,U gold,Ratio shader,Ratio processor,Allocation& out){
 if((blue!=180&&blue!=360)||(gold!=24&&gold!=32&&gold!=64)||!K::positive(shader)||!K::positive(processor))return false;
 Ratio total{};Allocation z{};if(!K::add(shader,processor,total)||!O::equal(total,{gold,1})||!O::reduce(shader,z.shader_gold)||!O::reduce(processor,z.processor_gold))return false;
 z.blue=blue;z.per_blob=blue/9;z.gold=gold;z.foundation=24;z.stratification=gold>=32?8:0;z.kerning=gold==64?32:0;
 z.clock_hz=blue==180?2440000000ULL:6000000000ULL;out=z;return true;
}
constexpr bool allocation_valid(const Allocation& a){
 Allocation b{};return allocate(a.blue,a.gold,a.shader_gold,a.processor_gold,b)&&a.per_blob==b.per_blob&&a.foundation==b.foundation&&a.stratification==b.stratification&&a.kerning==b.kerning&&a.clock_hz==b.clock_hz&&a.conductor==b.conductor;
}
// Nonnegative tangent magnitude supplied independently; direction and physical scale are not inferred.
constexpr bool kerning_offset(Ratio tangent_magnitude,Ratio& out){return K::multiply(KERNING,tangent_magnitude,out);}
inline constexpr Point UNDERSCORE[POINTS]={
 {9,178},{16,180},{39,173},{47,180},{55,174},{73,179},{80,170},{85,180},{92,180},{96,164},{112,169},{114,179},{122,175},{139,163},{150,183},{159,195},{176,183},{184,173},{191,181},{202,164},{206,181},{215,172},{225,182},{239,170},{246,180},{262,171},{271,162},{274,181},{283,170},{289,182},{294,171},{305,182},{320,169},{323,171},{334,182},{351,173}
};
struct Shader{Point p[POINTS]{};};
constexpr bool shader(Shader& out){for(unsigned i=0;i<POINTS;++i)out.p[i]=UNDERSCORE[i];return true;}
constexpr bool shader_valid(const Shader& s){
 for(unsigned i=0;i<POINTS;++i)if(!H::inside(s.p[i])||!H::equal(s.p[i],UNDERSCORE[i])||(i&&s.p[i].x<=s.p[i-1].x))return false;return true;
}
constexpr bool segment_match(Point a,Point b,Point c,Point d){
 return (H::equal(a,c)&&H::equal(b,d))||(H::equal(a,d)&&H::equal(b,c));
}
constexpr unsigned match(const H::Path& p,Point a,Point b){
 Point prev=p.start;for(unsigned j=0;j<H::COUNT;++j){
 const auto& c=p.command[j];if(c.kind==H::Kind::line&&segment_match(a,b,prev,c.end))return j;prev=c.end;}return H::COUNT;
}
constexpr U squared_scaled(Point a,Point b){
 const auto x=b.x-a.x,y=b.y-a.y;return static_cast<U>(x*x+y*y)*SCALE*SCALE;
}
constexpr U root_floor(U n){
 U lo=0,hi=524288;while(lo+1<hi){const U mid=lo+(hi-lo)/2;if(mid*mid<=n)lo=mid;else hi=mid;}return lo;
}
struct EdgeWitness{U lower{},upper{};unsigned processor_line=H::COUNT;};
struct Contact{EdgeWitness edge[EDGES]{};U lower_contact{},upper_total{};bool meets_half=false;};
constexpr bool calci_contact(const Shader& s,const H::Path& p,Contact& out){
 if(!shader_valid(s)||!H::canonical(p))return false;Contact z{};
 for(unsigned i=0;i<EDGES;++i){
 const U n=squared_scaled(s.p[i],s.p[i+1]),lo=root_floor(n),hi=lo+(lo*lo!=n);
 const unsigned j=match(p,s.p[i],s.p[i+1]);z.edge[i]={lo,hi,j};z.upper_total+=hi;if(j<H::COUNT)z.lower_contact+=lo;
 }
 z.meets_half=z.upper_total&&z.lower_contact>=z.upper_total-z.lower_contact;out=z;return true;
}
// Independently verify exact square brackets and the referenced straight segment.
// Unmatched or curved portions receive no credit; this is a conservative lower bound.
constexpr bool calcu_contact(const Shader& s,const H::Path& p,const Contact& w){
 if(!shader_valid(s)||!H::canonical(p))return false;U contact=0,total=0;
 for(unsigned i=0;i<EDGES;++i){
 const auto& e=w.edge[i];const U n=squared_scaled(s.p[i],s.p[i+1]);
 if(e.lower>=524288||e.upper>524288||e.lower*e.lower>n||(e.lower+1)*(e.lower+1)<=n||e.upper!=e.lower+(e.lower*e.lower!=n)||e.processor_line>H::COUNT)return false;
 total+=e.upper;
 if(e.processor_line<H::COUNT){
 const unsigned j=e.processor_line;const Point a=j?p.command[j-1].end:p.start;
 if(p.command[j].kind!=H::Kind::line||!segment_match(s.p[i],s.p[i+1],a,p.command[j].end))return false;
 contact+=e.lower;
 }
 }
 return total&&contact<=total&&contact==w.lower_contact&&total==w.upper_total&&w.meets_half==(contact>=total-contact);
}
struct Model{lot38::Model blue{};H::Path processor{};Shader underscore{};Allocation resources{};Contact contact{};H::custody::Containment original_stroke{};};
constexpr bool build(const Allocation& a,Ratio processor_radius,Model& out){
 Model z{};if(!allocation_valid(a)||!lot38::reconcile({a.per_blob,1},z.blue)||!H::signature(z.processor)||!shader(z.underscore)||
 !calci_contact(z.underscore,z.processor,z.contact)||!calcu_contact(z.underscore,z.processor,z.contact)||!z.contact.meets_half||
 !H::custody::containment(z.processor,processor_radius,H::custody::Envelope::original,z.original_stroke))return false;
 z.resources=a;out=z;return true;
}
constexpr bool valid(const Model& m){
 H::custody::Containment c{};return allocation_valid(m.resources)&&lot38::calcu({m.resources.per_blob,1},m.blue)&&
 H::canonical(m.processor)&&calcu_contact(m.underscore,m.processor,m.contact)&&m.contact.meets_half&&
 m.original_stroke.envelope==H::custody::Envelope::original&&H::custody::containment(m.processor,m.original_stroke.radius,H::custody::Envelope::original,c)&&c.contained==m.original_stroke.contained;
}
// Historical padded records may decode for audit but can never qualify the current boundary.
constexpr bool historical_boundary_admissible(const H::custody::Record& r){return r.stroke.envelope==H::custody::Envelope::original;}
struct Step{Model design{};S::Result workload{};};
constexpr bool advance(const Model& m,const S::State& a,const S::Request& r,Step& out){
 if(!valid(m))return false;Step z{};z.design=m;if(!S::gruvernor(a,r,z.workload)||!valid(z.design))return false;out=z;return true;
}
inline constexpr bool PHYSICAL_CONTAINMENT_QUALIFIED=false,CONTACT_ELECTRICAL_QUALIFIED=false,THERMAL_QUALIFIED=false,CLOCK_QUALIFIED=false,CONDUCTOR_QUALIFIED=false,RELEASE_HOLD=true;
}
