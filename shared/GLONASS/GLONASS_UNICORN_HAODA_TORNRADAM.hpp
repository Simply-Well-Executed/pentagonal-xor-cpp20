// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_UNICORN_HAODA_FIVE_LANES.hpp"
namespace GLONASS::UNICORN::HAODA::TORNRADAM {
// Logical identity is independent of worker, arrival order and storage slot.
struct KEY {U scene{},frame{},tile{},route{};};
constexpr bool same_key(KEY a,KEY b) noexcept {
 return a.scene==b.scene&&a.frame==b.frame&&a.tile==b.tile&&a.route==b.route;
}
struct RECORD {
 KEY key{};ID base{},next{};U record{},source{};
 PAGE payload{};
 bool admitted{}; // Caller-supplied evidence admission, not native qualification.
};
constexpr bool valid_record(const RECORD& r) noexcept {
 return r.key.scene&&r.key.route&&r.key.route==r.base.route&&
 valid(r.base,r.next)&&r.record&&r.source;
}
enum class STATE:unsigned char {HOLD,RADAM,DUPLICATE,SUPERSEDED,PENDING};
enum class RESULT:unsigned char {HOLD,READY,CONFLICT};
struct ENTRY {U record{},winner{};STATE state{};};
template<unsigned N> struct LEDGER {
 static_assert(N>=1&&N<=64);
 ENTRY entry[N]{};unsigned count{},radam{},duplicates{},superseded{},pending{};
};
// Rank a bounded batch without moving or deleting payloads.
// The greatest admitted revision wins. Equal revision + equal payload +
// equal baseline can share a winner, retaining every original source ID
// in the input records. Ties use smallest immutable record ID, never arrival.
// Any same-key/revision conflict (including historical candidates) blocks
// the entire batch. A pending record cannot itself authorize publication.
template<unsigned N> constexpr RESULT rank(const RECORD (&r)[N],unsigned count,LEDGER<N>& out) noexcept {
 static_assert(N>=1&&N<=64);
 if(!count||count>N)return RESULT::HOLD;
 for(unsigned i=0;i<count;++i){
  if(!valid_record(r[i]))return RESULT::HOLD;
  for(unsigned j=0;j<i;++j){
   if(r[i].record==r[j].record)return RESULT::HOLD;
   if(same_key(r[i].key,r[j].key)&&r[i].next.revision==r[j].next.revision&&
      (!same(r[i].base,r[j].base)||!equal(r[i].payload,r[j].payload)))
    return RESULT::CONFLICT;
  }
 }
 LEDGER<N> l{};l.count=count;
 for(unsigned i=0;i<count;++i){
  const auto& a=r[i];unsigned best=count;
  for(unsigned j=0;j<count;++j){
   const auto& b=r[j];
   if(!b.admitted||!same_key(a.key,b.key))continue;
   if(best==count||b.next.revision>r[best].next.revision||
      (b.next.revision==r[best].next.revision&&b.record<r[best].record))best=j;
  }
  ENTRY e{};e.record=a.record;
  if(best!=count)e.winner=r[best].record;
  if(!a.admitted){e.state=STATE::PENDING;++l.pending;}
  else if(best==i){e.state=STATE::RADAM;++l.radam;}
  else if(a.next.revision==r[best].next.revision){e.state=STATE::DUPLICATE;++l.duplicates;}
  else {e.state=STATE::SUPERSEDED;++l.superseded;}
  l.entry[i]=e;
 }
 out=l;return RESULT::READY;
}
// Export only a selected winner into the existing five-lane transport.
// Exact caller-provided baseline identity is required; actual baseline
// content custody must be established separately.
template<unsigned N> constexpr bool encode_winner(const RECORD (&r)[N],unsigned count,
 U record,ID baseline_id,const PAGE& baseline,unsigned lane,FIVE_LANES::WIRE& out) noexcept {
 LEDGER<N> l{};
 if(rank(r,count,l)!=RESULT::READY)return false;
 for(unsigned i=0;i<count;++i)if(r[i].record==record&&l.entry[i].state==STATE::RADAM){
  if(!same(baseline_id,r[i].base))return false;
  FIVE_LANES::FRAGMENT f{};
  return FIVE_LANES::encode(baseline,r[i].payload,r[i].base,r[i].next,lane,f)&&
         FIVE_LANES::serialize(f,out);
 }
 return false;
}
constexpr bool regression() noexcept {
 RECORD r[4]{};PAGE base{};
 for(unsigned i=0;i<4;++i){
  r[i].key={1,0,0,7};r[i].base={7,1};r[i].next={7,2};
  r[i].record=i+1;r[i].source=i+10;r[i].admitted=true;
 }
 r[1].next.revision=3;r[1].payload.word[511]=42;
 r[2].next.revision=3;r[2].payload=r[1].payload;
 r[3].next.revision=4;r[3].admitted=false;
 LEDGER<4> l{};
 if(rank(r,4,l)!=RESULT::READY||l.radam!=1||l.duplicates!=1||l.superseded!=1||
 l.pending!=1||l.entry[0].winner!=2||l.entry[1].state!=STATE::RADAM||
 l.entry[2].state!=STATE::DUPLICATE)return false;
 FIVE_LANES::WIRE w{};
 if(encode_winner(r,4,3,{7,1},base,1,w))return false;
 if(encode_winner(r,4,2,{7,2},base,1,w))return false;
 if(!encode_winner(r,4,2,{7,1},base,1,w))return false;
 FIVE_LANES::FRAGMENT f{};
 if(!FIVE_LANES::deserialize(w,f)||f.count!=1||f.payload[0]!=42)return false;
 // Arrival order cannot change the winner identity.
 auto temp=r[1];r[1]=r[2];r[2]=temp;
 if(rank(r,4,l)!=RESULT::READY||l.entry[2].state!=STATE::RADAM||l.entry[1].winner!=2)return false;
 r[1].payload.word[511]^=1;
 if(rank(r,4,l)!=RESULT::CONFLICT||l.entry[2].state!=STATE::RADAM)return false;
 r[1].payload=r[2].payload;r[1].key.tile=1;
 return rank(r,4,l)==RESULT::READY&&l.radam==2&&l.duplicates==0;
}
static_assert(regression());
inline constexpr bool NATIVE_QUALIFIED=false,PERFORMANCE_MEASURED=false,
 DURABLE_CUSTODY=false,RELEASE_HOLD=true;
}
