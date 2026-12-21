// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_UNICORN_HAODA.hpp"
namespace GLONASS::UNICORN::PENTIBIT {
namespace H=HAODA;
using U=H::U;
inline constexpr unsigned WIDTH=5,GROUPS=(H::WORDS+WIDTH-1)/WIDTH;
// Five data words, five cumulative parity witnesses. Triangular prefix
// XOR is invertible: delta[i]=parity[i]^parity[i-1]. Not five independent
// error-correcting checks when parity is derived from untrusted data.
struct GROUP {unsigned mask{};U delta[WIDTH]{},parity[WIDTH]{};};
struct DIRECTION {U raise{},clear{};};
constexpr DIRECTION PentagonalXORANDFLOPFLOPAND(U old,U next) noexcept {
 U flip=old^next;return {flip&next,flip&old};
}
constexpr bool deflate(const H::PAGE& old,const H::PAGE& next,unsigned group,GROUP& out) noexcept {
 if(group>=GROUPS)return false;
 GROUP g{};U running=0;
 for(unsigned j=0;j<WIDTH;++j){
  unsigned i=group*WIDTH+j;
  if(i<H::WORDS){
   auto d=PentagonalXORANDFLOPFLOPAND(old.word[i],next.word[i]);
   U flip=d.raise|d.clear;
   if(flip){g.mask|=1U<<j;g.delta[j]=flip;}
  }
  running^=g.delta[j];g.parity[j]=running;
 }
 out=g;return true;
}
// A group wire record is one mask byte plus only marked XOR words.
// Parity is an optional separately retained witness, not free redundancy.
// Receiver requires an independent expected group and baseline for local
// qualification. No claim of cryptographic integrity or live wire protocol.
constexpr unsigned bytes(const GROUP& g) noexcept {
 unsigned n=1;for(unsigned j=0;j<WIDTH;++j)if(g.mask&(1U<<j))n+=8;return n;
}
struct WIRE {unsigned char data[41]{};unsigned size{};};
constexpr bool canonical(const GROUP& g,unsigned group) noexcept {
 if(group>=GROUPS||g.mask>=32)return false;
 U running=0;
 for(unsigned j=0;j<WIDTH;++j){
  bool marked=(g.mask&(1U<<j))!=0;
  if(marked!=(g.delta[j]!=0)||(group*WIDTH+j>=H::WORDS&&marked))return false;
  running^=g.delta[j];if(g.parity[j]!=running)return false;
 }
 return true;
}
constexpr bool serialize(const GROUP& g,unsigned group,WIRE& out) noexcept {
 if(!canonical(g,group))return false;
 WIRE w{};w.data[w.size++]=static_cast<unsigned char>(g.mask);
 for(unsigned j=0;j<WIDTH;++j)if(g.mask&(1U<<j))
  for(unsigned k=0;k<8;++k)w.data[w.size++]=static_cast<unsigned char>(g.delta[j]>>(8*k));
 out=w;return true;
}
constexpr bool deserialize(const WIRE& w,unsigned group,GROUP& out) noexcept {
 if(!w.size||w.size>41||w.data[0]>=32)return false;
 GROUP g{};g.mask=w.data[0];if(w.size!=bytes(g))return false;
 unsigned pos=1;U running=0;
 for(unsigned j=0;j<WIDTH;++j){
  if(g.mask&(1U<<j))for(unsigned k=0;k<8;++k)g.delta[j]|=U(w.data[pos++])<<(8*k);
  running^=g.delta[j];g.parity[j]=running;
 }
 if(!canonical(g,group))return false;
 out=g;return true;
}
// One ordered step at a time. No partial publication on rejection.
// Both forward and reverse maps use the same XOR; direction masks swap.
constexpr bool inflate(const GROUP& g,unsigned group,const H::PAGE& baseline,
 const GROUP& independent,H::PAGE& staged) noexcept {
 if(!canonical(g,group)||!canonical(independent,group)||g.mask!=independent.mask)return false;
 for(unsigned j=0;j<WIDTH;++j)if(g.parity[j]!=independent.parity[j])return false;
 for(unsigned j=0;j<WIDTH;++j){
  unsigned i=group*WIDTH+j;if(i>=H::WORDS)break;
  U old=baseline.word[i],flip=g.delta[j];
  U raise=flip&~old,clear=flip&old;
  staged.word[i]=(old|raise)&~clear;
 }
 return true;
}
// Compact page body: 103 group records or 4096 raw target bytes, whichever
// is smaller. Mode/identity/authentication overhead is NOT included.
constexpr unsigned body_bytes(const H::PAGE& old,const H::PAGE& next) noexcept {
 unsigned total=0;
 for(unsigned i=0;i<GROUPS;++i){GROUP g{};if(!deflate(old,next,i,g))return 0;total+=bytes(g);}
 return total<sizeof(H::PAGE)?total:static_cast<unsigned>(sizeof(H::PAGE));
}
inline bool regression() noexcept {
 H::PAGE a{},b{},out{},reverse{};a.word[0]=7;b=a;b.word[0]=3;b.word[4]=9;b.word[511]=~U{0};
 auto d=PentagonalXORANDFLOPFLOPAND(7,3);
 if(d.raise||d.clear!=4||body_bytes(a,a)!=103||body_bytes(a,b)!=127)return false;
 for(unsigned i=0;i<GROUPS;++i){
  GROUP g{},decoded{},r{};WIRE w{};
  if(!deflate(a,b,i,g)||!serialize(g,i,w)||!deserialize(w,i,decoded)||
     !inflate(decoded,i,a,g,out)||!deflate(b,a,i,r)||!inflate(r,i,b,r,reverse))return false;
  if(i==0){auto bad=g;bad.delta[0]^=1;bad.delta[4]^=1;
   U run=0;for(unsigned j=0;j<WIDTH;++j){run^=bad.delta[j];bad.parity[j]=run;}
   if(inflate(bad,i,a,g,out))return false;
   auto torn=w;--torn.size;if(deserialize(torn,i,decoded))return false;}
 }
 if(!H::equal(out,b)||!H::equal(reverse,a))return false;
 for(unsigned i=0;i<H::WORDS;++i)b.word[i]=~a.word[i];
 return body_bytes(a,b)==4096;
}
inline constexpr bool NATIVE_QUALIFIED=false,WIRE_QUALIFIED=false,RELEASE_HOLD=true;
}
