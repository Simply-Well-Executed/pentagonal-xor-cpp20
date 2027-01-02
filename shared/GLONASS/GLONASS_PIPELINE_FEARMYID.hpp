// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_PIPELINE_THAILONGA.hpp"
namespace GLONASS::PIPELINE::FEARMYID {
namespace T=GLONASS::PIPELINE::THAILONGA;
using T::U;
enum class OBLIGATION:unsigned { INTEGRITY=1,PRECISION,PROVENANCE,PERMANENCE };
struct POINT { int x,y,z; };
inline constexpr POINT VERTICES[4]={{1,1,1},{1,-1,-1},{-1,1,-1},{-1,-1,1}};
constexpr int EDGE2(unsigned i,unsigned j) noexcept {
 if(i>=4||j>=4)return -1;
 auto a=VERTICES[i],b=VERTICES[j];
 int x=a.x-b.x,y=a.y-b.y,z=a.z-b.z;
 return x*x+y*y+z*z;
}
constexpr int VOLUME_TIMES_SIX() noexcept {
 auto a=VERTICES[0],b=VERTICES[1],c=VERTICES[2],d=VERTICES[3];
 int x=b.x-a.x,y=b.y-a.y,z=b.z-a.z;
 int p=c.x-a.x,q=c.y-a.y,r=c.z-a.z;
 int u=d.x-a.x,v=d.y-a.y,w=d.z-a.z;
 int det=x*(q*w-r*v)-y*(p*w-r*u)+z*(p*v-q*u);
 return det<0?-det:det;
}
constexpr bool GEOMETRY() noexcept {
 int x=0,y=0,z=0;unsigned edges=0;
 for(unsigned i=0;i<4;++i){
  x+=VERTICES[i].x;y+=VERTICES[i].y;z+=VERTICES[i].z;
  for(unsigned j=i+1;j<4;++j){if(EDGE2(i,j)!=8)return false;++edges;}
 }
 return !x&&!y&&!z&&edges==6&&VOLUME_TIMES_SIX()==16;
}
static_assert(GEOMETRY());
enum class EVIDENCE:unsigned { MISSING=0,PENDING,RECONCILED,CONTRADICTED };
enum class RESULT:unsigned { HOLD=1,REJECTED,THROW_ELIGIBLE };
struct CELL {
 T::FOOTBALL descriptor{};
 T::LAYER layer=T::LAYER::PHYSICAL;
 OBLIGATION obligation=OBLIGATION::INTEGRITY;
 U receipt{},parent_receipt{},previous_receipt{},sequence{};
 EVIDENCE state=EVIDENCE::MISSING;
};
struct HALO { CELL cells[28]{}; };
struct FUNSION { T::FOOTBALL descriptor{}; HALO halo{}; };
struct REPORT { RESULT state=RESULT::HOLD; unsigned reconciled{}; };
// Layer-major, obligation-minor canonical chain. Missing cells can interrupt
// the chain; a contradictory or malformed supplied cell always rejects.
constexpr REPORT RECONCILE(const T::FOOTBALL& f,const T::QUALIFICATION& q,
 const FUNSION& s) noexcept {
 if(!T::VALID(f)||!T::SAME(f,q.descriptor)||!T::SAME(f,s.descriptor))
  return {RESULT::REJECTED,0};
 bool pending=false;unsigned count=0;
 for(unsigned i=0;i<28;++i){
  const auto& c=s.halo.cells[i];
  if(c.state==EVIDENCE::CONTRADICTED)return {RESULT::REJECTED,count};
  if(c.state==EVIDENCE::MISSING){pending=true;continue;}
  if(c.state!=EVIDENCE::PENDING&&c.state!=EVIDENCE::RECONCILED)
   return {RESULT::REJECTED,count};
  if(!T::SAME(f,c.descriptor)||static_cast<unsigned>(c.layer)!=i/4+1||
     static_cast<unsigned>(c.obligation)!=i%4+1||c.sequence!=i+1)
   return {RESULT::REJECTED,count};
  if(c.state==EVIDENCE::PENDING){pending=true;continue;}
  if(!c.receipt||!c.parent_receipt)return {RESULT::REJECTED,count};
  const auto& layer=q.layer[i/4];
  U parent=i%4==3?layer.permanence.receipt:layer.halo.receipt;
  if(c.parent_receipt!=parent)return {RESULT::REJECTED,count};
  for(unsigned j=0;j<i;++j)
   if(s.halo.cells[j].state==EVIDENCE::RECONCILED&&
      s.halo.cells[j].receipt==c.receipt)return {RESULT::REJECTED,count};
  for(unsigned j=0;j<7;++j)
   if(c.receipt==q.layer[j].halo.receipt||c.receipt==q.layer[j].permanence.receipt)
    return {RESULT::REJECTED,count};
  if(i==0){if(c.previous_receipt)return {RESULT::REJECTED,count};}
  else if(s.halo.cells[i-1].state==EVIDENCE::RECONCILED){
   if(c.previous_receipt!=s.halo.cells[i-1].receipt)return {RESULT::REJECTED,count};
  }else pending=true;
  ++count;
 }
 auto t=T::QUALIFY(f,q);
 if(t==T::RESULT::REJECTED)return {RESULT::REJECTED,count};
 if(pending||count!=28||t!=T::RESULT::THROWN)return {RESULT::HOLD,count};
 return {RESULT::THROW_ELIGIBLE,count};
}
// Eligibility is not submission. Existing THAILONGA PIPE remains authoritative.
constexpr T::RESULT THROW(T::PIPE& pipe,const T::FOOTBALL& f,
 const T::QUALIFICATION& q,const FUNSION& s) noexcept {
 auto r=RECONCILE(f,q,s);
 if(r.state==RESULT::REJECTED)return T::RESULT::REJECTED;
 if(r.state!=RESULT::THROW_ELIGIBLE)return T::RESULT::HOLD;
 return pipe.THROW(f,q);
}
}
// Structural witnesses only; no authenticated, durable or physical submission.
