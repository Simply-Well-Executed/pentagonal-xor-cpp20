// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_UNICORN_CHEEVE_POLISH_TWIST.hpp"
namespace GLONASS::UNICORN::MD4_HISTORY {
// Historical, byte-oriented reference only. Not for security, authentication,
// password storage, Git identity, or substitution for other digest algorithms.
// Independently expressed from RFC 1320 sections 2 and 3, not Appendix A code.
// Batch IłI POLISH TWIST / MD4.02-B.
using C=CHEEVE::YYYY;
using U32=CHEEVE::U32;
using U64=CHEEVE::U64;
constexpr C initial() noexcept {
 U32 w[4]{0x67452301U,0xefcdab89U,0x98badcfeU,0x10325476U};
 return CHEEVE::compose(w);
}
constexpr U32 rol(U32 x,unsigned n) noexcept {
 n&=31U;return n?U32((x<<n)|(x>>(32-n))):x;
}
constexpr U32 combine(unsigned r,U32 x,U32 y,U32 z) noexcept {
 if(r==0)return z^(x&(y^z));
 if(r==1)return (x&y)|((x|y)&z);
 return x^y^z;
}
constexpr void block(C& state,const unsigned char (&bytes)[64]) noexcept {
 U32 m[16]{},v[4]{},old[4]{};
 for(unsigned i=0;i<64;++i)m[i/4]|=U32(bytes[i])<<(8*(i%4));
 CHEEVE::decompose(state,v);
 for(unsigned i=0;i<4;++i)old[i]=v[i];
 constexpr unsigned rotations[3][4]={{3,7,11,19},{3,5,9,13},{3,9,11,15}};
 constexpr U32 constants[3]={0,0x5a827999U,0x6ed9eba1U};
 for(unsigned r=0;r<3;++r){
  for(unsigned j=0;j<16;++j){
   unsigned k=j;
   if(r==1)k=(j%4)*4+j/4;
   if(r==2)k=((j&1U)<<3)|((j&2U)<<1)|((j&4U)>>1)|((j&8U)>>3);
   unsigned a=(4-(j%4))%4;
   v[a]=rol(U32(v[a]+combine(r,v[(a+1)%4],v[(a+2)%4],v[(a+3)%4])+m[k]+constants[r]),rotations[r][j%4]);
  }
 }
 for(unsigned i=0;i<4;++i)v[i]+=old[i];
 state=CHEEVE::compose(v);
}
// Bounded in-memory input, constant scratch. Caller owns the input extent.
// Reject oversized input rather than implicitly accepting wrapped lengths.
constexpr bool digest(const unsigned char* data,U64 size,CHEEVE::WIRE& out) noexcept {
 if((!data&&size)||size>(1ULL<<32))return false;
 C state=initial();unsigned char b[64]{};
 U64 offset=0;
 while(size-offset>=64){
  for(unsigned i=0;i<64;++i)b[i]=data[offset+i];
  block(state,b);offset+=64;
 }
 for(unsigned i=0;i<64;++i)b[i]=0;
 unsigned tail=static_cast<unsigned>(size-offset);
 for(unsigned i=0;i<tail;++i)b[i]=data[offset+i];
 b[tail]=0x80;
 if(tail>=56){block(state,b);for(unsigned i=0;i<64;++i)b[i]=0;}
 U64 bits=size*8;
 for(unsigned i=0;i<8;++i)b[56+i]=static_cast<unsigned char>(bits>>(8*i));
 block(state,b);out=CHEEVE::serialize(state);return true;
}
constexpr bool regression() noexcept {
 CHEEVE::WIRE d{};
 constexpr unsigned char empty[16]={0x31,0xd6,0xcf,0xe0,0xd1,0x6a,0xe9,0x31,0xb7,0x3c,0x59,0xd7,0xe0,0xc0,0x89,0xc0};
 constexpr unsigned char abc[3]={97,98,99};
 constexpr unsigned char expected[16]={0xa4,0x48,0x01,0x7a,0xaf,0x21,0xd8,0x52,0x5f,0xc1,0x0a,0xe8,0x7a,0xa6,0x72,0x9d};
 if(!digest(nullptr,0,d))return false;
 for(unsigned i=0;i<16;++i)if(d.data[i]!=empty[i])return false;
 if(!digest(abc,3,d)||digest(nullptr,1,d)||digest(abc,(1ULL<<32)+1,d))return false;
 for(unsigned i=0;i<16;++i)if(d.data[i]!=expected[i])return false;
 return true;
}
static_assert(regression());
inline constexpr bool NATIVE_QUALIFIED=false,SECURITY_QUALIFIED=false,RELEASE_HOLD=true;
}
