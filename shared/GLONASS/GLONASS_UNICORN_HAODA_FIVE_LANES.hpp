// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_UNICORN_HAODA.hpp"
namespace GLONASS::UNICORN::HAODA::FIVE_LANES {
inline constexpr unsigned LANES=5,MAX_WORDS=103;
enum class MODE:unsigned char {SPARSE=1,FULL=2};
// Five interleaved logical lanes, not five physical bus links.
// Each word has exactly one canonical lane and ordinal.
constexpr unsigned extent(unsigned lane) noexcept {
 return lane<LANES?(WORDS+LANES-1-lane)/LANES:0;
}
struct FRAGMENT {
 ID base{},next{};unsigned lane{},count{};MODE mode{};
 U bitmap[2]{},payload[MAX_WORDS]{};
};
constexpr bool encode(const PAGE& old,const PAGE& target,ID base,ID next,unsigned lane,FRAGMENT& out) noexcept {
 if(!valid(base,next)||lane>=LANES)return false;
 FRAGMENT f{};f.base=base;f.next=next;f.lane=lane;
 unsigned n=extent(lane);
 for(unsigned j=0;j<n;++j){
  unsigned i=j*LANES+lane;U d=old.word[i]^target.word[i];
  if(d){f.bitmap[j/64]|=U{1}<<(j%64);f.payload[f.count++]=d;}
 }
 // Compare payload sizes, including two bitmap words for sparse mode.
 if(f.count+2<n)f.mode=MODE::SPARSE;
 else {f.mode=MODE::FULL;f.count=n;f.bitmap[0]=f.bitmap[1]=0;
  for(unsigned j=0;j<n;++j)f.payload[j]=target.word[j*LANES+lane];}
 out=f;return true;
}
constexpr bool canonical(const FRAGMENT& f) noexcept {
 if(!valid(f.base,f.next)||f.lane>=LANES)return false;
 unsigned n=extent(f.lane);
 if(f.count>n)return false;
 if(f.mode==MODE::FULL){
  if(f.count!=n||f.bitmap[0]||f.bitmap[1])return false;
 }else if(f.mode==MODE::SPARSE){
  if(f.count+2>=n||f.bitmap[1]>>(n-64))return false;
  unsigned k=0;
  for(unsigned j=0;j<n;++j)if((f.bitmap[j/64]>>(j%64))&1){
   if(k>=f.count||!f.payload[k++])return false;
  }
  if(k!=f.count)return false;
 }else return false;
 for(unsigned j=f.count;j<MAX_WORDS;++j)if(f.payload[j])return false;
 return true;
}
// Canonical little-endian byte format: 32 ID bytes, lane/mode/count/reserved,
// optional 16-byte bitmap, then count 64-bit words. No native padding on wire.
inline constexpr unsigned HEADER=36,MAX_BYTES=HEADER+8*MAX_WORDS;
struct WIRE {unsigned char byte[MAX_BYTES]{};unsigned size{};};
constexpr void put(WIRE& w,U v) noexcept {
 for(unsigned j=0;j<8;++j)w.byte[w.size++]=static_cast<unsigned char>(v>>(8*j));
}
constexpr U get(const WIRE& w,unsigned& pos) noexcept {
 U v=0;for(unsigned j=0;j<8;++j)v|=U(w.byte[pos++])<<(8*j);return v;
}
constexpr bool serialize(const FRAGMENT& f,WIRE& out) noexcept {
 if(!canonical(f))return false;
 WIRE w{};put(w,f.base.route);put(w,f.base.revision);put(w,f.next.route);put(w,f.next.revision);
 w.byte[w.size++]=static_cast<unsigned char>(f.lane);
 w.byte[w.size++]=static_cast<unsigned char>(f.mode);
 w.byte[w.size++]=static_cast<unsigned char>(f.count);w.byte[w.size++]=0;
 if(f.mode==MODE::SPARSE){put(w,f.bitmap[0]);put(w,f.bitmap[1]);}
 for(unsigned j=0;j<f.count;++j)put(w,f.payload[j]);
 out=w;return true;
}
constexpr bool deserialize(const WIRE& w,FRAGMENT& out) noexcept {
 if(w.size<HEADER||w.size>MAX_BYTES)return false;
 unsigned pos=0;FRAGMENT f{};f.base={get(w,pos),get(w,pos)};f.next={get(w,pos),get(w,pos)};
 f.lane=w.byte[pos++];f.mode=static_cast<MODE>(w.byte[pos++]);f.count=w.byte[pos++];
 if(w.byte[pos++]||f.count>MAX_WORDS)return false;
 unsigned extra=f.mode==MODE::SPARSE?16:0;
 if(w.size!=HEADER+extra+8*f.count)return false;
 if(extra){f.bitmap[0]=get(w,pos);f.bitmap[1]=get(w,pos);}
 for(unsigned j=0;j<f.count;++j)f.payload[j]=get(w,pos);
 if(!canonical(f))return false;
 out=f;return true;
}
// Receiver accepts any arrival order, rejects repeated lanes and mixed IDs.
// Caller supplies independently trusted target and baseline for exact
// reconciliation; this qualification path is not a remote authentication protocol.
class COREAO {
 ID base_{},next_{};FRAGMENT f_[LANES]{};unsigned mask_{};
public:
 explicit constexpr COREAO(ID b,ID n) noexcept:base_(b),next_(n){}
 constexpr bool accept(const WIRE& w) noexcept {
  FRAGMENT f{};
  if(!deserialize(w,f)||!same(f.base,base_)||!same(f.next,next_)||(mask_&(1U<<f.lane)))return false;
  f_[f.lane]=f;mask_|=1U<<f.lane;return true;
 }
 constexpr bool ready() const noexcept{return mask_==31;}
 constexpr bool reconcile(ID actual,const PAGE& baseline,const PAGE& expected,PAGE& out) const noexcept {
  if(!ready()||!same(actual,base_))return false;
  PAGE p=baseline;
  for(unsigned lane=0;lane<LANES;++lane){
   const auto& f=f_[lane];unsigned k=0;
   for(unsigned j=0;j<extent(lane);++j){
    unsigned i=j*LANES+lane;
    if(f.mode==MODE::FULL)p.word[i]=f.payload[j];
    else if((f.bitmap[j/64]>>(j%64))&1)p.word[i]^=f.payload[k++];
   }
  }
  // Independent exact target comparison also detects parity collisions.
  if(!equal(p,expected))return false;
  out=p;return true;
 }
};
constexpr bool regression() noexcept {
 PAGE a{},b{},o{};b.word[511]=9;
 for(unsigned j=0;j<extent(0);++j)b.word[j*LANES]=j+1;
 ID x{1,1},y{1,2};COREAO c(x,y);
 for(unsigned i=LANES;i>0;--i){
  FRAGMENT f{};WIRE w{};unsigned lane=i-1;
  if(!encode(a,b,x,y,lane,f)||!serialize(f,w)||!c.accept(w)||c.accept(w))return false;
  if(lane==0&&f.mode!=MODE::FULL)return false;
  if(lane==1&&f.mode!=MODE::SPARSE)return false;
  if(i>1&&c.ready())return false;
 }
 if(!c.ready()||c.reconcile(x,a,a,o)||!equal(o,a))return false;
 return c.reconcile(x,a,b,o)&&equal(o,b);
}
static_assert(extent(0)+extent(1)+extent(2)+extent(3)+extent(4)==WORDS);
static_assert(regression());
inline constexpr bool NATIVE_QUALIFIED=false,PHYSICAL_LANES_VERIFIED=false,RELEASE_HOLD=true;
}
