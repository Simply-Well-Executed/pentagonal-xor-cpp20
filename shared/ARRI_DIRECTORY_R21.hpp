/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "ARRI_BIRD_ROOT_BRIDGE_R20.hpp"
// Offline directory metadata only. No PLC, network, or access-control API.
namespace SWE::ARRI_DIRECTORY_R21 {
namespace R=ARRI_BIRD_ROOT_BRIDGE_R20;
using U=R::U;using Result=R::B::Result;
enum class Presence:unsigned {ABSENT,PRIORITY,ASSIGNED};
struct Tag {Presence presence{};unsigned vid{};};
struct Tags {Tag service{},customer{};};
inline constexpr unsigned radix=4096,space=radix*radix;
constexpr bool encode(Tag t,unsigned& out) noexcept {
 unsigned z{};
 switch(t.presence){
 case Presence::ABSENT: if(t.vid)return false;break;
 case Presence::PRIORITY: if(t.vid)return false;z=1;break;
 case Presence::ASSIGNED: if(!t.vid||t.vid>4094)return false;z=t.vid+1;break;
 default:return false;
 }
 out=z;return true;
}
constexpr bool decode(unsigned v,Tag& out) noexcept {
 if(v>=radix)return false;
 out=v==0?Tag{}:v==1?Tag{Presence::PRIORITY,0}:Tag{Presence::ASSIGNED,v-1};
 return true;
}
constexpr bool encode(Tags t,unsigned& out) noexcept {
 unsigned a{},b{};if(!encode(t.service,a)||!encode(t.customer,b))return false;
 out=a*radix+b;return true;
}
constexpr bool decode(unsigned v,Tags& out) noexcept {
 if(v>=space)return false;
 Tags z{};if(!decode(v/radix,z.service)||!decode(v%radix,z.customer))return false;
 out=z;return true;
}
// Native VLAN policy is a separate context, not a synonym for VID 0.
// No on-wire stack validity or VLAN membership inference.
struct NativeContext {bool configured{};unsigned vid{};};
constexpr bool valid(NativeContext n) noexcept {
 return n.configured?(n.vid>=1&&n.vid<=4094):n.vid==0;
}
struct Name {unsigned length{};char text[32]{};};
constexpr bool valid(const Name& n) noexcept {
 if(!n.length||n.length>32)return false;
 for(unsigned i=0;i<n.length;++i){
  const char c=n.text[i];
  if(!((c>='A'&&c<='Z')||(c>='a'&&c<='z')||(c>='0'&&c<='9')||
    c=='.'||c=='_'||c=='/'||c==':'||c=='-'))return false;
 }
 for(unsigned i=n.length;i<32;++i)if(n.text[i])return false;
 return true;
}
constexpr bool same(const Name& a,const Name& b) noexcept {
 if(a.length!=b.length||a.length>32)return false;
 for(unsigned i=0;i<a.length;++i)if(a.text[i]!=b.text[i])return false;
 return true;
}
struct Entry {U scope{};Name name{};Tags tags{};unsigned target{};};
struct Directory {U source{},revision{};unsigned count{};Entry entry[16]{};};
struct Resolution {U revision{};Entry entry{};R::View view{};unsigned tag_address{};};
constexpr bool valid(const R::B::Map& m,const Directory& d) noexcept {
 if(!R::B::valid(m)||!d.source||d.source!=m.record[0].source||!d.revision||d.count>16)return false;
 for(unsigned i=0;i<d.count;++i){
  const auto& a=d.entry[i];unsigned code{};R::View v{};
  if(!a.scope||!valid(a.name)||!encode(a.tags,code)||!R::resolve(m,a.target,v))return false;
  for(unsigned j=0;j<i;++j){
   const auto& b=d.entry[j];
   if(a.scope!=b.scope)continue;
   unsigned other{};R::View w{};
   if(!encode(b.tags,other)||!R::resolve(m,b.target,w))return false;
   if(same(a.name,b.name)||(code==other&&!R::same(v.identity,w.identity)))return false;
  }
 }
 return true;
}
constexpr Result resolve(const R::B::Map& m,const Directory& d,U scope,const Name& name,Resolution& out) noexcept {
 if(!scope||!valid(name)||!valid(m,d))return Result::REJECTED;
 for(unsigned i=0;i<d.count;++i){
  const auto& a=d.entry[i];if(a.scope!=scope||!same(a.name,name))continue;
  Resolution z{d.revision,a,{},0};
  if(!R::resolve(m,a.target,z.view)||!encode(a.tags,z.tag_address))return Result::HOLD;
  out=z;return Result::PASS;
 }
 return Result::HOLD;
}
struct TagResolution {U revision{},scope{};Tags tags{};R::Identity identity{};unsigned matches{};};
constexpr Result resolve_tags(const R::B::Map& m,const Directory& d,U scope,Tags t,TagResolution& out) noexcept {
 unsigned code{};
 if(!scope||!encode(t,code)||!valid(m,d))return Result::REJECTED;
 TagResolution z{d.revision,scope,t,{},0};
 for(unsigned i=0;i<d.count;++i){
  const auto& a=d.entry[i];unsigned other{};
  if(a.scope!=scope)continue;
  if(!encode(a.tags,other))return Result::HOLD;
  if(code!=other)continue;
  R::View v{};if(!R::resolve(m,a.target,v))return Result::HOLD;
  if(z.matches&&!R::same(z.identity,v.identity))return Result::HOLD;
  z.identity=v.identity;++z.matches;
 }
 if(!z.matches)return Result::HOLD;
 out=z;return Result::PASS;
}
inline constexpr bool ACCEPTED=false,RELEASE_HOLD=true;
}
