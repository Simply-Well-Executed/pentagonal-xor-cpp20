/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../../../shared/BIOFIZZ/BIOFIZZ_FLEC_R09_SAVON.hpp"
namespace S=GLONASS::BIOFIZZ::FLEC_R09::SAVON;
namespace H=S::H;
constexpr S::NOTE_FRAME note(unsigned k) noexcept {
 S::NOTE_FRAME n{{1,2,3,4,k,5},{440,1},48000,{}};
 for(unsigned j=0;j<4;++j)n.audio.x[j]=(k&(1u<<j))?32767:-32768;
 return n;
}
constexpr bool mask_case(const S::NOTE_FRAME& n,unsigned mask) noexcept {
 S::SET s{};S::REPORT r{},candidate{};S::PAYLOAD p{},q{};
 if(!S::encode(n,s)||!S::pack(n,p))return false;
 s.present=mask;
 // Absent records can be arbitrary stale content; never use them in decoding.
 for(unsigned i=0;i<S::COUNT;++i)if(!(mask&(1u<<i)))s.shard[i]={};
 if(!S::recover(n.key,s,&n,r)||!S::recover(n.key,s,nullptr,candidate)||
 r.missing!=(S::ALL^mask)||candidate.missing!=r.missing||r.survivors!=S::count(mask))return false;
 if(S::count(mask)<3)return r.status==S::STATUS::INSUFFICIENT&&candidate.status==S::STATUS::INSUFFICIENT;
 return r.status==(mask==S::ALL?S::STATUS::INTACT_MATCH:S::STATUS::SAMPLED_MATCH)&&
 candidate.status==(mask==S::ALL?S::STATUS::INTACT_CANDIDATE:S::STATUS::RECOVERED_CANDIDATE)&&
 S::pack(r.frame,q)&&S::same(p,q)&&S::pack(candidate.frame,q)&&S::same(p,q);
}
constexpr bool corruptions() noexcept {
 const S::NOTE_FRAME n{{1,2,3,4,0,5},{440,1},48000,{{4,7,7,7}}};
 S::SET s{};S::REPORT w{};
 if(!S::encode(n,s))return false;
 // Systematic survivors only: mutate a PCM byte, preserving a valid alternate codeword.
 auto bad=s;bad.present=7;bad.shard[2].byte[16]^=1;
 if(!S::recover(n.key,bad,nullptr,w)||w.status!=S::STATUS::RECOVERED_CANDIDATE||
 !S::recover(n.key,bad,&n,w)||w.status!=S::STATUS::CONTRADICTED)return false;
 bad.present=15;
 if(!S::recover(n.key,bad,nullptr,w)||w.status!=S::STATUS::CONTRADICTED)return false;
 bad=s;bad.shard[1].key.generation++;
 if(!S::recover(n.key,bad,&n,w)||w.status!=S::STATUS::CONTRADICTED)return false;
 bad=s;bad.shard[1].index=0;
 if(!S::recover(n.key,bad,&n,w)||w.status!=S::STATUS::CONTRADICTED)return false;
 // No output rewrite on invalid invocation.
 bad=s;bad.present=32;
 return !S::recover(n.key,bad,&n,w)&&w.status==S::STATUS::CONTRADICTED;
}
static_assert(mask_case(note(0),19)&&mask_case(note(15),28)&&corruptions());
int main(){
 unsigned masks=0,mutations=0,field=0;
 for(unsigned k=0;k<16;++k)for(unsigned m=0;m<=S::ALL;++m){
  if(!mask_case(note(k),m))return 1;
  ++masks;
 }
 const auto n=note(5);S::SET s{};S::REPORT w{};
 if(!S::encode(n,s))return 2;
 for(unsigned i=0;i<S::COUNT;++i)for(unsigned j=0;j<S::WIDTH;++j){
  auto bad=s;bad.shard[i].byte[j]^=1;
  if(!S::recover(n.key,bad,nullptr,w)||w.status!=S::STATUS::CONTRADICTED)return 3;
  ++mutations;
 }
 // Independent elementary field relation: each nonzero value has a multiplicative inverse.
 for(unsigned i=1;i<256;++i){
  const auto a=static_cast<S::Byte>(i);
  if(S::mul(a,S::inverse(a))!=1)return 4;
  ++field;
 }
 return masks==512&&mutations==120&&field==255&&corruptions()&&S::fixture()&&S::RELEASE_HOLD?0:5;
}
