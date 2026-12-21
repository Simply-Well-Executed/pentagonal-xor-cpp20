// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_UNICORN_MD4_HISTORY.hpp"
namespace GLONASS::UNICORN::MD4_SILVERHAND {
// Historical regression only. RFC 1320 Appendix A.5 published test values.
// Independent padding construction for boundary comparison; shares block core.
using U64=MD4_HISTORY::U64;
constexpr unsigned nibble(char c) noexcept {
 return c>='0'&&c<='9'?unsigned(c-'0'):unsigned(c-'a'+10);
}
constexpr bool matches(const CHEEVE::WIRE& w,const char (&hex)[33]) noexcept {
 for(unsigned i=0;i<16;++i)
  if(w.data[i]!=16*nibble(hex[2*i])+nibble(hex[2*i+1]))return false;
 return true;
}
template<unsigned N>
constexpr bool vector(const char (&message)[N],const char (&hex)[33]) noexcept {
 unsigned char bytes[N]{};
 for(unsigned i=0;i<N-1;++i)bytes[i]=static_cast<unsigned char>(message[i]);
 CHEEVE::WIRE w{};
 return MD4_HISTORY::digest(bytes,N-1,w)&&matches(w,hex);
}
constexpr bool boundary(unsigned length) noexcept {
 if(length>128)return false;
 unsigned char data[128]{},padded[192]{};
 for(unsigned i=0;i<length;++i)data[i]=padded[i]=static_cast<unsigned char>(i);
 padded[length]=128;
 unsigned extent=((length+9+63)/64)*64;
 U64 bits=U64(length)*8;
 for(unsigned i=0;i<8;++i)padded[extent-8+i]=static_cast<unsigned char>(bits>>(8*i));
 auto state=MD4_HISTORY::initial();
 for(unsigned offset=0;offset<extent;offset+=64){
  unsigned char block[64]{};
  for(unsigned i=0;i<64;++i)block[i]=padded[offset+i];
  MD4_HISTORY::block(state,block);
 }
 CHEEVE::WIRE actual{};
 if(!MD4_HISTORY::digest(data,length,actual))return false;
 auto expected=CHEEVE::serialize(state);
 for(unsigned i=0;i<16;++i)if(actual.data[i]!=expected.data[i])return false;
 return true;
}
constexpr bool regression() noexcept {
 if(!MD4_HISTORY::regression()||
 !vector("a","bde52cb31de33e46245e05fbdbd6fb24")||
 !vector("message digest","d9130a8164549fe818874806e1c7014b")||
 !vector("abcdefghijklmnopqrstuvwxyz","d79e1c308aa5bbcdeea8ed63df412da9")||
 !vector("ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789","043f8582f241db351ce627e153e7f0e4")||
 !vector("12345678901234567890123456789012345678901234567890123456789012345678901234567890","e33b4ddc9c38f2199c3e7b164fcc0536"))return false;
 constexpr unsigned lengths[]{0,1,55,56,57,63,64,65,119,120,121,127,128};
 for(unsigned i=0;i<13;++i)if(!boundary(lengths[i]))return false;
 CHEEVE::WIRE w{};for(unsigned i=0;i<16;++i)w.data[i]=static_cast<unsigned char>(i+1);
 if(MD4_HISTORY::digest(nullptr,1,w)||MD4_HISTORY::digest(nullptr,(1ULL<<32)+1,w))return false;
 for(unsigned i=0;i<16;++i)if(w.data[i]!=i+1)return false;
 return true;
}
static_assert(regression());
inline constexpr bool NATIVE_QUALIFIED=false,RELEASE_HOLD=true;
}
