// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_DISCIPLINE_DISPLAY_R02.hpp"
// Canonical little-endian snapshot, verified against independent expected inputs.
namespace GLONASS::DISCIPLINE_DISPLAY_WIRE {
namespace V=::GLONASS::DISCIPLINE_DISPLAY;
namespace R=V::R; namespace X=V::X; namespace S=V::S; namespace G=V::G;
namespace D=V::D; namespace C=X::C;
using U=R::U;using STATUS=R::STATUS;
inline constexpr bool RELEASE_HOLD=true,NATIVE_QUALIFIED=false;
inline constexpr unsigned HEADER=304,ROW=162,MAX_BYTES=HEADER+ROW*R::CAPACITY;
struct FRAME {unsigned size{};unsigned char byte[MAX_BYTES]{};};
struct WRITER {
 FRAME& f;unsigned pos{};bool ok{true};
 constexpr void put(U v,unsigned n) noexcept {
  if(n>8||pos>MAX_BYTES||n>MAX_BYTES-pos){ok=false;return;}
  for(unsigned i=0;i<n;++i){f.byte[pos++]=static_cast<unsigned char>(v&255u);v>>=8;}
  if(v)ok=false;
 }
 constexpr void ref(R::REF r) noexcept {put(r.catalog,8);put(r.record,8);put(r.revision,8);}
 constexpr void rational(C::Q q) noexcept {
  if(!C::valid(q)||q.n<0){ok=false;return;}
  put(U(q.n),4);put(q.d,4);
 }
};
constexpr bool equal(const FRAME& a,const FRAME& b) noexcept {
 if(a.size!=b.size||a.size>MAX_BYTES)return false;
 for(unsigned i=0;i<a.size;++i)if(a.byte[i]!=b.byte[i])return false;
 return true;
}
// Canonical name is derived by revision and region. No pointers or native object bytes.
constexpr STATUS encode(const R::REGISTRY& registry,R::FAMILY family,const X::RECORD& symbols,
 G::CUSTODY custody,const S::PLAN& plan,U binding_revision,FRAME& out) noexcept {
 V::VIEW view{};
 auto status=V::build(registry,family,symbols,custody,plan,binding_revision,view);
 if(status!=STATUS::EXACT)return status;
 FRAME f{};WRITER w{f};
 w.put(0x324B4E4Cu,4); // ASCII LNK2
 w.put(1,2);w.put(V::NAMING_REVISION,2);
 w.put(unsigned(family),4);w.put(view.source.count,4);
 w.put(registry.catalog,8);w.put(registry.revision,8);
 w.put(binding_revision,8);w.put(plan.revision,8);
 w.put(custody.source_id,8);w.put(custody.geometry_id,8);
 w.put(custody.revision,8);w.put(custody.protocol_id,8);
 w.put(plan.count,4);w.put(D::LINKING_CODE_POINT,4);
 for(unsigned i=0;i<X::SYMBOLS;++i)w.put(symbols.symbols[i],4);
 for(unsigned i=0;i<=X::POSITIONS;++i)w.rational(plan.cut[i]);
 // 256 bytes above; reserve remaining header bytes as canonical zero.
 while(w.pos<HEADER)w.put(0,1);
 for(unsigned i=0;i<view.source.count;++i){
  const auto& l=view.source.link[i];const auto& n=l.node;
  const unsigned start=w.pos;
  w.ref(n.identity);w.ref(n.source);w.ref(n.definition);w.put(n.parent,8);
  w.put(unsigned(n.family),1);w.put(unsigned(n.kind),1);w.put(n.slot,1);
  w.put(n.parent?unsigned(l.symbol.slot.region):255u,1);
  w.ref(n.unit.definition);w.ref(n.unit.quantity);
  for(int d:n.unit.dimension)w.put(U(d+32),1);
  w.put(view.label[i].region_code_point,4);
  w.put(n.parent?l.symbol.slot.offset:255u,1);
  w.put(n.parent?l.symbol.slot.group:255u,1);
  w.put(n.parent?l.symbol.child.ordinal:255u,1);
  // Full child identity reconstructible from header custody, family edge,
  // partition revision and ordinal; interval repeated for explicit cross-check.
  if(n.parent){w.rational(l.symbol.child.lo);w.rational(l.symbol.child.hi);}
  else {w.put(0,8);w.put(0,8);}
  if(w.pos!=start+ROW)return STATUS::INVALID;
 }
 if(!w.ok||w.pos!=HEADER+ROW*view.source.count)return STATUS::INVALID;
 f.size=w.pos;out=f;return STATUS::EXACT;
}
// Verified reconstruction rather than untrusted standalone parsing.
// Exact canonical re-encoding rejects all noncanonical bytes and trailing data.
constexpr STATUS decode(const FRAME& input,const R::REGISTRY& expected,R::FAMILY family,
 const X::RECORD& symbols,G::CUSTODY custody,const S::PLAN& plan,U binding_revision,
 V::VIEW& out) noexcept {
 if(input.size<HEADER||input.size>MAX_BYTES)return STATUS::INVALID;
 FRAME canonical{};
 auto status=encode(expected,family,symbols,custody,plan,binding_revision,canonical);
 if(status!=STATUS::EXACT)return status;
 if(!equal(input,canonical))return STATUS::CONTRADICTED;
 V::VIEW restored{};
 status=V::build(expected,family,symbols,custody,plan,binding_revision,restored);
 if(status!=STATUS::EXACT)return status;
 out=restored;return STATUS::EXACT;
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
  r.node[10].kind=R::KIND::quantitative;
  r.node[10].unit={{4,1,1},{5,1,1},{1,1,-2,0,0,0,0}};
  FRAME b{},again{};V::VIEW v{};R::REGISTRY recovered{};
  if(encode(r,R::FAMILY(f),x,custody,p,1,b)!=STATUS::EXACT||
     decode(b,r,R::FAMILY(f),x,custody,p,1,v)!=STATUS::EXACT||
     V::recover(v,r,R::FAMILY(f),x,custody,p,1,recovered)!=STATUS::EXACT||
     !R::same(r,recovered)||encode(recovered,R::FAMILY(f),x,custody,p,1,again)!=STATUS::EXACT||
     !equal(b,again)||v.label[10].region_code_point!=0x0142)return false;
  // Every active byte position: single-bit mutation must fail.
  for(unsigned i=0;i<b.size;++i){
   b.byte[i]^=1;
   if(decode(b,r,R::FAMILY(f),x,custody,p,1,v)!=STATUS::CONTRADICTED)return false;
   b.byte[i]^=1;
  }
  --b.size;if(decode(b,r,R::FAMILY(f),x,custody,p,1,v)!=STATUS::CONTRADICTED)return false;
  b.size+=2;if(decode(b,r,R::FAMILY(f),x,custody,p,1,v)!=STATUS::CONTRADICTED)return false;
 }
 return true;
}
// No cryptographic authentication, external source content or native execution.
}
