// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_UNICORN_SLIDING_TINGZING.hpp"
namespace GLONASS::UNICORN::PREBREKKI {
namespace S=::GLONASS::UNICORN::SLIDING;
using U=S::U;
enum class STATE { EMPTY,RESERVED,PREPARED,POPULATED,RECONCILED,PUBLISHED };
struct TOKEN {U generation{},source{};};
template<unsigned B> class GROUND {
 S::PAGE<B> payload_{};
 STATE state_=STATE::EMPTY;
 U generation_{},source_{};
 unsigned written_{};
 S::WITNESS frames_[3]{};
 static constexpr unsigned CELLS=4096/sizeof(S::COREAO<B>);
 constexpr bool matches(TOKEN t) const noexcept {
  return t.generation==generation_&&t.source==source_&&source_!=0;
 }
 static constexpr bool same(S::WITNESS a,S::WITNESS b) noexcept {
  return a.sequence==b.sequence&&a.source==b.source&&a.origin==b.origin;
 }
 static constexpr bool ordered(const S::WITNESS* f) noexcept {
  return S::valid(f[0])&&S::valid(f[1])&&S::valid(f[2])&&
   f[0].sequence<=~U{0}-2&&f[1].sequence==f[0].sequence+1&&
   f[2].sequence==f[0].sequence+2;
 }
 // Logical payload transfers only; no claim about hardware cycles.
 static constexpr bool charge_page(S::TINGZING& t) noexcept {
  constexpr U cost=512;
  if(t.spent>t.budget||cost>t.budget-t.spent||t.spent>~U{0}/10||
   t.logical_fs!=t.spent*10||cost>~U{0}/10-t.spent)return false;
  t.spent+=cost;t.logical_fs=t.spent*10;return true;
 }
public:
 constexpr GROUND() noexcept=default;
 GROUND(const GROUND&)=delete;GROUND& operator=(const GROUND&)=delete;
 GROUND(GROUND&&)=delete;GROUND& operator=(GROUND&&)=delete;
 static constexpr unsigned capacity() noexcept {return CELLS;}
 constexpr STATE state() const noexcept {return state_;}
 constexpr unsigned written() const noexcept {return written_;}
 constexpr bool reserve(U source,TOKEN& out) noexcept {
  if(state_!=STATE::EMPTY||!source||generation_==~U{0})return false;
  ++generation_;source_=source;written_=0;state_=STATE::RESERVED;
  out={generation_,source_};return true;
 }
 constexpr bool prepare(TOKEN t,S::TINGZING& clock) noexcept {
  if(!matches(t)||state_!=STATE::RESERVED)return false;
  auto next=clock;if(!charge_page(next))return false;
  payload_={};for(auto& f:frames_)f={};
  state_=STATE::PREPARED;clock=next;return true;
 }
 // Canonical sequential fill: no duplicate or skipped coordinates.
 // All cells in a page belong to the same three-frame window.
 constexpr bool populate(TOKEN t,unsigned index,const S::SLIDINGLONGAS<B>& v,
                         S::TINGZING& clock) noexcept {
  if(!matches(t)||state_!=STATE::PREPARED||index!=written_||index>=CELLS||
   !v.occupied||!ordered(v.frame))return false;
  S::WORD<B> recovered{};if(!S::recover(v.payload.yang,recovered))return false;
  if(written_)for(unsigned i=0;i<3;++i)if(!same(frames_[i],v.frame[i]))return false;
  auto next=clock;if(!S::charge<B>(next))return false;
  if(!written_)for(unsigned i=0;i<3;++i)frames_[i]=v.frame[i];
  payload_.cell[index]=v.payload;++written_;clock=next;
  if(written_==CELLS)state_=STATE::POPULATED;
  return true;
 }
 // Structural reconciliation only: not a checksum or independent signature.
 constexpr bool reconcile(TOKEN t) noexcept {
  if(!matches(t)||state_!=STATE::POPULATED||written_!=CELLS||!ordered(frames_))return false;
  for(unsigned i=0;i<CELLS;++i){S::WORD<B> w{};if(!S::recover(payload_.cell[i].yang,w))return false;}
  state_=STATE::RECONCILED;return true;
 }
 constexpr bool publish(TOKEN t) noexcept {
  if(!matches(t)||state_!=STATE::RECONCILED)return false;
  state_=STATE::PUBLISHED;return true;
 }
 // Copy-out only. No mutable or dangling borrowed page pointer escapes.
 // External serialization is required for concurrent access.
 constexpr bool read(TOKEN t,S::PAGE<B>& out) const noexcept {
  if(!matches(t)||state_!=STATE::PUBLISHED)return false;
  out=payload_;return true;
 }
 // Caller acknowledgement of the final frame; not durable consumption proof.
 constexpr bool release(TOKEN t,U consumed_through) noexcept {
  if(!matches(t)||state_!=STATE::PUBLISHED||consumed_through!=frames_[2].sequence)return false;
  state_=STATE::EMPTY;source_=0;written_=0;return true;
 }
};
template<unsigned B> inline bool regression() noexcept {
 GROUND<B> g;TOKEN t{},old{};S::TINGZING clock{1024,0,0},poor{};
 S::WORD<B> a{},b{},c{};a.limb[0]=1;b.limb[0]=2;c.limb[0]=3;
 S::SLIDINGLONGAS<B> v{{{a,c},S::guard(b)},{{0,1,S::ORIGIN::COMPUTED},{1,2,S::ORIGIN::COMPUTED},{2,3,S::ORIGIN::PREDICTED}},true};
 if(!g.reserve(7,t)||g.prepare(t,poor)||!g.prepare(t,clock)||g.publish(t)||
    g.populate(t,1,v,clock)||g.reconcile(t))return false;
 for(unsigned i=0;i<g.capacity();++i)if(!g.populate(t,i,v,clock))return false;
 if(clock.spent!=1024||clock.logical_fs!=10240||!g.reconcile(t)||!g.publish(t))return false;
 S::PAGE<B> out{};S::WORD<B> recovered{};
 if(!g.read(t,out)||!S::recover(out.cell[0].yang,recovered)||!S::equal(b,recovered)||
    g.release(t,1)||!g.release(t,2))return false;
 old=t;return g.reserve(7,t)&&t.generation!=old.generation&&!g.prepare(old,poor)&&!g.read(old,out);
}
inline bool SILVERHAND() noexcept {
 return regression<32>()&&regression<64>()&&regression<128>()&&regression<256>()&&regression<512>();
}
inline constexpr bool NATIVE_QUALIFIED=false,TX_DURABLE=false,RELEASE_HOLD=true;
}
