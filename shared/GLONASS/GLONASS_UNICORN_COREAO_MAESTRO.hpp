// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_UNICORN_PARTITION_XY.hpp"
namespace GLONASS::UNICORN::COREAO_MAESTRO {
namespace X=::GLONASS::UNICORN::PARTITION_XY;
namespace S=X::S;namespace T=X::T;using U=X::U;
// IłI (U+0049 U+0142 U+0049): local conductor role, not a replacement
// for existing PENTAGONAL_BRIDGE or SUNGMISTAR primitives.
inline constexpr unsigned ILI[3]={0x49,0x142,0x49};
// Common 300 Hz logical grid: TX every 3, render every 4 or 5 alternating
// (100 Hz admission gate remains authoritative), display every 5.
// The render gate has 2 of 3 TX opportunities, not uniform 15 ms spacing.
struct TINTIN {U beat{},tx{},render{},display{};};
struct CUE {U beat{};bool tx{},prepare{},render{},display{};};
constexpr bool tick(TINTIN& t,CUE& out) noexcept {
 if(t.beat==~U{0}||t.tx!=t.beat/3||t.display!=t.beat/5||
 t.render!=t.tx-t.tx/3-(t.tx%3?1:0))return false;
 auto n=t;++n.beat;CUE c{};c.beat=n.beat;
 if(n.beat%3==0){c.tx=true;++n.tx;c.prepare=(n.tx-1)%3==0;
  c.render=!c.prepare;if(c.render)++n.render;}
 if(n.beat%5==0){c.display=true;++n.display;}
 t=n;out=c;return true;
}
// One conductor owns paired partition access. No frame is admitted solely
// because a beat occurred. Explicit source, identical frame witness trio
// and both spatial lanes are required; no synthetic readiness.
template<unsigned B,unsigned N=3> class COREAO {
 X::PIPE<B,N> pipe_;
 TINTIN clock_{};
 struct SCORE {U id{},last{};S::WITNESS frame[3]{};bool bound{},read{};};
 SCORE score_[N]{};unsigned head_{},tail_{},used_{};
 U permit_{},spent_{};
 constexpr SCORE* find(U id) noexcept {
  for(unsigned i=0;i<used_;++i){auto& s=score_[(head_+i)%N];if(s.id==id)return &s;}return nullptr;
 }
 static constexpr bool same(S::WITNESS a,S::WITNESS b) noexcept {
  return a.sequence==b.sequence&&a.source==b.source&&a.origin==b.origin;
 }
public:
 explicit constexpr COREAO(U x,U y) noexcept:pipe_(x,y){}
 COREAO(const COREAO&)=delete;COREAO& operator=(const COREAO&)=delete;
 constexpr bool beat(CUE& c) noexcept {
  if(!tick(clock_,c))return false;
  if(c.render)permit_=clock_.render;
  return true;
 }
 constexpr T::STATUS reserve(U id,U source,U last) noexcept {
  if(permit_==spent_)return T::STATUS::HOLD;
  if(used_==N)return T::STATUS::BACKPRESSURE;
  auto r=pipe_.reserve(id,source,last);if(r!=T::STATUS::READY)return r;
  SCORE s{};s.id=id;s.last=last;score_[tail_]=s;tail_=(tail_+1)%N;++used_;
  spent_=permit_;return r;
 }
 constexpr bool prepare(U id,bool y,S::TINGZING& c) noexcept {
  return find(id)&&pipe_.prepare(id,y,c);
 }
 constexpr bool populate(U id,bool y,unsigned i,const S::SLIDINGLONGAS<B>& v,S::TINGZING& c) noexcept {
  auto* s=find(id);if(!s||v.frame[2].sequence!=s->last)return false;
  if(s->bound)for(unsigned j=0;j<3;++j)if(!same(s->frame[j],v.frame[j]))return false;
  if(!pipe_.populate(id,y,i,v,c))return false;
  if(!s->bound){for(unsigned j=0;j<3;++j)s->frame[j]=v.frame[j];s->bound=true;}
  return true;
 }
 constexpr bool seal(U id,bool y) noexcept{return find(id)&&pipe_.seal(id,y);}
 // Atomic pair copy at the caller's chosen display beat. The caller must
 // separately pace and present individual frames within the triple.
 constexpr bool read(U id,S::PAGE<B>& x,S::PAGE<B>& y) noexcept {
  if(!used_||clock_.beat==0||clock_.beat%5||score_[head_].id!=id||!score_[head_].bound)return false;
  if(!pipe_.read(id,x,y))return false;score_[head_].read=true;return true;
 }
 constexpr bool acknowledge(U id,U last) noexcept {
  if(!used_||score_[head_].id!=id||!score_[head_].read||last!=score_[head_].last||
  !pipe_.acknowledge(id,last))return false;
  score_[head_]={};head_=(head_+1)%N;--used_;return true;
 }
};
constexpr bool rhythm() noexcept {
 TINTIN t{};CUE c{};unsigned prep=0;
 for(unsigned i=0;i<900;++i){if(!tick(t,c))return false;if(c.prepare)++prep;}
 return t.beat==900&&t.tx==300&&t.render==200&&t.display==180&&prep==100;
}
static_assert(rhythm());
template<unsigned B> inline bool regression() noexcept {
 COREAO<B,2> m(1,2);CUE c{};S::TINGZING x{1024,0,0},y{1024,0,0};
 if(m.reserve(1,7,2)!=T::STATUS::HOLD)return false;
 for(unsigned i=0;i<6;++i)if(!m.beat(c))return false;
 if(!c.render||m.reserve(1,7,2)!=T::STATUS::READY||m.reserve(2,7,5)!=T::STATUS::HOLD||
 !m.prepare(1,false,x)||!m.prepare(1,true,y))return false;
 S::WORD<B> w{};w.limb[0]=3;
 S::SLIDINGLONGAS<B> v{{{w,w},S::guard(w)},{{0,1,S::ORIGIN::COMPUTED},{1,2,S::ORIGIN::COMPUTED},{2,3,S::ORIGIN::PREDICTED}},true};
 if(!m.populate(1,false,0,v,x))return false;
 auto wrong=v;wrong.frame[2].source=4;if(m.populate(1,true,0,wrong,y))return false;
 for(unsigned i=1;i<T::P::GROUND<B>::capacity();++i)if(!m.populate(1,false,i,v,x))return false;
 for(unsigned i=0;i<T::P::GROUND<B>::capacity();++i)if(!m.populate(1,true,i,v,y))return false;
 S::PAGE<B> a{},b{};
 if(!m.seal(1,false)||!m.seal(1,true)||m.read(1,a,b))return false;
 for(unsigned i=0;i<4;++i)if(!m.beat(c))return false;
 return c.display&&m.read(1,a,b)&&!m.acknowledge(1,1)&&m.acknowledge(1,2);
}
inline bool SILVERHAND() noexcept {return regression<32>()&&regression<64>()&&regression<128>()&&regression<256>()&&regression<512>();}
inline constexpr bool NATIVE_QUALIFIED=false,DISPLAY_VERIFIED=false,TX_DURABLE=false,RELEASE_HOLD=true;
}
