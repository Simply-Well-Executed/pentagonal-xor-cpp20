// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_REVERSE_04.hpp"
namespace DAVINCI::REACTOR::FABRICNOTFABRIC {
namespace R=::GLONASS::RETURN_03;
namespace A=::GLONASS::RETURN_04;
using U=unsigned long long;
struct PREVIEW { R::COEFFICIENT coefficient; unsigned steps; int rotation; bool reverse,wire; };
inline constexpr PREVIEW SELECTED{ {797,448,1000},9,33,false,true };
enum class STATE { NOT_EVALUATED, PASS, FAIL, INCOMPLETE };
enum class REASON { INPUT_MISSING, NONE, DOMAIN_INVALID, DUPLICATE_ID, CAPACITY,
 ROUNDTRIP_UNAVAILABLE, ROUNDTRIP_MISMATCH, NATIVE_TEST_NOT_RUN };
struct LANE { U id{}; R::POINT point{}; };
struct FABRIC { LANE lane[9]{}; };
struct RECEIPT {
 FABRIC source{},output{};
 R::COEFFICIENT coefficient{};
 STATE state=STATE::NOT_EVALUATED;
 REASON reason=REASON::INPUT_MISSING;
 unsigned completed{};
 bool conjunction=true;
 bool reverse=false;
};
constexpr RECEIPT TRANSFORM(const FABRIC& f,R::COEFFICIENT c,bool reverse=false) noexcept {
 RECEIPT w{};w.source=f;w.output=f;w.coefficient=c;w.reverse=reverse;
 A::ABBY abby(c);
 if(!abby.valid()){w.state=STATE::FAIL;w.reason=REASON::DOMAIN_INVALID;w.conjunction=false;return w;}
 for(unsigned i=0;i<9;++i){
  if(!f.lane[i].id||!R::admissible(f.lane[i].point)){
   w.state=STATE::FAIL;w.reason=REASON::DOMAIN_INVALID;w.conjunction=false;return w;
  }
  for(unsigned j=0;j<i;++j)if(f.lane[i].id==f.lane[j].id){
   w.state=STATE::FAIL;w.reason=REASON::DUPLICATE_ID;w.conjunction=false;return w;
  }
 }
 FABRIC candidate=f;
 for(unsigned i=0;i<9;++i){
  auto p=f.lane[i].point;
  auto q=reverse?abby.REVERSE(p):abby.STEP(p);
  if(!q.valid){w.state=STATE::INCOMPLETE;w.reason=REASON::CAPACITY;return w;}
  auto back=reverse?abby.STEP(q):abby.REVERSE(q);
  if(!back.valid){w.state=STATE::INCOMPLETE;w.reason=REASON::ROUNDTRIP_UNAVAILABLE;return w;}
  if(!R::same(back,p)){w.state=STATE::FAIL;w.reason=REASON::ROUNDTRIP_MISMATCH;w.conjunction=false;return w;}
  candidate.lane[i].point=q;
  ++w.completed;
 }
 w.output=candidate;w.state=STATE::PASS;w.reason=REASON::NONE;return w;
}
struct HISTORY {
 FABRIC source{},current{};
 R::COEFFICIENT coefficient{};
 unsigned requested{},completed{};
 STATE state=STATE::NOT_EVALUATED;
 REASON reason=REASON::INPUT_MISSING;
 bool conjunction=true;
};
constexpr HISTORY TRAVERSE(FABRIC f,R::COEFFICIENT c,unsigned steps) noexcept {
 HISTORY h{};h.source=f;h.current=f;h.coefficient=c;h.requested=steps;
 if(!steps||steps>23){h.state=STATE::FAIL;h.reason=REASON::DOMAIN_INVALID;h.conjunction=false;return h;}
 for(unsigned i=0;i<steps;++i){
  auto w=TRANSFORM(h.current,c);
  h.conjunction=h.conjunction&&w.conjunction;
  h.state=w.state;h.reason=w.reason;
  if(w.state!=STATE::PASS)return h;
  h.current=w.output;++h.completed;
 }
 return h;
}
constexpr bool fixtures() noexcept {
 FABRIC f{};
 for(unsigned i=0;i<9;++i)f.lane[i]={i+1,{1,0,1,true}};
 auto w=TRANSFORM(f,SELECTED.coefficient);
 if(w.state!=STATE::PASS||w.completed!=9||!R::same(w.output.lane[0].point,{797000,357056,1000000,true}))return false;
 auto back=TRANSFORM(w.output,SELECTED.coefficient,true);
 if(back.state!=STATE::PASS)return false;
 for(unsigned i=0;i<9;++i)if(back.output.lane[i].id!=f.lane[i].id||!R::same(back.output.lane[i].point,f.lane[i].point))return false;
 auto h=TRAVERSE(f,SELECTED.coefficient,9);
 if(h.state!=STATE::INCOMPLETE||h.reason!=REASON::CAPACITY||h.completed!=1)return false;
 auto bad=f;bad.lane[8].id=1;
 if(TRANSFORM(bad,SELECTED.coefficient).reason!=REASON::DUPLICATE_ID)return false;
 return R::REGIME(SELECTED.coefficient)==R::RADIAL::CONTRACT&&
 RECEIPT{}.conjunction&&HISTORY{}.conjunction;
}
static_assert(fixtures());
}
// Nine independently identified planar lanes, not a general 9D linear map.
// PRIMEJEWEL integer-channel mapping and game-event rewind remain pending.
