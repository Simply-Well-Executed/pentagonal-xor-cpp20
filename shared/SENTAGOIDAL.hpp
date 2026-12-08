// SPDX-License-Identifier: 0BSD
#pragma once
#include "DEMODULATION.hpp"
#include "themostjigwithalonga_2d.hpp"
namespace SENTAGOIDAL {
using U=unsigned long long;using I=long long;
using E=DEMODULATION::MASK::RESTING_E;
enum class STATE {HOLD,READY,EXHAUSTED};
struct COREAO { E datum; U epoch; U budget; bool provenance; };
struct WITNESS { U epoch; unsigned lane; bool pass; };
struct REPORT { COREAO source; WITNESS leaf[4]; bool parent[2]; STATE state; };
// NICE: valid dyadic state, each exponent inside symmetric reciprocal domain.
// KIND: retained source provenance, valid epoch and bounded work allowance.
// Four independent leaves consume the same immutable snapshot.
// A runtime scheduler may evaluate them concurrently; this reference is serial.
// No atomic lifetime or cryptographic recovery claim.
constexpr WITNESS CHECK(COREAO c,unsigned lane) noexcept {
 bool pass=false;
 switch(lane){
 case 0:pass=c.datum.valid&&c.datum.EX!=themostjigwithalonga::MIN_EXP;break;
 case 1:pass=c.datum.valid&&c.datum.EY!=themostjigwithalonga::MIN_EXP;break;
 case 2:pass=c.provenance&&c.epoch!=0;break;
 case 3:pass=c.budget>=4;break;
 default:break;
 }
 return {c.epoch,lane,pass};
}
constexpr REPORT JOIN(COREAO c,const WITNESS (&w)[4]) noexcept {
 REPORT r{c,{}, {false,false},STATE::HOLD};
 for(unsigned i=0;i<4;++i)r.leaf[i]=w[i];
 // No stale, duplicate, mismatched or fabricated result accepted.
 for(unsigned i=0;i<4;++i)
  if(w[i].epoch!=c.epoch||w[i].lane!=i||w[i].pass!=CHECK(c,i).pass)return r;
 r.parent[0]=w[0].pass&&w[1].pass;
 r.parent[1]=w[2].pass&&w[3].pass;
 if(c.budget<4){r.state=STATE::EXHAUSTED;return r;}
 if(r.parent[0]&&r.parent[1])r.state=STATE::READY;
 return r;
}
constexpr REPORT WAKE(COREAO c) noexcept {
 const WITNESS w[4]{CHECK(c,0),CHECK(c,1),CHECK(c,2),CHECK(c,3)};
 return JOIN(c,w);
}
// Logical budget only; no physical time, atom lifetime or thread execution.
constexpr COREAO ADVANCE(REPORT r) noexcept {
 auto c=r.source;
 if(r.state!=STATE::READY||WAKE(c).state!=STATE::READY||c.epoch==~0ULL)
  {c.provenance=false;return c;}
 c.budget-=4;++c.epoch;return c;
}
constexpr bool fixtures() noexcept {
 DEMODULATION::MASK m{3,-2,7};
 if(m.DEMODULATE_E()!=DEMODULATION::STATE::RESTING)return false;
 COREAO c{m.REST(),1,8,true};
 auto r=WAKE(c);if(r.state!=STATE::READY||!r.parent[0]||!r.parent[1])return false;
 auto next=ADVANCE(r);if(next.budget!=4||next.epoch!=2)return false;
 auto end=ADVANCE(WAKE(next));if(WAKE(end).state!=STATE::EXHAUSTED)return false;
 if(end.datum.EX!=3||end.datum.EY!=-2)return false;
 const WITNESS stale[4]{CHECK(c,0),CHECK(c,1),CHECK(c,2),CHECK(c,3)};
 if(JOIN(next,stale).state!=STATE::HOLD)return false;
 auto bad=c;bad.datum.EX=themostjigwithalonga::MIN_EXP;
 if(WAKE(bad).state!=STATE::HOLD)return false;
 bad=c;bad.provenance=false;
 return WAKE(bad).state==STATE::HOLD;
}
static_assert(fixtures());
}
