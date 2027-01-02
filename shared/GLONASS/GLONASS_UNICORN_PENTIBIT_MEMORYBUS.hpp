// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_UNICORN_PENTIBIT.hpp"
#include "GLONASS_MEMORYGON_ORIGIN.hpp"
namespace GLONASS::UNICORN::PENTIBIT_MEMORYBUS {
namespace P=PENTIBIT;
namespace H=HAODA;
namespace O=::GLONASS::MEMORYGON_ORIGIN;
using U=H::U;
inline constexpr signed char LTR[9]={-4,-3,-2,-1,0,1,2,3,4};
inline constexpr signed char RTL[9]={4,3,2,1,0,-1,-2,-3,-4};
inline constexpr signed char CENTER[9]={0,-3,3,-1,1,-4,4,-2,2};
constexpr bool valid(const signed char (&map)[9]) noexcept {
 unsigned mask=0;
 for(auto offset:map){
  if(offset< -4||offset>4)return false;
  unsigned bit=1U<<(offset+4);
  if(mask&bit)return false;
  mask|=bit;
 }
 return mask==511;
}
static_assert(valid(LTR)&&valid(RTL)&&valid(CENTER));
struct WITNESS {U ltr[9]{},rtl[9]{},center[9]{};};
// One logical source read per word; derived witnesses share provenance.
constexpr WITNESS trace(const U (&source)[9]) noexcept {
 const U* const eye=source+4;WITNESS w{};U total=0;
 for(unsigned i=0;i<9;++i){total^=*(eye+LTR[i]);w.ltr[i]=total;}
 for(unsigned i=0;i<8;++i)w.rtl[i]=total^w.ltr[7-i];
 w.rtl[8]=total;U running=0;
 for(unsigned i=0;i<9;++i){
  unsigned k=static_cast<unsigned>(CENTER[i]+4);
  running^=w.ltr[k]^(k?w.ltr[k-1]:0);w.center[i]=running;
 }
 return w;
}
constexpr bool reference(const U (&source)[9],const WITNESS& w) noexcept {
 const U* eye=source+4;U a=0,b=0,c=0;
 for(unsigned i=0;i<9;++i){
  a^=*(eye+LTR[i]);b^=*(eye+RTL[i]);c^=*(eye+CENTER[i]);
  if(a!=w.ltr[i]||b!=w.rtl[i]||c!=w.center[i])return false;
 }
 return true;
}
// Logical 1:2:3 regions; capacity is not bytes physically transferred.
// b=2h, area=h*h byte-equivalent cells. Reserve only metadata here.
struct TRIANGLE {U skeleton{},differential{},stuffing{},additional{},total{},height{},area{};};
inline constexpr U BUS=O::TIB;
constexpr U height(U area) noexcept {
 if(!area||area>BUS)return 0;
 U lo=1,hi=1ULL<<20;
 while(lo<hi){U mid=lo+(hi-lo)/2;if(mid*mid>=area)hi=mid;else lo=mid+1;}
 return lo;
}
constexpr bool prepare(U source,TRIANGLE& out) noexcept {
 if(!source||source>BUS/6)return false;
 U h=height(6*source);out={source,2*source,3*source,5*source,6*source,h,h*h};return true;
}
// Byte-oriented canonical marker encoding (0B,0E...,0F), not packed
// nibbles or ASCII. Include both markers when minimizing alignment.
// A length-delimited view avoids scanning arbitrary payload for markers.
inline constexpr unsigned char HEAD=0x0B,FILL=0x0E,TAIL=0x0F;
struct BEEF {U payload{},fill{},suffix{},total{};};
constexpr bool stuffing(U payload,U alignment,BEEF& out) noexcept {
 if(!alignment||alignment>BUS||(alignment&(alignment-1))||payload>BUS-2)return false;
 U n=payload+2,fill=(alignment-n%alignment)%alignment;
 if(fill>BUS-n)return false;
 out={payload,fill,fill+2,n+fill};return true;
}
constexpr bool materialize(BEEF b,U alignment,unsigned char* suffix,U capacity) noexcept {
 BEEF canonical{};
 if(!stuffing(b.payload,alignment,canonical)||b.fill!=canonical.fill||
 b.suffix!=canonical.suffix||b.total!=canonical.total||!suffix||capacity<b.suffix)return false;
 suffix[0]=HEAD;for(U i=1;i<=b.fill;++i)suffix[i]=FILL;
 suffix[b.suffix-1]=TAIL;return true;
}
constexpr bool strip(BEEF b,U alignment,const unsigned char* suffix,U length,U& payload) noexcept {
 BEEF canonical{};
 if(!stuffing(b.payload,alignment,canonical)||b.fill!=canonical.fill||
 b.suffix!=canonical.suffix||b.total!=canonical.total||!suffix||length!=b.suffix||
 suffix[0]!=HEAD||suffix[length-1]!=TAIL)return false;
 for(U i=1;i<=b.fill;++i)if(suffix[i]!=FILL)return false;
 payload=b.payload;return true;
}
// Page differential trace includes explicit zero padding of final 8-word
// block; never changes canonical PentiBit five-word grouping.
constexpr bool page_trace(const H::PAGE& old,const H::PAGE& next,unsigned block,WITNESS& out) noexcept {
 if(block>=(H::WORDS+8)/9)return false;
 U words[9]{};
 for(unsigned j=0;j<9;++j){
  unsigned i=block*9+j;if(i<H::WORDS){
   auto d=P::PentagonalXORANDFLOPFLOPAND(old.word[i],next.word[i]);words[j]=d.raise|d.clear;
  }
 }
 out=trace(words);return true;
}
inline bool regression() noexcept {
 U words[9]={1,2,4,8,16,32,64,128,256};
 auto w=trace(words);if(!reference(words,w)||w.ltr[8]!=511||w.rtl[8]!=511||w.center[8]!=511)return false;
 TRIANGLE t{};if(!prepare(100000000,t)||t.additional!=500000000||t.total!=600000000||
 t.height!=24495||t.area<t.total||(t.height-1)*(t.height-1)>=t.total||
 prepare(BUS/6+1,t)||t.total!=600000000)return false;
 BEEF b{};unsigned char suffix[64]{};U n=99;
 if(!stuffing(60,64,b)||b.fill!=2||b.suffix!=4||b.total!=64||
 materialize(b,64,suffix,3)||!materialize(b,64,suffix,64)||
 !strip(b,64,suffix,4,n)||n!=60)return false;
 suffix[1]=0;if(strip(b,64,suffix,4,n)||n!=60||stuffing(60,63,b))return false;
 H::PAGE a{},z{};z.word[511]=17;
 if(!page_trace(a,z,56,w)||w.ltr[8]!=17||page_trace(a,z,57,w))return false;
 return true;
}
static_assert(height(BUS)==1048576);
inline constexpr bool NATIVE_QUALIFIED=false,PHYSICAL_BUS_VERIFIED=false,RELEASE_HOLD=true;
}
