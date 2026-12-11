// SPDX-License-Identifier: 0BSD
#pragma once
#include "LIGAR.HPP"
namespace SWE::PHYSICS_LAB::GEOMTRY::LIGAR::PLANTEDBIGPANGBANG {
inline constexpr unsigned FOUNDERS=6,F1=20,F2=80,F3=320,CAPACITY=426;
inline constexpr U RELEASE_AGE=30,FALL_SECONDS=2;
// Fictional COOKING11-inspired brewing: eleven equal readiness stages.
// Not ethanol concentration, chemistry, or real plant physiology.
struct BREW { unsigned stage{}; bool ready=false; };
constexpr BREW BREW_BARK(U adult_seconds,bool moss=true) noexcept {
 if(!moss)return {};
 unsigned stage=adult_seconds>=RELEASE_AGE?11:static_cast<unsigned>(adult_seconds*11/RELEASE_AGE);
 return {stage,stage==11};
}
// Artistic single-locus diploid geometry alleles, not biological genetics.
struct GENOTYPE { MODE a{},b{}; };
constexpr GENOTYPE PUNNETT(GENOTYPE a,GENOTYPE b,unsigned cell) noexcept {
 if(cell>=4)return {};
 return {cell/2?a.b:a.a,cell%2?b.b:b.a};
}
// STACK contains FERN in its actual template; MERIDIAN does not.
constexpr bool HAS_FERN(MODE m) noexcept {return m==MODE::FERN||m==MODE::STACK;}
constexpr bool HAS_FERN(GENOTYPE g) noexcept {return HAS_FERN(g.a)||HAS_FERN(g.b);}
constexpr bool PURE_FERN(GENOTYPE g) noexcept {return g.a==MODE::FERN&&g.b==MODE::FERN;}
enum class PHASE { UNBORN,FALLING,ACORN,GROWING,ADULT,EMPTY };
enum class EMPTY_REASON { NONE,FERN_GEOMETRY,PARENT_NOT_READY };
struct NODE {
 U id{},parent{},stack_parent{};
 unsigned generation{},cell{};
 GENOTYPE genes{};
 U release{},land{};
 Y::POINT anchor{},position{};
 PHASE phase=PHASE::UNBORN;
 GROWTH growth{};
 BREW brew{};
 EMPTY_REASON empty_reason=EMPTY_REASON::NONE;
};
struct FAMILY { NODE nodes[CAPACITY]{};unsigned present{};bool valid=false;unsigned empty{}; };
constexpr I HEIGHT(MODE m) noexcept {
 return m==MODE::STACK?25:m==MODE::TREE?13:m==MODE::SPRUCE||m==MODE::MERIDIAN?11:6;
}
constexpr FAMILY SAMPLE(U seconds,U fs) noexcept {
 FAMILY f{};if(fs>=SECOND)return f;
 for(unsigned i=0;i<FOUNDERS;++i){
  auto m=static_cast<MODE>(i+1);
  Y::POINT p{(static_cast<I>(i%3)-1)*32,32+static_cast<I>(i/3)*32,0};
  f.nodes[i]={i+1,0,0,0,0,{m,m},0,0,p,p};
 }
 for(unsigned i=FOUNDERS;i<CAPACITY;++i){
  unsigned gen=i<FOUNDERS+F1?1:i<FOUNDERS+F1+F2?2:3;
  unsigned base=gen==1?FOUNDERS:gen==2?FOUNDERS+F1:FOUNDERS+F1+F2;
  unsigned slot=i-base;
  unsigned parent=gen==1?slot/4:gen==2?FOUNDERS+slot/4:FOUNDERS+F1+slot/4;
  unsigned cell=slot%4;
  const auto& p=f.nodes[parent];
  U release=p.land+30+RELEASE_AGE;
  Y::POINT target{(static_cast<I>(slot%10)-5)*32,128+static_cast<I>(gen-1)*1024+static_cast<I>(slot/10)*32,0};
  f.nodes[i]={i+1,p.id,6,gen,cell,PUNNETT(p.genes,f.nodes[5].genes,cell),release,release+FALL_SECONDS,target,target};
 }
 for(auto& n:f.nodes){
  if(seconds<n.release)continue;
  if(HAS_FERN(n.genes)){n.phase=PHASE::EMPTY;n.empty_reason=EMPTY_REASON::FERN_GEOMETRY;++f.empty;continue;}
  if(n.generation&&(!f.nodes[n.parent-1].brew.ready||!f.nodes[n.stack_parent-1].brew.ready)){
   n.phase=PHASE::EMPTY;n.empty_reason=EMPTY_REASON::PARENT_NOT_READY;++f.empty;continue;
  }
  ++f.present;
  if(seconds<n.land){
   n.phase=PHASE::FALLING;
   auto parent=f.nodes[n.parent-1];
   U elapsed=(seconds-n.release)*SECOND+fs;
   // Linear cinematic fall and drift; not physical gravity. Bounded exact time.
   I height=HEIGHT(parent.genes.a);
   auto lerp=[&](I a,I b){I delta=b-a;return a+delta*static_cast<I>(elapsed/1000000000ULL)/2000000;};
   n.position={lerp(parent.anchor.x,n.anchor.x),lerp(parent.anchor.y,n.anchor.y),lerp(height,0)};
   continue;
  }
  n.growth=TIME(seconds-n.land,fs);
  n.phase=n.growth.numerator==0?PHASE::ACORN:n.growth.numerator==DURATION?PHASE::ADULT:PHASE::GROWING;
  if(n.phase==PHASE::ADULT)n.brew=BREW_BARK(seconds-n.land-30);
 }
 f.valid=true;return f;
}
constexpr FORM ALLELE(MODE m,GROWTH t) noexcept {
 switch(m){
 case MODE::TREE:return LIGAR::SAMPLE<MODE::TREE>(t);
 case MODE::FERN:return LIGAR::SAMPLE<MODE::FERN>(t);
 case MODE::SPRUCE:return LIGAR::SAMPLE<MODE::SPRUCE>(t);
 case MODE::SHRUB:return LIGAR::SAMPLE<MODE::SHRUB>(t);
 case MODE::MERIDIAN:return LIGAR::SAMPLE<MODE::MERIDIAN>(t);
 case MODE::STACK:return LIGAR::SAMPLE<MODE::STACK>(t);
 default:{FORM f{};f.valid=false;return f;}
 }
}
// Separate meshes avoid exceeding existing 128-part capacity; source identity retained.
struct OFFSPRING_MESH { FORM first{},second{};bool paired=false,valid=false; };
constexpr OFFSPRING_MESH GEOMETRY(const NODE& n) noexcept {
 if(n.phase==PHASE::UNBORN||n.phase==PHASE::EMPTY||HAS_FERN(n.genes))return {};
 auto t=n.phase==PHASE::FALLING?TIME(0,0):n.growth;
 OFFSPRING_MESH o{};o.first=ALLELE(n.genes.a,t);
 o.paired=n.genes.a!=n.genes.b&&t.numerator!=0;
 if(o.paired)o.second=ALLELE(n.genes.b,t);
 o.valid=o.first.valid&&(!o.paired||o.second.valid);return o;
}
constexpr GROVE ORCHARD_GROVE(U seconds,U fs) noexcept {
 auto g=DEFAULT_GROVE(seconds,fs);
 if(!g.valid)return g;
 for(auto& p:g.plants)if(HAS_FERN(p.mode))p.mesh=FORM{};
 return g;
}
constexpr bool FIXTURES() noexcept {
 constexpr GENOTYPE hybrid{MODE::TREE,MODE::FERN};
 unsigned pure=0;
 for(unsigned i=0;i<4;++i)if(PURE_FERN(PUNNETT(hybrid,hybrid,i)))++pure;
 if(pure!=1||!HAS_FERN(MODE::STACK)||HAS_FERN(MODE::MERIDIAN))return false;
 auto a=SAMPLE(0,0),b=SAMPLE(60,0),c=SAMPLE(122,0),d=SAMPLE(216,0);
 if(!a.valid||a.present!=4||a.empty!=2||b.present!=4||b.empty!=22||
 c.present!=4||c.empty!=102||d.present!=4||d.empty!=422)return false;
 if(d.nodes[1].phase!=PHASE::EMPTY||d.nodes[5].phase!=PHASE::EMPTY||
 d.nodes[6].empty_reason!=EMPTY_REASON::FERN_GEOMETRY||d.nodes[425].phase!=PHASE::EMPTY)return false;
 for(const auto& n:d.nodes)if(n.phase==PHASE::EMPTY&&(n.brew.ready||GEOMETRY(n).valid))return false;
 auto g=ORCHARD_GROVE(30,0);
 return g.valid&&g.plants[1].mesh.count==0&&g.plants[5].mesh.count==0&&g.plants[0].mesh.count>0&&
 !SAMPLE(0,SECOND).valid&&BREW_BARK(30).ready&&!BREW_BARK(30,false).ready;
}
static_assert(FIXTURES());
}
