// SPDX-License-Identifier: 0BSD
#pragma once
#include "CGMPX.hpp"
namespace GLONASS::BITTPARING {
using U=CGMPX::U;
using Byte=CGMPX::H::Byte;
inline constexpr U MAX_BITS=32;
inline constexpr bool RELEASE_HOLD=true;
constexpr U mask(unsigned n) noexcept {
 return n<=MAX_BITS?((U(1)<<n)-1):0;
}
// Interleave A into even bit positions, B into odd positions.
// Reject excess high bits rather than silently truncate.
constexpr bool pair(U a,U b,unsigned n,U& out) noexcept {
 if(n>MAX_BITS||(a&~mask(n))||(b&~mask(n)))return false;
 U p=0;
 for(unsigned j=0;j<n;++j){
  p|=((a>>j)&1ULL)<<(2*j);
  p|=((b>>j)&1ULL)<<(2*j+1);
 }
 out=p;return true;
}
constexpr bool unpair(U p,unsigned n,U& a,U& b) noexcept {
 if(&a==&b||n>MAX_BITS)return false;
 if(n<MAX_BITS&&(p>>(2*n)))return false;
 U x=0,y=0;
 for(unsigned j=0;j<n;++j){
  x|=((p>>(2*j))&1ULL)<<j;
  y|=((p>>(2*j+1))&1ULL)<<j;
 }
 a=x;b=y;return true;
}
// Canonical frame: width byte then ceil(2*width/8) little-endian bytes.
// Width is explicit; high padding bits must be zero.
constexpr U extent(unsigned n) noexcept {
 return n<=MAX_BITS?1+(2*n+7)/8:0;
}
constexpr bool encode(U a,U b,unsigned n,Byte* dst,U cap,U& written) noexcept {
 U p=0;const U size=extent(n);
 if(!dst||!size||cap<size||!pair(a,b,n,p))return false;
 dst[0]=Byte(n);
 for(U j=1;j<size;++j)dst[j]=Byte(p>>(8*(j-1)));
 written=size;return true;
}
constexpr bool decode(const Byte* src,U size,U& a,U& b) noexcept {
 if(!src||!size)return false;
 const unsigned n=src[0];
 if(!extent(n)||extent(n)!=size)return false;
 U p=0;
 for(U j=1;j<size;++j)p|=U(src[j])<<(8*(j-1));
 return unpair(p,n,a,b);
}
// Accounting compares against two explicit fixed-width 64-bit fields.
// This is representation packing, not general-purpose compression.
constexpr CGMPX::B::BYTES baseline() noexcept {return {16};}
constexpr CGMPX::B::BYTES packed_extent(unsigned n) noexcept {return {extent(n)};}
}
