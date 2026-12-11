// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_OCTOBER11.hpp"
#include "GLONASS_LINKING_TWIST.hpp"
namespace GLONASS::OCTOBER11_LADDERDI {
using U=unsigned long long;
using STATUS=OCTOBER11::STATUS;
namespace L=LINKING_TWIST;
inline constexpr unsigned RUNGS=7,REVISION=2;
inline constexpr bool RELEASE_HOLD=true;
struct ROUTE { U subject{},revision{}; U rung[RUNGS]{}; unsigned turns[RUNGS]{}; };
constexpr bool valid(const ROUTE& r) noexcept {
 if(!r.subject||!r.revision)return false;
 for(unsigned i=0;i<RUNGS;++i){
  if(!r.rung[i])return false;
  for(unsigned j=0;j<i;++j)if(r.rung[i]==r.rung[j])return false;
 }
 return true;
}
constexpr bool same(const ROUTE& a,const ROUTE& b) noexcept {
 if(a.subject!=b.subject||a.revision!=b.revision)return false;
 for(unsigned i=0;i<RUNGS;++i)if(a.rung[i]!=b.rung[i]||a.turns[i]!=b.turns[i])return false;
 return true;
}
struct BRANCH {unsigned id{},word{};};
struct DIVISION {BRANCH branch[2]{};};
constexpr bool same(BRANCH a,BRANCH b) noexcept {return a.id==b.id&&a.word==b.word;}
constexpr bool same(DIVISION a,DIVISION b) noexcept {
 return same(a.branch[0],b.branch[0])&&same(a.branch[1],b.branch[1]);
}
// Proposed computational meanings, not established biological mechanisms.
// VE duplicates the word into separately addressed sibling records.
constexpr DIVISION VE(unsigned word) noexcept {return {{{1,word},{2,word}}};}
// GE segregates complementary bit positions; each sibling retains its ID.
constexpr DIVISION GE(DIVISION v) noexcept {
 return {{{v.branch[0].id,v.branch[0].word&0xAAu},
          {v.branch[1].id,v.branch[1].word&0x55u}}};
}
constexpr unsigned rotate_left(unsigned v,unsigned n) noexcept {
 n%=8;return ((v<<n)|(v>>(8-n)))&255u;
}
constexpr unsigned rotate_right(unsigned v,unsigned n) noexcept {
 return rotate_left(v,(8-n%8)%8);
}
struct RUNG {
 unsigned layer{},input{},output{};
 U route{};
 DIVISION ve{},ge{},twisted{};
 L::WITNESS linking{};
 bool present=false;
};
constexpr STATUS step(unsigned word,unsigned index,const ROUTE& route,RUNG& out) noexcept {
 if(word>255||index>=RUNGS||!valid(route))return STATUS::INVALID;
 RUNG r{};r.layer=7-index;r.input=word;r.route=route.rung[index];
 r.ve=VE(word);r.ge=GE(r.ve);
 L::ROUTE twist{r.route,route.revision,0,route.turns[index],true};
 if(L::build({1,2},twist,r.linking)!=L::STATUS::EXACT)return STATUS::INVALID;
 unsigned swap=route.turns[index]%2;
 r.twisted.branch[0]=r.ge.branch[swap];r.twisted.branch[1]=r.ge.branch[1-swap];
 // Project-local bit-position rotation, distinct from physical conductor twist.
 r.output=rotate_left(r.twisted.branch[0].word|r.twisted.branch[1].word,index+1);
 r.present=true;out=r;return STATUS::EXACT;
}
struct TRACE {ROUTE route{};RUNG rung[RUNGS]{};unsigned terminal{};unsigned completed{};};
constexpr STATUS begin(const ROUTE& route,TRACE& out) noexcept {
 if(!valid(route))return STATUS::INVALID;
 TRACE t{};t.route=route;t.terminal=OCTOBER11::BOOKMARK;out=t;return STATUS::EXACT;
}
constexpr STATUS verify_prefix(const TRACE& t,const ROUTE& expected) noexcept {
 if(!valid(expected)||t.completed>RUNGS)return STATUS::INVALID;
 if(!same(t.route,expected))return STATUS::CONTRADICTED;
 unsigned word=OCTOBER11::BOOKMARK;
 for(unsigned i=0;i<t.completed;++i){
  const auto& r=t.rung[i];if(!r.present)return STATUS::HOLD;
  RUNG e{};if(step(word,i,expected,e)!=STATUS::EXACT)return STATUS::INVALID;
  L::PAIR p{};
  if(r.layer!=e.layer||r.input!=word||r.route!=e.route||r.output!=e.output||
    !same(r.ve,e.ve)||!same(r.ge,e.ge)||!same(r.twisted,e.twisted)||
    L::recover(r.linking,{1,2},e.linking.route,p)!=L::STATUS::EXACT)
   return STATUS::CONTRADICTED;
  word=r.output;
 }
 for(unsigned i=t.completed;i<RUNGS;++i)if(t.rung[i].present)return STATUS::CONTRADICTED;
 return t.terminal==word?STATUS::EXACT:STATUS::CONTRADICTED;
}
constexpr STATUS advance(TRACE& t,const ROUTE& expected) noexcept {
 auto s=verify_prefix(t,expected);if(s!=STATUS::EXACT)return s;
 if(t.completed==RUNGS)return STATUS::HOLD;
 RUNG r{};s=step(t.terminal,t.completed,expected,r);if(s!=STATUS::EXACT)return s;
 t.rung[t.completed++]=r;t.terminal=r.output;return STATUS::EXACT;
}
constexpr STATUS recover(const TRACE& t,const ROUTE& expected,unsigned& out) noexcept {
 auto s=verify_prefix(t,expected);if(s!=STATUS::EXACT)return s;
 if(t.completed!=RUNGS)return STATUS::HOLD;
 unsigned word=t.terminal;
 for(unsigned i=RUNGS;i>0;--i){
  const auto& r=t.rung[i-1];
  word=rotate_right(word,i);
  if(word!=(r.twisted.branch[0].word|r.twisted.branch[1].word)||word!=r.input)
   return STATUS::CONTRADICTED;
 }
 if(word!=OCTOBER11::BOOKMARK)return STATUS::CONTRADICTED;
 out=word;return STATUS::EXACT;
}
constexpr bool fixtures() noexcept {
 ROUTE r{1,2,{1,2,3,4,5,6,7},{1,2,3,4,5,6,7}};
 TRACE t{};unsigned out=0;
 if(begin(r,t)!=STATUS::EXACT||recover(t,r,out)!=STATUS::HOLD)return false;
 for(unsigned i=0;i<RUNGS;++i)if(advance(t,r)!=STATUS::EXACT)return false;
 if(recover(t,r,out)!=STATUS::EXACT||out!=OCTOBER11::BOOKMARK)return false;
 auto bad=t;bad.rung[3].ge.branch[0].word^=1;
 if(recover(bad,r,out)!=STATUS::CONTRADICTED)return false;
 bad=t;bad.rung[3].present=false;
 if(recover(bad,r,out)!=STATUS::HOLD)return false;
 auto wrong=r;wrong.turns[0]+=2;
 return recover(t,wrong,out)==STATUS::CONTRADICTED;
}
static_assert(fixtures());
}
