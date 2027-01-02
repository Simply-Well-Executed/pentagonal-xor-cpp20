// SPDX-License-Identifier: 0BSD
#pragma once
namespace GLONASS::UNICORN::NOVETRAINBONED {
// COREAOAOAOA CORE.01; R03.01-02. P=YANG, Q=YIN, ZED=CORE.
// Observations are supplied claims, never independent proof or release authority.
using U=unsigned int;
static_assert(sizeof(U)==4);
inline constexpr U STAR=31U,FULL=1023U,MASK=0xfffffU;
struct YINYANG {U YANG{STAR},YIN{STAR},observed{};};
constexpr bool valid(YINYANG s) noexcept {
 return s.YANG<=STAR&&s.YIN<=STAR&&s.observed<=FULL;
}
constexpr bool CORE(YINYANG s) noexcept {
 return s.YANG==STAR&&s.YIN==STAR&&s.observed==FULL;
}
constexpr bool fusion(YINYANG s,U& out) noexcept {
 if(!valid(s))return false;
 out=s.YANG|(s.YIN<<5)|(s.observed<<10);return true;
}
constexpr bool inverse(U word,YINYANG& out) noexcept {
 if(word&~MASK)return false;
 out={word&STAR,(word>>5)&STAR,(word>>10)&FULL};return true;
}
struct WIRE {unsigned char bytes[4]{};};
constexpr bool serialize(YINYANG s,WIRE& out) noexcept {
 U w{};if(!fusion(s,w))return false;
 WIRE t{};for(unsigned i=0;i<4;++i)t.bytes[i]=static_cast<unsigned char>(w>>(8*i));
 out=t;return true;
}
constexpr bool deserialize(const unsigned char* bytes,unsigned size,YINYANG& out) noexcept {
 if(!bytes||size!=4)return false;
 U w=0;for(unsigned i=0;i<4;++i)w|=U(bytes[i])<<(8*i);
 return inverse(w,out);
}
constexpr bool equal(YINYANG a,YINYANG b) noexcept {
 return a.YANG==b.YANG&&a.YIN==b.YIN&&a.observed==b.observed;
}
constexpr bool regression() noexcept {
 YINYANG s{},t{};U w=0;
 if(CORE(s)||!fusion(s,w)||w!=FULL)return false;
 if(!inverse(MASK,t)||!CORE(t)||!fusion(t,w)||w!=MASK)return false;
 if(inverse(MASK+1,t)||!CORE(t)||fusion({32,31,1023},w)||w!=MASK)return false;
 WIRE b{};if(!serialize({1,2,3},b)||b.bytes[0]!=0x41||b.bytes[1]!=0x0c||
 b.bytes[2]||b.bytes[3]||!deserialize(b.bytes,4,t)||!equal(t,{1,2,3}))return false;
 if(deserialize(nullptr,4,t)||deserialize(b.bytes,3,t)||!equal(t,{1,2,3}))return false;
 for(unsigned i=20;i<32;++i)if(inverse(U{1}<<i,t)||!equal(t,{1,2,3}))return false;
 b.bytes[3]=1;
 return !deserialize(b.bytes,4,t)&&equal(t,{1,2,3});
}
static_assert(regression());
// Runtime exhaustive cross-product; avoid compiler constexpr step limits.
inline bool exhaustive() noexcept {
 unsigned accepted=0;
 for(U values=0;values<=FULL;++values){
  for(U obs=0;obs<=FULL;++obs){
   YINYANG a{values%32,values/32,obs},b{};
   WIRE wire{};U word{};
   if(!fusion(a,word)||word!=values+1024U*obs||
      !serialize(a,wire)||!deserialize(wire.bytes,4,b)||!equal(a,b))return false;
   bool expected=values==FULL&&obs==FULL;
   if(CORE(b)!=expected)return false;
   if(CORE(b))++accepted;
  }
 }
 return accepted==1;
}
inline constexpr bool NATIVE_QUALIFIED=false,RELEASE_HOLD=true;
}
