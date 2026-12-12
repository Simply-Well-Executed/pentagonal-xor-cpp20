// SPDX-License-Identifier: 0BSD
#pragma once
#include "QUACKSTAR.hpp"
// MPEGd owns the raster payload. i/c/b/p timelines store references only.
// Project-specific extension, NOT a standardized MPEG codec or Linux runtime.
namespace GLONASS::MPEGd {
namespace Q=::GLONASS::QUACKSTAR;
namespace C=Q::C;
namespace S=::SUNGMICALIFORNIA;
using U=C::U;
enum class REEL_KIND:unsigned { MPEGi,MPEGc,MPEGb,MPEGp };
struct OBJECTID { U spool{},generation{}; C::REEL frame{}; };
constexpr bool valid(OBJECTID x) noexcept{return x.spool&&x.generation;}
constexpr bool same(OBJECTID a,OBJECTID b) noexcept {
 return a.spool==b.spool&&a.generation==b.generation&&C::same(a.frame,b.frame);
}
struct FRAME { OBJECTID id{}; Q::SUPPORT source{}; Q::SHARDS shards{}; Q::RASTER pixels{}; bool valid=false; };
constexpr FRAME draw(OBJECTID id,const Q::SUPPORT& source) noexcept {
 if(!valid(id))return {};
 const auto shards=Q::shatter(source);const auto pixels=Q::raster(source,shards);
 if(!pixels.valid)return {};
 return {id,source,shards,pixels,true};
}
constexpr bool verify(const FRAME& f) noexcept {
 return f.valid&&valid(f.id)&&Q::verify(f.source,f.shards)&&Q::same(f.pixels,Q::raster(f.source,f.shards));
}
// Append-only bounded segment; host is responsible for durable immutable
// storage and next segment allocation. No eviction, pointer identity or OS
// inode is accepted as a globally stable object identifier.
template<unsigned N> struct SUPERSPOOL {
 static_assert(N>0&&N<=64);
 U spool{},generation{}; C::REEL next{}; bool exhausted=false;
 FRAME objects[N]{}; unsigned count{};
 constexpr bool append(const Q::SUPPORT& s,OBJECTID& out) noexcept {
  if(!spool||!generation||exhausted||count>=N)return false;
  const auto f=draw({spool,generation,next},s);if(!verify(f))return false;
  C::REEL n{};const bool more=C::next(next,n);
  objects[count++]=f;out=f.id;
  if(more)next=n;else exhausted=true;
  return true;
 }
 constexpr const FRAME* resolve(OBJECTID id) const noexcept {
  if(!valid(id)||id.spool!=spool||id.generation!=generation||count>N)return nullptr;
  for(unsigned i=0;i<count;++i)if(same(objects[i].id,id))
   return verify(objects[i])?&objects[i]:nullptr;
  return nullptr;
 }
};
struct REFERENCE { REEL_KIND kind{}; U reel{}; C::REEL position{}; OBJECTID object{}; };
struct TIMELINE { REEL_KIND kind{}; U reel{}; C::REEL next{}; bool exhausted=false; };
constexpr bool valid(const TIMELINE& t) noexcept{return t.reel&&unsigned(t.kind)<4;}
template<unsigned N> constexpr bool link(TIMELINE& t,const SUPERSPOOL<N>& spool,
 OBJECTID id,REFERENCE& out) noexcept {
 if(!valid(t)||t.exhausted||!spool.resolve(id))return false;
 C::REEL n{};const bool more=C::next(t.next,n);
 out={t.kind,t.reel,t.next,id};
 if(more)t.next=n;else t.exhausted=true;
 return true;
}
// Native host may translate an opaque object ID to an OS storage handle.
// Linux inode/device identity is not used as canonical ID; no POSIX calls.
// Existing MPEGc and sparse I/B/P payload codecs are unchanged. An
// independently verified legacy composite can attach to the drawing reel.
template<unsigned N> constexpr bool link_composite(TIMELINE& t,const SUPERSPOOL<N>& spool,
 OBJECTID id,const S::MPEGc& c,const S::J::RECORD& expected,
 const S::J::RECORD* left,const S::J::RECORD* right,const S::J::EVIDENCE& evidence,
 REFERENCE& out) noexcept {
 return t.kind==REEL_KIND::MPEGc&&S::inspect(c,expected,left,right,evidence)==S::STATUS::PASS&&link(t,spool,id,out);
}
inline constexpr bool RELEASE_HOLD=true;
}
