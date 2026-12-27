/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
// Abstract data assembly. No people, policing, physical inspection or control.
namespace SWE::ARRI_SHARD_FRAGMENT_VOXEL_R21 {
using U=unsigned long long;
enum class Result:unsigned {PASS,REJECTED,HOLD};
enum class Layer:unsigned {ABSENT,UNINSPECTED,NO_ZERO,HAS_ZERO};
struct Key {U source{},id{};}; // ID zero is legal; source is nonzero.
constexpr bool same(Key a,Key b) noexcept {return a.source==b.source&&a.id==b.id;}
struct Observation {Key key{};Layer layer[3]{};};
enum Reason:unsigned {L2_NO_ZERO=1,L1_ZERO_L3_NO_ZERO=2,L3_ABSENT=4};
struct Classification {Observation source{};unsigned present{},known{},zero{},reasons{},pending{};bool shard{};};
constexpr bool classify(const Observation& a,Classification& out) noexcept {
 if(!a.key.source)return false;
 Classification z{};z.source=a;
 unsigned count=0;
 for(unsigned i=0;i<3;++i){
  const unsigned bit=1u<<i;
  switch(a.layer[i]){
  case Layer::ABSENT:break;
  case Layer::UNINSPECTED:z.present|=bit;++count;break;
  case Layer::NO_ZERO:z.present|=bit;z.known|=bit;++count;break;
  case Layer::HAS_ZERO:z.present|=bit;z.known|=bit;z.zero|=bit;++count;break;
  default:return false;
  }
 }
 z.shard=count==2;
 if(a.layer[1]==Layer::UNINSPECTED)z.pending|=L2_NO_ZERO;
 else if(a.layer[1]!=Layer::HAS_ZERO)z.reasons|=L2_NO_ZERO;
 if(a.layer[2]==Layer::ABSENT)z.reasons|=L3_ABSENT;
 if(a.layer[0]==Layer::HAS_ZERO){
  if(a.layer[2]==Layer::UNINSPECTED)z.pending|=L1_ZERO_L3_NO_ZERO;
  else if(a.layer[2]!=Layer::HAS_ZERO)z.reasons|=L1_ZERO_L3_NO_ZERO;
 }else if(a.layer[0]==Layer::UNINSPECTED&&a.layer[2]!=Layer::HAS_ZERO)
  z.pending|=L1_ZERO_L3_NO_ZERO;
 out=z;return true;
}
struct Fragment {Key key{};Observation shard[2]{};};
constexpr Result inspect(const Fragment& f) noexcept {
 if(!f.key.source||same(f.shard[0].key,f.shard[1].key))return Result::REJECTED;
 for(unsigned i=0;i<2;++i){
  Classification c{};if(!classify(f.shard[i],c)||!c.shard)return Result::REJECTED;
  if(c.present!=c.known)return Result::HOLD;
 }
 return Result::PASS;
}
constexpr Result pair(Key key,const Observation& a,const Observation& b,Fragment& out) noexcept {
 Fragment z{key,{a,b}};const auto s=inspect(z);
 if(s!=Result::PASS)return s;
 out=z;return Result::PASS;
}
struct Voxel {Key key{};Fragment fragment[4]{};};
constexpr Result assemble(Key key,const Fragment (&f)[4],Voxel& out) noexcept {
 if(!key.source)return Result::REJECTED;
 Voxel z{};z.key=key;
 for(unsigned i=0;i<4;++i){
  const auto s=inspect(f[i]);if(s!=Result::PASS)return s;
  for(unsigned j=0;j<i;++j){
   if(same(f[i].key,f[j].key))return Result::REJECTED;
   for(unsigned a=0;a<2;++a)for(unsigned b=0;b<2;++b)
    if(same(f[i].shard[a].key,f[j].shard[b].key))return Result::REJECTED;
  }
  z.fragment[i]=f[i];
 }
 out=z;return Result::PASS;
}
inline constexpr bool ACCEPTED=false,RELEASE_HOLD=true;
}
