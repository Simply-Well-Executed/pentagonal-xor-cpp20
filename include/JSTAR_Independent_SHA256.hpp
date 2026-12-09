// SPDX-License-Identifier: 0BSD
#pragma once
// FIPS 180-4 SHA-256, byte-oriented, independent of OS and standard library.
namespace JSTAR::IndependentSHA256 {
using U32=unsigned int;
using U64=unsigned long long;
using Byte=unsigned char;
static_assert(sizeof(U32)==4 && sizeof(U64)==8 && static_cast<Byte>(256)==0);
inline constexpr U64 max_bytes=(~U64(0))/8;
struct Digest { Byte bytes[32]{}; };
constexpr bool equal(const Digest& a,const Digest& b) noexcept {
    U32 d=0;for(unsigned i=0;i<32;++i)d|=U32(a.bytes[i]^b.bytes[i]);return d==0;
}
inline constexpr U32 K[64]{
0x428a2f98u,0x71374491u,0xb5c0fbcfu,0xe9b5dba5u,0x3956c25bu,0x59f111f1u,0x923f82a4u,0xab1c5ed5u,
0xd807aa98u,0x12835b01u,0x243185beu,0x550c7dc3u,0x72be5d74u,0x80deb1feu,0x9bdc06a7u,0xc19bf174u,
0xe49b69c1u,0xefbe4786u,0x0fc19dc6u,0x240ca1ccu,0x2de92c6fu,0x4a7484aau,0x5cb0a9dcu,0x76f988dau,
0x983e5152u,0xa831c66du,0xb00327c8u,0xbf597fc7u,0xc6e00bf3u,0xd5a79147u,0x06ca6351u,0x14292967u,
0x27b70a85u,0x2e1b2138u,0x4d2c6dfcu,0x53380d13u,0x650a7354u,0x766a0abbu,0x81c2c92eu,0x92722c85u,
0xa2bfe8a1u,0xa81a664bu,0xc24b8b70u,0xc76c51a3u,0xd192e819u,0xd6990624u,0xf40e3585u,0x106aa070u,
0x19a4c116u,0x1e376c08u,0x2748774cu,0x34b0bcb5u,0x391c0cb3u,0x4ed8aa4au,0x5b9cca4fu,0x682e6ff3u,
0x748f82eeu,0x78a5636fu,0x84c87814u,0x8cc70208u,0x90befffau,0xa4506cebu,0xbef9a3f7u,0xc67178f2u};
constexpr U32 rotr(U32 x,unsigned n) noexcept {n&=31;return (x>>n)|(x<<((32-n)&31));}
class Stream {
    U32 h[8]{0x6a09e667u,0xbb67ae85u,0x3c6ef372u,0xa54ff53au,0x510e527fu,0x9b05688cu,0x1f83d9abu,0x5be0cd19u};
    Byte block[64]{};
    U64 total{};
    unsigned used{};
    bool sealed{},failed{};
    constexpr void compress() noexcept {
        U32 w[64]{};
        for(unsigned i=0;i<16;++i) w[i]=(U32(block[4*i])<<24)|(U32(block[4*i+1])<<16)|(U32(block[4*i+2])<<8)|U32(block[4*i+3]);
        for(unsigned i=16;i<64;++i){
            U32 x=w[i-15],y=w[i-2];
            w[i]=w[i-16]+(rotr(x,7)^rotr(x,18)^(x>>3))+w[i-7]+(rotr(y,17)^rotr(y,19)^(y>>10));
        }
        U32 a=h[0],b=h[1],c=h[2],d=h[3],e=h[4],f=h[5],g=h[6],v=h[7];
        for(unsigned i=0;i<64;++i){
            U32 t1=v+(rotr(e,6)^rotr(e,11)^rotr(e,25))+((e&f)^(~e&g))+K[i]+w[i];
            U32 t2=(rotr(a,2)^rotr(a,13)^rotr(a,22))+((a&b)^(a&c)^(b&c));
            v=g;g=f;f=e;e=d+t1;d=c;c=b;b=a;a=t1+t2;
        }
        h[0]+=a;h[1]+=b;h[2]+=c;h[3]+=d;h[4]+=e;h[5]+=f;h[6]+=g;h[7]+=v;
        used=0;
    }
public:
    constexpr bool update(const Byte* p,U64 n) noexcept {
        if(sealed||failed||(!p&&n)||n>max_bytes-total){failed=true;return false;}
        total+=n;
        for(U64 i=0;i<n;++i){block[used++]=p[i];if(used==64)compress();}
        return true;
    }
    constexpr bool finish(Digest& out) noexcept {
        if(sealed||failed)return false;
        sealed=true;const U64 bits=total*8;
        block[used++]=0x80;
        if(used>56){while(used<64)block[used++]=0;compress();}
        while(used<56)block[used++]=0;
        for(unsigned i=0;i<8;++i)block[used++]=Byte(bits>>(56-8*i));
        compress();
        for(unsigned i=0;i<8;++i)for(unsigned j=0;j<4;++j)out.bytes[4*i+j]=Byte(h[i]>>(24-8*j));
        return true;
    }
};
constexpr unsigned nibble(char c) noexcept {return c>='0'&&c<='9'?unsigned(c-'0'):c>='a'&&c<='f'?unsigned(c-'a'+10):16;}
template<unsigned N> constexpr bool matches(const Digest& d,const char(&hex)[N]) noexcept {
    if(N!=65)return false;
    for(unsigned i=0;i<32;++i){unsigned a=nibble(hex[2*i]),b=nibble(hex[2*i+1]);if(a>15||b>15||d.bytes[i]!=(a<<4|b))return false;}
    return hex[64]==0;
}
constexpr bool small_kat() noexcept {
    Stream a,b;Digest x{},y{};constexpr Byte abc[]{97,98,99};
    return a.finish(x)&&matches(x,"e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855")&&
           b.update(abc,1)&&b.update(abc+1,2)&&b.finish(y)&&matches(y,"ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad")&&
           !b.finish(y)&&!b.update(abc,3);
}
static_assert(small_kat());
}
