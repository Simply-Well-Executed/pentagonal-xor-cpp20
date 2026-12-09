// SPDX-License-Identifier: 0BSD
#pragma once
#include "BOOLEANSTAR_SHA_Topology.hpp"
namespace BOOLEANSTAR::SHA512 {
using U64=unsigned long long;
using Byte=unsigned char;
static_assert(sizeof(U64)==8 && static_cast<Byte>(256)==0);
struct Digest {Byte bytes[64]{};};
inline constexpr unsigned schedule_bytes=128;
inline constexpr U64 K[80]{
0x428a2f98d728ae22ull,0x7137449123ef65cdull,0xb5c0fbcfec4d3b2full,0xe9b5dba58189dbbcull,
0x3956c25bf348b538ull,0x59f111f1b605d019ull,0x923f82a4af194f9bull,0xab1c5ed5da6d8118ull,
0xd807aa98a3030242ull,0x12835b0145706fbeull,0x243185be4ee4b28cull,0x550c7dc3d5ffb4e2ull,
0x72be5d74f27b896full,0x80deb1fe3b1696b1ull,0x9bdc06a725c71235ull,0xc19bf174cf692694ull,
0xe49b69c19ef14ad2ull,0xefbe4786384f25e3ull,0x0fc19dc68b8cd5b5ull,0x240ca1cc77ac9c65ull,
0x2de92c6f592b0275ull,0x4a7484aa6ea6e483ull,0x5cb0a9dcbd41fbd4ull,0x76f988da831153b5ull,
0x983e5152ee66dfabull,0xa831c66d2db43210ull,0xb00327c898fb213full,0xbf597fc7beef0ee4ull,
0xc6e00bf33da88fc2ull,0xd5a79147930aa725ull,0x06ca6351e003826full,0x142929670a0e6e70ull,
0x27b70a8546d22ffcull,0x2e1b21385c26c926ull,0x4d2c6dfc5ac42aedull,0x53380d139d95b3dfull,
0x650a73548baf63deull,0x766a0abb3c77b2a8ull,0x81c2c92e47edaee6ull,0x92722c851482353bull,
0xa2bfe8a14cf10364ull,0xa81a664bbc423001ull,0xc24b8b70d0f89791ull,0xc76c51a30654be30ull,
0xd192e819d6ef5218ull,0xd69906245565a910ull,0xf40e35855771202aull,0x106aa07032bbd1b8ull,
0x19a4c116b8d2d0c8ull,0x1e376c085141ab53ull,0x2748774cdf8eeb99ull,0x34b0bcb5e19b48a8ull,
0x391c0cb3c5c95a63ull,0x4ed8aa4ae3418acbull,0x5b9cca4f7763e373ull,0x682e6ff3d6b2b8a3ull,
0x748f82ee5defb2fcull,0x78a5636f43172f60ull,0x84c87814a1f0ab72ull,0x8cc702081a6439ecull,
0x90befffa23631e28ull,0xa4506cebde82bde9ull,0xbef9a3f7b2c67915ull,0xc67178f2e372532bull,
0xca273eceea26619cull,0xd186b8c721c0c207ull,0xeada7dd6cde0eb1eull,0xf57d4f7fee6ed178ull,
0x06f067aa72176fbaull,0x0a637dc5a2c898a6ull,0x113f9804bef90daeull,0x1b710b35131c471bull,
0x28db77f523047d84ull,0x32caab7b40c72493ull,0x3c9ebe0a15c9bebcull,0x431d67c49c100d4cull,
0x4cc5d4becb3e42b6ull,0x597f299cfc657e2aull,0x5fcb6fab3ad6faecull,0x6c44198c4a475817ull};
struct Parameters {
    using Word=U64;
    static constexpr unsigned rounds=80;
    static constexpr Word constant(unsigned i) noexcept{return K[i];}
    static constexpr Word small0(Word x) noexcept{return Topology::rotr(x,1)^Topology::rotr(x,8)^(x>>7);}
    static constexpr Word small1(Word x) noexcept{return Topology::rotr(x,19)^Topology::rotr(x,61)^(x>>6);}
    static constexpr Word big0(Word x) noexcept{return Topology::rotr(x,28)^Topology::rotr(x,34)^Topology::rotr(x,39);}
    static constexpr Word big1(Word x) noexcept{return Topology::rotr(x,14)^Topology::rotr(x,18)^Topology::rotr(x,41);}
};
// Exact 128-bit bit length, rejecting overflow before mutation.
struct Length {
    U64 hi{},lo{};
    constexpr bool add_bytes(U64 n) noexcept {
        const U64 next=lo+(n<<3);
        const U64 carry=next<lo?1:0;
        const U64 upper=(n>>61)+carry;
        if(upper>~U64(0)-hi)return false;
        hi+=upper;lo=next;return true;
    }
};
template<bool Circular=true> class BasicStream {
    U64 h[8]{0x6a09e667f3bcc908ull,0xbb67ae8584caa73bull,0x3c6ef372fe94f82bull,0xa54ff53a5f1d36f1ull,
             0x510e527fade682d1ull,0x9b05688c2b3e6c1full,0x1f83d9abfb41bd6bull,0x5be0cd19137e2179ull};
    Byte block[128]{};
    Length total{};
    unsigned used{};
    bool sealed{},failed{};
    constexpr void compress() noexcept {
        if constexpr(Circular) Topology::compress<Parameters>(h,block);
        else {
            U64 w[80]{};
            for(unsigned i=0;i<16;++i)for(unsigned j=0;j<8;++j)w[i]=(w[i]<<8)|U64(block[i*8+j]);
            for(unsigned i=16;i<80;++i)w[i]=w[i-16]+Parameters::small0(w[i-15])+w[i-7]+Parameters::small1(w[i-2]);
            U64 a=h[0],b=h[1],c=h[2],d=h[3],e=h[4],f=h[5],g=h[6],v=h[7];
            for(unsigned i=0;i<80;++i){
                const U64 t1=v+Parameters::big1(e)+((e&f)^(~e&g))+K[i]+w[i];
                const U64 t2=Parameters::big0(a)+((a&b)^(a&c)^(b&c));
                v=g;g=f;f=e;e=d+t1;d=c;c=b;b=a;a=t1+t2;
            }
            h[0]+=a;h[1]+=b;h[2]+=c;h[3]+=d;h[4]+=e;h[5]+=f;h[6]+=g;h[7]+=v;
        }
        used=0;
    }
public:
    constexpr bool update(const Byte* p,U64 n) noexcept {
        if(sealed||failed||(!p&&n)||!total.add_bytes(n)){failed=true;return false;}
        for(U64 i=0;i<n;++i){block[used++]=p[i];if(used==128)compress();}
        return true;
    }
    constexpr bool finish(Digest& out) noexcept {
        if(sealed||failed)return false;
        sealed=true;block[used++]=0x80;
        if(used>112){while(used<128)block[used++]=0;compress();}
        while(used<112)block[used++]=0;
        for(unsigned i=0;i<8;++i)block[used++]=Byte(total.hi>>(56-8*i));
        for(unsigned i=0;i<8;++i)block[used++]=Byte(total.lo>>(56-8*i));
        compress();
        for(unsigned i=0;i<8;++i)for(unsigned j=0;j<8;++j)out.bytes[8*i+j]=Byte(h[i]>>(56-8*j));
        return true;
    }
};
using Stream=BasicStream<true>;
using Reference=BasicStream<false>;
constexpr bool equal(const Digest& a,const Digest& b) noexcept {
    unsigned diff=0;for(unsigned i=0;i<64;++i)diff|=a.bytes[i]^b.bytes[i];return diff==0;
}
constexpr unsigned nibble(char c) noexcept{return c>='0'&&c<='9'?unsigned(c-'0'):c>='a'&&c<='f'?unsigned(c-'a'+10):16;}
template<unsigned N> constexpr bool matches(const Digest& d,const char(&hex)[N]) noexcept {
    if constexpr(N!=129)return false;
    else {for(unsigned i=0;i<64;++i){unsigned a=nibble(hex[2*i]),b=nibble(hex[2*i+1]);if(a>15||b>15||d.bytes[i]!=((a<<4)|b))return false;}return hex[128]==0;}
}
constexpr bool known() noexcept {
    Stream a,b;Reference c;Digest x{},y{},z{};constexpr Byte abc[]{97,98,99};
    return a.finish(x)&&matches(x,"cf83e1357eefb8bdf1542850d66d8007d620e4050b5715dc83f4a921d36ce9ce47d0d13c5d85f2b0ff8318d2877eec2f63b931bd47417a81a538327af927da3e")&&
        b.update(abc,3)&&c.update(abc,3)&&b.finish(y)&&c.finish(z)&&equal(y,z)&&matches(y,"ddaf35a193617abacc417349ae20413112e6fa4e89a97ea20a9eeee64b55d39a2192992a274fc1a836ba3c23a3feebbd454d4423643ce80e2a9ac94fa54ca49f");
}
static_assert(known());
constexpr bool length_test() noexcept {
    Length x{0,~U64(0)-7};
    if(!x.add_bytes(1)||x.hi!=1||x.lo!=0)return false;
    Length y{~U64(0),~U64(0)-7};
    return !y.add_bytes(1)&&y.hi==~U64(0)&&y.lo==~U64(0)-7;
}
static_assert(length_test());
}
