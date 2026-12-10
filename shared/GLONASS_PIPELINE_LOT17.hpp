// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_PIPELINE_LOT16.hpp"
namespace GLONASS::PIPELINE::LOT17 {
namespace L=::GLONASS::PIPELINE::LOT16;
using L::U;using L::POINT;using L::RECORD;
struct STATE { RECORD record{}; unsigned phase{},pc{}; };
constexpr bool VALID(STATE s) noexcept {
 return L::VALID(s.record)&&s.phase<4&&s.pc<4;
}
constexpr bool SAME(STATE a,STATE b) noexcept {
 return L::SAME(a.record.custody,b.record.custody)&&
 L::SAME(a.record.point,b.record.point)&&a.phase==b.phase&&a.pc==b.pc;
}
enum class OP { PSH=1,JMP=2 };
struct STEP { STATE before{},after{}; OP op{}; bool valid{}; };
constexpr STEP PSH(STATE s) noexcept {
 if(!VALID(s))return {};
 auto t=s;auto p=s.record.point;
 t.record.point={-p.y,p.x,p.z};t.phase=(s.phase+1)%4;
 return {s,t,OP::PSH,true};
}
constexpr STEP JMP(STATE s) noexcept {
 if(!VALID(s))return {};
 auto t=s;t.pc=(s.pc+1)%4;
 return {s,t,OP::JMP,true};
}
struct PATH { STEP first{},second{}; bool valid{}; };
constexpr PATH MSH(STATE s) noexcept {
 auto a=PSH(s);if(!a.valid)return {};
 auto b=JMP(a.after);return {a,b,b.valid};
}
constexpr PATH RSH(STATE s) noexcept {
 auto a=JMP(s);if(!a.valid)return {};
 auto b=PSH(a.after);return {a,b,b.valid};
}
constexpr bool VERIFY_STEP(STEP s) noexcept {
 if(!s.valid||!VALID(s.before)||!VALID(s.after))return false;
 auto e=s.op==OP::PSH?PSH(s.before):s.op==OP::JMP?JMP(s.before):STEP{};
 return e.valid&&SAME(e.after,s.after);
}
constexpr bool VERIFY_PATH(PATH p,STATE origin,OP first,OP second) noexcept {
 return p.valid&&p.first.op==first&&p.second.op==second&&
 SAME(origin,p.first.before)&&VERIFY_STEP(p.first)&&VERIFY_STEP(p.second)&&
 SAME(p.first.after,p.second.before);
}
// Anti-shadow: compare the entire state including phase and PC, not pixels.
struct REPORT { STATE origin{}; PATH msh{},rsh{}; bool bond{}; };
constexpr REPORT SENTOGON(STATE s,PATH a,PATH b) noexcept {
 return {s,a,b,VALID(s)&&VERIFY_PATH(a,s,OP::PSH,OP::JMP)&&
 VERIFY_PATH(b,s,OP::JMP,OP::PSH)&&SAME(a.second.after,b.second.after)};
}
constexpr REPORT SENTOGON(STATE s) noexcept {return SENTOGON(s,MSH(s),RSH(s));}
// Separate phase and PC tags distinguish even rotationally symmetric points.
constexpr bool SHADOW(STATE origin) noexcept {
 if(!VALID(origin))return false;
 STATE rows[16]{};unsigned n=0;
 auto a=origin;
 for(unsigned i=0;i<4;++i){
  auto b=a;
  for(unsigned j=0;j<4;++j){
   if(!SENTOGON(b).bond)return false;
   for(unsigned k=0;k<n;++k)if(SAME(rows[k],b))return false;
   rows[n++]=b;
   auto next=JMP(b);if(!next.valid)return false;b=next.after;
  }
  if(!SAME(b,a))return false;
  auto next=PSH(a);if(!next.valid)return false;a=next.after;
 }
 return n==16&&SAME(a,origin);
}
constexpr bool FIXTURES() noexcept {
 STATE s{{{1,2,3,4,5,6},{3,4,5}},0,0};
 if(!SHADOW(s)||!SENTOGON(s).bond)return false;
 auto p=PSH(s);if(!L::SAME(p.after.record.point,{-4,3,5}))return false;
 auto a=MSH(s);a.second.after.record.custody.source=7;
 if(SENTOGON(s,a,RSH(s)).bond)return false;
 s.record.point={0,0,0};if(!SHADOW(s))return false;
 s.phase=4;return !SHADOW(s)&&!PSH(s).valid&&!JMP(s).valid;
}
static_assert(FIXTURES());
}
// Bounded abstract state machine; no physical shadow rendering or authentication.
