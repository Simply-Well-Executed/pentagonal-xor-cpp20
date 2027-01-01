// SPDX-License-Identifier: 0BSD
#pragma once
namespace GLONASS::UNICORN::CHEEVE {
// Batch: IłI POLISH TWIST. Lot MD4.01, cross-reference H04.C01.
// General-purpose four-word storage only; no hash, cipher or key recovery.
// Original representation code; no RFC reference implementation imported.
using U32=unsigned int;
using U64=unsigned long long;
static_assert(sizeof(U32)==4&&sizeof(U64)==8);
inline constexpr U64 MASK=0xffffffffULL;
constexpr U64 fusion(U32 a,U32 b) noexcept {
 return (U64(a)<<32)|U64(b);
}
constexpr U64 chevron(U64 v) noexcept {
 return (v<<32)|(v>>32);
}
struct YYYY {U64 first{},second{};};
constexpr YYYY compose(const U32 (&words)[4]) noexcept {
 return {fusion(words[0],words[1]),fusion(words[2],words[3])};
}
constexpr bool gate32(YYYY s,unsigned i,U32& out) noexcept {
 if(i>=4)return false;
 U64 pair=i<2?s.first:s.second;
 out=static_cast<U32>((i&1)?pair&MASK:pair>>32);return true;
}
constexpr bool gate64(YYYY s,unsigned i,U64& out) noexcept {
 if(i>=2)return false;
 out=i?s.second:s.first;return true;
}
constexpr void decompose(YYYY s,U32 (&words)[4]) noexcept {
 for(unsigned i=0;i<4;++i)gate32(s,i,words[i]);
}
constexpr YYYY polish_twist(YYYY s) noexcept {
 return {chevron(s.first),chevron(s.second)};
}
constexpr bool same(YYYY a,YYYY b) noexcept {
 return a.first==b.first&&a.second==b.second;
}
// Canonical logical word order, little-endian bytes per word.
// Explicit encoding, independent of native layout and padding.
struct WIRE {unsigned char data[16]{};};
constexpr WIRE serialize(YYYY s) noexcept {
 WIRE w{};
 for(unsigned i=0;i<4;++i){
  U32 v{};gate32(s,i,v);
  for(unsigned j=0;j<4;++j)w.data[4*i+j]=static_cast<unsigned char>(v>>(8*j));
 }
 return w;
}
constexpr bool deserialize(const unsigned char* data,unsigned size,YYYY& out) noexcept {
 if(!data||size!=16)return false;
 U32 words[4]{};
 for(unsigned i=0;i<4;++i)for(unsigned j=0;j<4;++j)
  words[i]|=U32(data[4*i+j])<<(8*j);
 out=compose(words);return true;
}
constexpr bool regression() noexcept {
 U32 words[4]{0x01234567U,0x89abcdefU,0,0xffffffffU},back[4]{};
 auto s=compose(words);auto t=polish_twist(s);
 if(s.first!=0x0123456789abcdefULL||s.second!=0x00000000ffffffffULL||
 t.first!=0x89abcdef01234567ULL||t.second!=0xffffffff00000000ULL||
 !same(polish_twist(t),s))return false;
 decompose(s,back);
 for(unsigned i=0;i<4;++i)if(words[i]!=back[i])return false;
 U32 v=7;U64 p=9;
 if(gate32(s,4,v)||v!=7||gate64(s,2,p)||p!=9||
 !gate64(s,1,p)||p!=s.second)return false;
 auto w=serialize(s);YYYY decoded{};
 if(w.data[0]!=0x67||w.data[3]!=0x01||w.data[4]!=0xef||
 !deserialize(w.data,16,decoded)||!same(s,decoded)||
 deserialize(w.data,15,decoded)||deserialize(nullptr,16,decoded)||
 !same(s,decoded))return false;
 // Single-bit coverage across the entire logical state.
 for(unsigned i=0;i<128;++i){
  U32 one[4]{};one[i/32]=U32{1}<<(i%32);
  auto a=compose(one);auto bytes=serialize(a);
  if(!deserialize(bytes.data,16,decoded)||!same(a,decoded)||
     !same(polish_twist(polish_twist(a)),a))return false;
 }
 return true;
}
static_assert(regression());
inline constexpr bool NATIVE_QUALIFIED=false,RELEASE_HOLD=true;
}
