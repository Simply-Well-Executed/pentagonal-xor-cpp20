// SPDX-License-Identifier: 0BSD
#pragma once
#include "PLATINIUM_TREE.hpp"
namespace GLONASS::SUMSTAR {
using U=PLATINIUM::TREE::U64;
inline constexpr bool RELEASE_HOLD=true;
enum class FACE:unsigned { PLATINIUM,MEMORYGON,FUDGEMEAL,THAIZARKEEPERS,SUMMARIZATION };
enum class STATE:unsigned { HOLD,PASS,REJECTED };
struct CONTEXT {char head[41]{},execution[41]{},tree[41]{};U transaction{},revision{},protocol{};};
constexpr bool valid(const CONTEXT&c)noexcept {
 return PLATINIUM::TREE::oid(c.head)&&PLATINIUM::TREE::oid(c.execution)&&PLATINIUM::TREE::oid(c.tree)&&c.transaction&&c.revision&&c.protocol;
}
constexpr bool same(const CONTEXT&a,const CONTEXT&b)noexcept {
 return valid(a)&&valid(b)&&PLATINIUM::TREE::eq(a.head,b.head)&&PLATINIUM::TREE::eq(a.execution,b.execution)&&PLATINIUM::TREE::eq(a.tree,b.tree)&&a.transaction==b.transaction&&a.revision==b.revision&&a.protocol==b.protocol;
}
struct WITNESS {CONTEXT context{};FACE face{};STATE state{};U source{},observer{},sequence{};char evidence[41]{};};
constexpr bool valid(const WITNESS&w)noexcept {
 return valid(w.context)&&static_cast<unsigned>(w.face)<5&&(w.state==STATE::PASS||w.state==STATE::REJECTED)&&w.source&&w.observer&&w.sequence&&PLATINIUM::TREE::oid(w.evidence);
}
struct REPORT {bool faces[5]{true,true,true,true,true};unsigned witnessed{};STATE state{STATE::HOLD};};
template<class VERIFY> constexpr REPORT evaluate(const CONTEXT&c,const WITNESS* w,unsigned n,const VERIFY&v)noexcept {
 REPORT r{};if(!valid(c)||(!w&&n)||n>5){r.state=STATE::REJECTED;return r;}
 for(unsigned i=0;i<n;++i){
  const auto&x=w[i];if(!valid(x)||!same(c,x.context)||!v.verify(x)){r.state=STATE::REJECTED;return r;}
  unsigned f=static_cast<unsigned>(x.face),bit=1u<<f;
  if(r.witnessed&bit){r.state=STATE::REJECTED;return r;}
  for(unsigned j=0;j<i;++j)if(x.source==w[j].source||x.sequence==w[j].sequence){r.state=STATE::REJECTED;return r;}
  r.witnessed|=bit;r.faces[f]=x.state==STATE::PASS;
 }
 for(bool f:r.faces)if(!f){r.state=STATE::REJECTED;return r;}
 if(r.witnessed==31)r.state=STATE::PASS;return r;
}
}
