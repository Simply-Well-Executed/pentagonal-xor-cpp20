// SPDX-License-Identifier: 0BSD
#pragma once
#include "BOOLEANSTAR.hpp"
namespace swe::geometry::phasingstar {
namespace B=booleanstar;
enum class STATUS { HOLD,READY,INVALID };
struct PHASOR { int x{},y{}; };
constexpr PHASOR AXIS(unsigned q) noexcept {
 switch(q){case 0:return {1,0};case 1:return {0,1};case 2:return {-1,0};case 3:return {0,-1};default:return {};}
}
// Phase is relative to a known reference; no quantum or astronomical claim.
struct BIT { bool value=true; bool present=true; };
struct SYMBOL { PHASOR phase{}; bool present=false; };
struct DECODED { BIT bit{true,false}; STATUS status=STATUS::HOLD; };
constexpr SYMBOL ENCODE(BIT b,unsigned reference=0) noexcept {
 if(!b.present||reference>=4)return {};
 return {AXIS((reference+2*unsigned(b.value))%4),true};
}
constexpr DECODED DECODE(SYMBOL s,unsigned reference=0) noexcept {
 if(reference>=4)return {{true,false},STATUS::INVALID};
 if(!s.present)return {};
 auto a=AXIS(reference);
 if(s.phase.x==a.x&&s.phase.y==a.y)return {{false,true},STATUS::READY};
 if(s.phase.x==-a.x&&s.phase.y==-a.y)return {{true,true},STATUS::READY};
 return {{true,false},STATUS::INVALID};
}
constexpr SYMBOL TURN(SYMBOL s,unsigned quarters) noexcept {
 if(!s.present)return {};
 unsigned q=0;for(;q<4;++q){auto a=AXIS(q);if(a.x==s.phase.x&&a.y==s.phase.y)break;}
 if(q==4)return {};
 return {AXIS((q+quarters%4)%4),true};
}
// Keep original BOOLEANSTAR source and operator policies. Display only one bit;
// A/B are derived complementary switches, never independent information bits.
template<const pentastar::Star& Source=B::STATIC_SOURCE>
struct PHASINGSTAR {
 struct VIEW { B::VIEW star{}; SYMBOL signal{}; BIT bit{true,false}; bool valid=false; };
 static constexpr VIEW PROJECT(BIT bit,unsigned reference=0) noexcept {
  if(!bit.present||reference>=4)return {};
  auto star=B::project(Source,{bit.value,!bit.value});
  return {star,ENCODE(bit,reference),bit,star.valid};
 }
 static constexpr DECODED GATE(B::OP op,BIT a,BIT b) noexcept {
  if(!a.present||(!b.present&&op!=B::OP::NOP))return {};
  auto r=B::evaluate(op,a.value,b.value);
  if(r.status==B::STATUS::HOLD)return {};
  if(r.status!=B::STATUS::READY)return {{true,false},STATUS::INVALID};
  return {{r.value,true},STATUS::READY};
 }
};
constexpr bool FIXTURES() noexcept {
 using T=PHASINGSTAR<>;
 for(unsigned ref=0;ref<4;++ref)for(unsigned i=0;i<2;++i){
  BIT b{bool(i),true};auto s=ENCODE(b,ref);auto d=DECODE(s,ref);
  if(d.status!=STATUS::READY||d.bit.value!=b.value)return false;
  auto flipped=DECODE(TURN(s,2),ref),restored=DECODE(TURN(TURN(s,2),2),ref);
  if(flipped.status!=STATUS::READY||flipped.bit.value==b.value||restored.bit.value!=b.value)return false;
  if(DECODE(TURN(s,1),ref).status!=STATUS::INVALID)return false;
  auto v=T::PROJECT(b,ref);if(!v.valid||v.star.switches.A==v.star.switches.B)return false;
  for(unsigned j=0;j<2;++j)for(unsigned op=0;op<16;++op){
   auto r=T::GATE(static_cast<B::OP>(op),b,{bool(j),true});
   if(r.status!=STATUS::READY||r.bit.value!=bool((op>>(2*i+j))&1))return false;
  }
 }
 return DECODE(ENCODE({true,false})).status==STATUS::HOLD&&
 T::GATE(B::OP::AND,{false,true},{true,false}).status==STATUS::HOLD&&
 !T::GATE(B::OP::NOP,{false,true},{true,false}).bit.value&&
 DECODE({{0,0},true}).status==STATUS::INVALID;
}
static_assert(FIXTURES());
}
