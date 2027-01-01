// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_DISCIPLINE_REGISTRY_R01.hpp"
#include "GLONASS_SYMBOL_DISPLAY_R02.hpp"
// Current presentation candidate. Frozen R01 registry and symbol contracts unchanged.
namespace GLONASS::DISCIPLINE_DISPLAY {
namespace R=::GLONASS::DISCIPLINE_REGISTRY;
namespace D=::GLONASS::SYMBOL_DISPLAY;
namespace X=R::X; namespace S=R::S; namespace G=R::G;
using STATUS=R::STATUS;using U=R::U;
inline constexpr bool RELEASE_HOLD=true,NATIVE_QUALIFIED=false;
inline constexpr unsigned NAMING_REVISION=D::NAMING_REVISION;
struct LABEL {
 bool bound{};
 unsigned region_code_point{};
 D::NAME name{};
};
struct VIEW {
 R::VIEW source{};
 unsigned naming_revision{};
 LABEL label[R::CAPACITY]{};
 STATUS state{STATUS::HOLD};
};
constexpr bool same(const LABEL& a,const LABEL& b) noexcept {
 if(a.bound!=b.bound||a.region_code_point!=b.region_code_point||
 a.name.state!=b.name.state||a.name.revision!=b.name.revision)return false;
 // Only static adapter-owned text pointers are admitted; no arbitrary pointer dereference.
 return a.name.text==b.name.text;
}
constexpr STATUS build(const R::REGISTRY& registry,R::FAMILY family,const X::RECORD& symbols,
 G::CUSTODY custody,const S::PLAN& plan,U binding_revision,VIEW& out) noexcept {
 VIEW v{};
 auto status=R::build(registry,family,symbols,custody,plan,binding_revision,v.source);
 if(status!=STATUS::EXACT)return status;
 v.naming_revision=NAMING_REVISION;
 for(unsigned i=0;i<v.source.count;++i){
  const auto& l=v.source.link[i];
  if(!l.node.parent)continue; // root has no symbolic binding
  auto name=D::display(l.symbol.slot);
  if(name.state!=D::NAME_STATE::CURRENT||name.revision!=NAMING_REVISION)return STATUS::CONTRADICTED;
  v.label[i]={true,l.symbol.slot.region==D::LINKING_REGION?D::LINKING_CODE_POINT:0u,name};
 }
 v.state=STATUS::EXACT;out=v;return STATUS::EXACT;
}
// Recover canonical selected family, not the whole registry. Labels never become authority.
constexpr STATUS recover(const VIEW& v,const R::REGISTRY& expected,R::FAMILY family,
 const X::RECORD& symbols,G::CUSTODY custody,const S::PLAN& plan,U binding_revision,
 R::REGISTRY& out) noexcept {
 if(v.state!=STATUS::EXACT||v.naming_revision!=NAMING_REVISION)return STATUS::CONTRADICTED;
 VIEW e{};auto status=build(expected,family,symbols,custody,plan,binding_revision,e);
 if(status!=STATUS::EXACT)return status;
 if(v.source.count!=e.source.count)return STATUS::CONTRADICTED;
 for(unsigned i=0;i<e.source.count;++i)
  if(!same(v.label[i],e.label[i]))return STATUS::CONTRADICTED;
 return R::recover(v.source,expected,family,symbols,custody,plan,binding_revision,out);
}
constexpr bool fixtures() noexcept {
 constexpr G::CUSTODY custody{23,9,1,1};
 S::PLAN p{};if(S::uniform(12,1,p)!=STATUS::EXACT)return false;
 for(unsigned f=0;f<21;++f){
  X::RECORD x{};if(X::bind(X::CANONICAL,f,custody,p,1,x)!=STATUS::EXACT)return false;
  R::REGISTRY r{};r.catalog=1;r.revision=1;r.count=13;
  r.node[0]={{1,1,1},{2,1,1},{3,1,1},0,R::FAMILY(f),R::KIND::formal,{},0};
  for(unsigned i=1;i<13;++i)
   r.node[i]={{1,i+1,1},{2,i+1,1},{3,i+1,1},1,R::FAMILY(f),R::KIND::categorical,{},i};
  VIEW v{};R::REGISTRY restored{};
  if(build(r,R::FAMILY(f),x,custody,p,1,v)!=STATUS::EXACT||v.label[0].bound||
     recover(v,r,R::FAMILY(f),x,custody,p,1,restored)!=STATUS::EXACT||!R::same(r,restored))return false;
  for(unsigned i=1;i<13;++i){
   const bool linking=i==10||i==11;
   if(!v.label[i].bound||D::equal_text(v.label[i].name.text,D::LINKING)!=linking||
      v.label[i].region_code_point!=(linking?0x0142u:0u))return false;
  }
  auto bad=v;bad.label[10].name=D::historical_region_i(1);
  if(recover(bad,r,R::FAMILY(f),x,custody,p,1,restored)!=STATUS::CONTRADICTED||!R::same(r,restored))return false;
  bad=v;bad.label[11].region_code_point=0x006C;
  if(recover(bad,r,R::FAMILY(f),x,custody,p,1,restored)!=STATUS::CONTRADICTED)return false;
  bad=v;bad.naming_revision=1;
  if(recover(bad,r,R::FAMILY(f),x,custody,p,1,restored)!=STATUS::CONTRADICTED)return false;
  bad=v;++bad.source.link[10].node.source.record;
  if(recover(bad,r,R::FAMILY(f),x,custody,p,1,restored)!=STATUS::CONTRADICTED)return false;
 }
 return true;
}
// In-process view only, no raw pointer serialization; callable fixtures not executed.
}
