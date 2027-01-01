// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_MANGO.hpp"
#include "../THAIZARKEEPERS.hpp"
namespace GLONASS::MANGO::KEEPERS {
namespace T=::DAVINCI::OPTIMAL::THAIZARKEEPERS;
static_assert(T::SNAPSHOT{}.AlwaysSave);
struct FRAME { unsigned char bytes[256]{}; unsigned size{}; };
constexpr bool EQUAL(const FRAME& a,const FRAME& b) noexcept {
 if(a.size!=b.size||a.size>256)return false;
 for(unsigned i=0;i<a.size;++i)if(a.bytes[i]!=b.bytes[i])return false;
 return true;
}
struct CODEC {
 FRAME frame{};unsigned pos{};bool valid=true;
 constexpr void PUT(U v,unsigned n) noexcept {
  if(n>8||pos+n>256){valid=false;return;}
  for(unsigned i=0;i<n;++i){frame.bytes[pos++]=static_cast<unsigned char>(v&255);v>>=8;}
  if(v)valid=false;
 }
 constexpr U GET(unsigned n) noexcept {
  if(n>8||pos+n>frame.size){valid=false;return 0;}
  U v=0;for(unsigned i=0;i<n;++i)v|=U(frame.bytes[pos++])<<(8*i);return v;
 }
 constexpr void CAND(const O::CANDIDATE& c) noexcept {
  PUT(c.repository,8);PUT(c.pr,8);PUT(c.run,8);PUT(c.job,8);PUT(c.attempt,8);
  for(auto b:c.head)PUT(b,1);
 }
 constexpr O::CANDIDATE CAND() noexcept {
  O::CANDIDATE c{};c.repository=GET(8);c.pr=GET(8);c.run=GET(8);c.job=GET(8);c.attempt=GET(8);
  for(auto& b:c.head)b=static_cast<unsigned char>(GET(1));return c;
 }
 constexpr void DIG(const O::DIGEST& d) noexcept {for(auto b:d.bytes)PUT(b,1);}
 constexpr O::DIGEST DIG() noexcept {
  O::DIGEST d{};for(auto& b:d.bytes)b=static_cast<unsigned char>(GET(1));return d;
 }
};
struct EVENT { SEASON season{};O::PAR pair{}; };
constexpr FRAME ENCODE(const EVENT& e) noexcept {
 CODEC c{};auto s=e.season;
 c.PUT(0x31474e4d,4); // MNG1
 c.PUT(s.epoch,8);c.PUT(s.revision,8);c.PUT(s.tick,8);c.PUT(s.previous_receipt,8);c.PUT(s.receipt,8);
 c.PUT(static_cast<unsigned>(s.operation),1);c.PUT(s.left,1);c.PUT(s.right,1);
 if(s.operation==OP::PLANT){
  c.CAND(e.pair.arithmetic.candidate);c.DIG(e.pair.arithmetic.arithmetic);
  c.DIG(e.pair.provenance.provenance);c.PUT(e.pair.arithmetic.receipt,8);c.PUT(e.pair.provenance.receipt,8);
  if(O::PAIRING(e.pair)!=STATUS::READY||s.left||s.right)return {};
 }else if(s.operation!=OP::FUSION)return {};
 // FNV-1a accidental corruption check, not authentication.
 U h=14695981039346656037ULL;
 for(unsigned i=0;i<c.pos;++i){h^=c.frame.bytes[i];h*=1099511628211ULL;}
 c.PUT(h,8);if(!c.valid)return {};c.frame.size=c.pos;return c.frame;
}
constexpr bool DECODE(const FRAME& f,EVENT& out) noexcept {
 if(f.size>256||f.size<55)return false;
 CODEC c{};c.frame=f;if(c.GET(4)!=0x31474e4d)return false;
 EVENT e{};auto& s=e.season;
 s.epoch=c.GET(8);s.revision=c.GET(8);s.tick=c.GET(8);s.previous_receipt=c.GET(8);s.receipt=c.GET(8);
 s.operation=static_cast<OP>(c.GET(1));s.left=unsigned(c.GET(1));s.right=unsigned(c.GET(1));
 if(s.operation==OP::PLANT){
  auto id=c.CAND();auto a=c.DIG(),p=c.DIG();auto ar=c.GET(8),pr=c.GET(8);
  e.pair={{id,a,ar,O::EVIDENCE::RECONCILED},{id,a,p,pr,O::EVIDENCE::RECONCILED}};
 }else if(s.operation!=OP::FUSION)return false;
 if(!c.valid||!EQUAL(f,ENCODE(e)))return false;
 out=e;return true;
}
constexpr STATUS REPLAY(TIMELINE& t,const EVENT& e) noexcept {
 auto s=e.season;unsigned node{};
 if(s.operation==OP::PLANT)return t.PLANT(s.epoch,s.revision,s.tick,s.previous_receipt,s.receipt,e.pair,node);
 if(s.operation==OP::FUSION)return t.FUSION(s.epoch,s.revision,s.tick,s.previous_receipt,s.receipt,s.left,s.right,node);
 return STATUS::REJECTED;
}
// Prepare exact existing revision; reconstruct only fields derived by ORCHARD.
constexpr FRAME PREPARE(const TIMELINE& t,unsigned revision) noexcept {
 EVENT e{};if(!t.READ_SEASON(revision,e.season))return {};
 if(e.season.operation==OP::PLANT&&!t.HARVEST_AT(revision,e.season.node,0,e.pair))return {};
 return ENCODE(e);
}
}
