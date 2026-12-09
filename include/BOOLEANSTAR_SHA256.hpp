// SPDX-License-Identifier: 0BSD
#pragma once
// SHA-256 candidate: same FIPS 180-4 parameters, circular schedule.
// Reference remains unchanged; shared immutable round constants and digest type.
#include "JSTAR_Independent_SHA256.hpp"
namespace BOOLEANSTAR::SHA256 {
namespace R=JSTAR::IndependentSHA256;
using U32=R::U32;
using U64=R::U64;
using Byte=R::Byte;
using Digest=R::Digest;
inline constexpr unsigned schedule_words=16;
inline constexpr unsigned schedule_bytes=schedule_words*sizeof(U32);
constexpr U32 CH(U32 x,U32 y,U32 z) noexcept {return z^(x&(y^z));}
constexpr U32 MAJ(U32 x,U32 y,U32 z) noexcept {return (x&y)|(z&(x|y));}
constexpr U32 small0(U32 x) noexcept {return R::rotr(x,7)^R::rotr(x,18)^(x>>3);}
constexpr U32 small1(U32 x) noexcept {return R::rotr(x,17)^R::rotr(x,19)^(x>>10);}
constexpr U32 big0(U32 x) noexcept {return R::rotr(x,2)^R::rotr(x,13)^R::rotr(x,22);}
constexpr U32 big1(U32 x) noexcept {return R::rotr(x,6)^R::rotr(x,11)^R::rotr(x,25);}
constexpr bool truth_table() noexcept {
    for(U32 i=0;i<8;++i){
        const U32 x=(i&4)?~U32(0):0,y=(i&2)?~U32(0):0,z=(i&1)?~U32(0):0;
        if(CH(x,y,z)!=((x&y)^(~x&z))||MAJ(x,y,z)!=((x&y)^(x&z)^(y&z)))return false;
    }
    return true;
}
static_assert(truth_table());
static_assert(schedule_bytes==64);
class Stream {
    U32 h[8]{0x6a09e667u,0xbb67ae85u,0x3c6ef372u,0xa54ff53au,0x510e527fu,0x9b05688cu,0x1f83d9abu,0x5be0cd19u};
    Byte block[64]{};
    U64 total{};
    unsigned used{};
    bool sealed{},failed{};
    constexpr void compress() noexcept {
        U32 w[schedule_words]{};
        for(unsigned i=0;i<16;++i)
            w[i]=(U32(block[4*i])<<24)|(U32(block[4*i+1])<<16)|(U32(block[4*i+2])<<8)|U32(block[4*i+3]);
        U32 a=h[0],b=h[1],c=h[2],d=h[3],e=h[4],f=h[5],g=h[6],v=h[7];
        for(unsigned i=0;i<64;++i){
            const unsigned j=i&15u;
            // Before overwriting W[t-16], read all four recurrence terms.
            if(i>=16) w[j]=w[j]+small0(w[(i-15)&15u])+w[(i-7)&15u]+small1(w[(i-2)&15u]);
            const U32 t1=v+big1(e)+CH(e,f,g)+R::K[i]+w[j];
            const U32 t2=big0(a)+MAJ(a,b,c);
            v=g;g=f;f=e;e=d+t1;d=c;c=b;b=a;a=t1+t2;
        }
        h[0]+=a;h[1]+=b;h[2]+=c;h[3]+=d;h[4]+=e;h[5]+=f;h[6]+=g;h[7]+=v;
        used=0;
    }
public:
    constexpr bool update(const Byte* p,U64 n) noexcept {
        if(sealed||failed||(!p&&n)||n>R::max_bytes-total){failed=true;return false;}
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
constexpr bool small_kat() noexcept {
    Stream a,b;Digest x{},y{};constexpr Byte abc[]{97,98,99};
    return a.finish(x)&&R::matches(x,"e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855")&&
           b.update(abc,1)&&b.update(abc+1,2)&&b.finish(y)&&R::matches(y,"ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad")&&
           !b.finish(y)&&!b.update(abc,3);
}
static_assert(small_kat());
}
