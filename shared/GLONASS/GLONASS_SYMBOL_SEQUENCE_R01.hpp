// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_MEASUREMENT_SUBDIVISION_R01.hpp"
// Exploratory symbolic metadata only. No arithmetic semantics for glyphs.
namespace GLONASS::SYMBOL_SEQUENCE {
namespace S=::GLONASS::MEASUREMENT_SUBDIVISION;
namespace F=S::F;
namespace C=S::C;
namespace G=S::G;
namespace T=S::T;
using STATUS=S::STATUS;
using U=S::U;
inline constexpr bool RELEASE_HOLD=true,NATIVE_QUALIFIED=false;
inline constexpr unsigned SYMBOLS=16,POSITIONS=12;
inline constexpr unsigned int CANONICAL[SYMBOLS]{
 0x4B,0x78,0x78,0x78,0x6B,0x78,0x78,0x78,
 0x79,0x78,0x78,0x78,0x7A,0x78,0x78,0x78};
enum class REGION:unsigned { D9_IV,OCTOBER11_II,JUNGLE_II,LEAF_EIRK_I,TERMINAL };
inline constexpr unsigned int LEAF_EIRK=0x0142;
struct SLOT {unsigned id{},offset{},group{};REGION region{REGION::TERMINAL};};
inline constexpr SLOT SLOTS[POSITIONS]{
 {1,1,0,REGION::D9_IV},{2,2,0,REGION::D9_IV},{3,3,0,REGION::D9_IV},
 {4,5,1,REGION::OCTOBER11_II},{5,6,1,REGION::OCTOBER11_II},{6,7,1,REGION::OCTOBER11_II},
 {7,9,2,REGION::JUNGLE_II},{8,10,2,REGION::JUNGLE_II},{9,11,2,REGION::JUNGLE_II},
 {10,13,3,REGION::LEAF_EIRK_I},{11,14,3,REGION::LEAF_EIRK_I},{12,15,3,REGION::TERMINAL}};
constexpr bool same(SLOT a,SLOT b) noexcept {
 return a.id==b.id&&a.offset==b.offset&&a.group==b.group&&a.region==b.region;
}
constexpr bool literal(const unsigned int (&s)[SYMBOLS]) noexcept {
 for(unsigned i=0;i<SYMBOLS;++i)if(s[i]!=CANONICAL[i])return false;
 return true;
}
// User did not prescribe a geometric edge or partition. Caller chooses explicitly.
// This bounded adapter associates one slot with each of twelve children of one edge.
// Slot labels do not determine length, angle, region coordinates or a numeric value.
struct BINDING {SLOT slot{};S::CHILD_ID child{};};
struct RECORD {
 unsigned int symbols[SYMBOLS]{};
 U binding_revision{};
 S::RECEIPT subdivision{};
 BINDING binding[POSITIONS]{};
 STATUS state{STATUS::HOLD};
};
constexpr STATUS bind(const unsigned int (&symbols)[SYMBOLS],unsigned edge,
 G::CUSTODY custody,const S::PLAN& plan,U revision,RECORD& out) noexcept {
 if(!literal(symbols)||!revision||plan.count!=POSITIONS)return STATUS::INVALID;
 RECORD r{};r.binding_revision=revision;
 auto status=S::subdivide(edge,custody,plan,r.subdivision);
 if(status!=STATUS::EXACT)return status;
 for(unsigned i=0;i<SYMBOLS;++i)r.symbols[i]=symbols[i];
 for(unsigned i=0;i<POSITIONS;++i)r.binding[i]={SLOTS[i],r.subdivision.child[i].id};
 r.state=STATUS::EXACT;out=r;return STATUS::EXACT;
}
constexpr STATUS verify(const RECORD& r,unsigned edge,G::CUSTODY custody,
 const S::PLAN& plan,U revision,F::SEGMENT& out) noexcept {
 if(r.state!=STATUS::EXACT||!literal(r.symbols)||!revision||
    r.binding_revision!=revision||plan.count!=POSITIONS)return STATUS::CONTRADICTED;
 F::SEGMENT restored{};
 auto status=S::reconstruct(r.subdivision,edge,custody,plan,restored);
 if(status!=STATUS::EXACT)return status;
 for(unsigned i=0;i<POSITIONS;++i)
  if(!same(r.binding[i].slot,SLOTS[i])||
     !S::same(r.binding[i].child,r.subdivision.child[i].id))return STATUS::CONTRADICTED;
 out=restored;return STATUS::EXACT;
}
// Reversible display permutation: first three triples rotate independently;
// final triple fixed, including terminal witness. No compression or geometry mutation.
struct ORDER {unsigned turn[3]{};};
constexpr bool valid(ORDER o) noexcept {
 for(unsigned i=0;i<3;++i)if(o.turn[i]>=3)return false;
 return true;
}
struct DISPLAY {ORDER order{};BINDING row[POSITIONS]{};STATUS state{STATUS::HOLD};};
constexpr STATUS pull_up(const RECORD& r,unsigned edge,G::CUSTODY custody,
 const S::PLAN& plan,U revision,ORDER order,DISPLAY& out) noexcept {
 if(!valid(order))return STATUS::INVALID;
 F::SEGMENT parent{};auto status=verify(r,edge,custody,plan,revision,parent);
 if(status!=STATUS::EXACT)return status;
 DISPLAY d{};d.order=order;
 for(unsigned i=0;i<POSITIONS;++i){
  unsigned g=i/3,j=i%3;
  unsigned k=g<3?3*g+(j+order.turn[g])%3:i;
  d.row[i]=r.binding[k];
 }
 d.state=STATUS::EXACT;out=d;return STATUS::EXACT;
}
constexpr STATUS unzip(const DISPLAY& d,const RECORD& r,unsigned edge,G::CUSTODY custody,
 const S::PLAN& plan,U revision,ORDER expected,F::SEGMENT& out) noexcept {
 if(d.state!=STATUS::EXACT||!valid(d.order)||!valid(expected))return STATUS::CONTRADICTED;
 for(unsigned i=0;i<3;++i)if(d.order.turn[i]!=expected.turn[i])return STATUS::CONTRADICTED;
 DISPLAY e{};auto status=pull_up(r,edge,custody,plan,revision,expected,e);
 if(status!=STATUS::EXACT)return status;
 for(unsigned i=0;i<POSITIONS;++i){
  if(!same(d.row[i].slot,e.row[i].slot)||!S::same(d.row[i].child,e.row[i].child))
   return STATUS::CONTRADICTED;
 }
 BINDING restored[POSITIONS]{};
 for(unsigned i=0;i<POSITIONS;++i){
  unsigned g=i/3,j=i%3;
  unsigned k=g<3?3*g+(j+expected.turn[g])%3:i;
  restored[k]=d.row[i];
 }
 for(unsigned i=0;i<POSITIONS;++i)
  if(!same(restored[i].slot,r.binding[i].slot)||!S::same(restored[i].child,r.binding[i].child))
   return STATUS::CONTRADICTED;
 return verify(r,edge,custody,plan,revision,out);
}
constexpr bool fixtures() noexcept {
 constexpr G::CUSTODY custody{23,9,1,1};
 S::PLAN plan{};if(S::uniform(12,1,plan)!=STATUS::EXACT)return false;
 RECORD r{};F::SEGMENT parent{};
 for(unsigned edge=0;edge<F::SEGMENTS;++edge){
  if(bind(CANONICAL,edge,custody,plan,1,r)!=STATUS::EXACT||
     verify(r,edge,custody,plan,1,parent)!=STATUS::EXACT||!F::same(parent,F::source(edge)))return false;
  for(unsigned a=0;a<3;++a)for(unsigned b=0;b<3;++b)for(unsigned c=0;c<3;++c){
   ORDER o{{a,b,c}};DISPLAY d{};
   if(pull_up(r,edge,custody,plan,1,o,d)!=STATUS::EXACT||
      d.row[11].slot.id!=12||d.row[9].slot.region!=REGION::LEAF_EIRK_I||
      unzip(d,r,edge,custody,plan,1,o,parent)!=STATUS::EXACT||
      !F::same(parent,F::source(edge)))return false;
  }
 }
 auto altered=r;altered.symbols[0]=0x6B;
 if(verify(altered,20,custody,plan,1,parent)!=STATUS::CONTRADICTED)return false;
 altered=r;altered.binding[9].slot.region=REGION::JUNGLE_II;
 if(verify(altered,20,custody,plan,1,parent)!=STATUS::CONTRADICTED)return false;
 altered=r;altered.binding[1].child=altered.binding[0].child;
 if(verify(altered,20,custody,plan,1,parent)!=STATUS::CONTRADICTED)return false;
 DISPLAY d{};ORDER o{{1,2,0}};
 if(pull_up(r,20,custody,plan,1,o,d)!=STATUS::EXACT)return false;
 auto tampered=d;tampered.row[11].slot.id=11;
 if(unzip(tampered,r,20,custody,plan,1,o,parent)!=STATUS::CONTRADICTED||
    unzip(d,r,20,custody,plan,1,{{0,2,0}},parent)!=STATUS::CONTRADICTED)return false;
 S::PLAN invalid{};if(S::uniform(11,2,invalid)!=STATUS::EXACT)return false;
 return bind(CANONICAL,20,custody,invalid,2,r)==STATUS::INVALID&&
 verify(r,20,custody,plan,1,parent)==STATUS::EXACT;
}
// Callable fixtures authored only. No native execution, codec, authentication,
// numerical operator definition, religious history or physical region claim.
}
