// SPDX-License-Identifier: 0BSD
#pragma once
// BIOFIZZ CROWN R03: offline exact two-erasure record codec.
// Zero includes, no allocation, no hardware or network.
namespace GLONASS::BIOFIZZ::CROWN_R03 {
using U=unsigned long long;
using B=unsigned char;
using Z=decltype(sizeof(0));
static_assert(sizeof(U)==8&&sizeof(Z)==8&&sizeof(void*)==8);
static_assert(static_cast<B>(~0u)==255u);
inline constexpr Z payload=32, limb=(payload+2)/3, limbs=5, wire=limbs*limb;
struct BASE { B byte[payload]{}; };
struct FRAME { B byte[wire]{}; };
static_assert(sizeof(BASE)==32&&sizeof(FRAME)==55&&limb==11);
enum class RESULT:U { COMPLETE=0, RECOVERED=1, HOLD=2, REJECTED=3 };
constexpr U xtime(U x) noexcept {
    return ((x&0x7f7f7f7f7f7f7f7fULL)<<1)^
           (((x>>7)&0x0101010101010101ULL)*0x1bULL);
}
constexpr U mul(U x,U c) noexcept {
    U y=0;
    while(c){if(c&1)y^=x;c>>=1;x=xtime(x);}
    return y;
}
constexpr U inv(U c) noexcept {
    // Only nonzero coefficients 1,2,4 and pairwise XORs 3,5,6.
    switch(c){case 1:return 1;case 2:return 0x8d;case 4:return 0xcb;
        case 3:return 0xf6;case 5:return 0x52;case 6:return 0x7b;default:return 0;}
}
static_assert(mul(2,inv(2))==1&&mul(4,inv(4))==1&&mul(3,inv(3))==1&&
              mul(5,inv(5))==1&&mul(6,inv(6))==1);
constexpr U load(const B* p,Z n) noexcept {
    U v=0;for(Z i=0;i<n;++i)v|=U(p[i])<<(8*i);return v;
}
constexpr void store(B* p,Z n,U v) noexcept {
    for(Z i=0;i<n;++i)p[i]=static_cast<B>(v>>(8*i));
}
constexpr bool same(const BASE& a,const BASE& b) noexcept {
    for(Z i=0;i<payload;++i)if(a.byte[i]!=b.byte[i])return false;
    return true;
}
constexpr FRAME encode(const BASE& b) noexcept {
    FRAME f{};
    for(Z i=0;i<payload;++i)f.byte[i]=b.byte[i];
    // 3 systematic limbs (32 bytes + 1 zero pad), two parity limbs.
    for(Z off=0;off<limb;off+=8){
        const Z n=off==0?8:limb-8;
        const U a=load(f.byte+off,n),d=load(f.byte+limb+off,n),
                e=load(f.byte+2*limb+off,n);
        store(f.byte+3*limb+off,n,a^d^e);
        store(f.byte+4*limb+off,n,a^xtime(d)^xtime(xtime(e)));
    }
    return f;
}
// present is an independently supplied five-bit availability mask.
// Absent slots are ignored; callers supply a readable full-sized frame.
// No guessed error location. Three survivors alone cannot authenticate.
constexpr RESULT recover(const FRAME& f,U present,BASE& out) noexcept {
    if(present&~31ULL)return RESULT::REJECTED;
    U count=0,missing[2]{},m=0;
    for(U k=0;k<5;++k)if(present&(1ULL<<k))++count;
    if(count<3)return RESULT::HOLD;
    for(U k=0;k<3;++k)if(!(present&(1ULL<<k)))missing[m++]=k;
    BASE b{};
    constexpr U coef[3]={1,2,4};
    for(Z off=0;off<limb;off+=8){
        const Z n=off==0?8:limb-8;
        U d[3]{},p=0,q=0;
        for(U k=0;k<3;++k)if(present&(1ULL<<k)){
            d[k]=load(f.byte+k*limb+off,n);
            if(m){
                if(present&8)p^=d[k];
                if(m==2||!(present&8))q^=mul(d[k],coef[k]);
            }
        }
        if(m==1){
            const U i=missing[0];
            if(present&8)d[i]=load(f.byte+3*limb+off,n)^p;
            else d[i]=mul(load(f.byte+4*limb+off,n)^q,inv(coef[i]));
        }else if(m==2){
            const U i=missing[0],j=missing[1];
            const U s=load(f.byte+3*limb+off,n)^p;
            const U t=load(f.byte+4*limb+off,n)^q;
            d[i]=mul(t^mul(s,coef[j]),inv(coef[i]^coef[j]));
            d[j]=s^d[i];
        }
        for(U k=0;k<3;++k)for(Z j=0;j<n;++j){
            const Z at=k*limb+off+j;
            const B v=static_cast<B>(d[k]>>(8*j));
            if(at<payload)b.byte[at]=v;
            else if(v)return RESULT::REJECTED;
        }
    }
    const FRAME check=encode(b);
    for(U k=0;k<5;++k)if(present&(1ULL<<k))
        for(Z j=0;j<limb;++j)if(f.byte[k*limb+j]!=check.byte[k*limb+j])
            return RESULT::REJECTED;
    out=b;return count==5?RESULT::COMPLETE:RESULT::RECOVERED;
}
// Independent scalar field oracle for qualification (not the fast path).
constexpr B scalar(B x,B c) noexcept {
    unsigned a=x,y=0;
    for(unsigned i=0;i<8;++i){
        if(c&(1u<<i))y^=a;
        a<<=1;if(a&256u)a^=0x11bu;
    }
    return static_cast<B>(y);
}
constexpr BASE pattern(U seed) noexcept {
    BASE b{};for(Z i=0;i<32;++i)b.byte[i]=static_cast<B>(seed+37*i+11*i*i);return b;
}
constexpr bool fixture(U mask) noexcept {
    const BASE b=pattern(0x53);FRAME f=encode(b);
    for(Z i=0;i<limb;++i){
        const B a=f.byte[i],d=f.byte[limb+i],e=f.byte[2*limb+i];
        if(f.byte[3*limb+i]!=(a^d^e)||f.byte[4*limb+i]!=(a^scalar(d,2)^scalar(e,4)))return false;
    }
    U count=0;
    for(U k=0;k<5;++k)if(mask&(1ULL<<k))++count;
    else for(Z j=0;j<limb;++j)f.byte[k*limb+j]=0xa5;
    BASE out=pattern(7);const BASE old=out;
    const auto r=recover(f,mask,out);
    return count<3?r==RESULT::HOLD&&same(out,old):
        r==(count==5?RESULT::COMPLETE:RESULT::RECOVERED)&&same(out,b);
}
template<U M> struct CHECK:CHECK<M-1>{static_assert(fixture(M));};
template<> struct CHECK<0>{static_assert(fixture(0));};
static_assert(sizeof(CHECK<31>)>0);
constexpr bool negative() noexcept {
    const BASE b=pattern(1);FRAME f=encode(b);BASE out=pattern(2);const BASE old=out;
    f.byte[0]^=1;
    if(recover(f,31,out)!=RESULT::REJECTED||!same(out,old))return false;
    return recover(f,32,out)==RESULT::REJECTED&&same(out,old);
}
static_assert(negative());
// Information bound: any three 10-byte limbs have at most 240 bits.
static_assert(3*(limb-1)<payload&&3*limb>=payload);
constexpr bool edge_cases() noexcept {
    BASE b{};
    for(Z i=0;i<payload;++i)b.byte[i]=255;
    const auto f=encode(b);
    if(f.byte[31]!=255||f.byte[32]!=0)return false;
    BASE out{};
    if(recover(f,28,out)!=RESULT::RECOVERED||!same(out,b))return false;
    auto bad=f;bad.byte[32]=1;
    // Three systematic survivors, no parity available: padding still rejects.
    if(recover(bad,7,out)!=RESULT::REJECTED||!same(out,b))return false;
    return true;
}
static_assert(edge_cases());
// Keep basis fixture evaluation per byte to bound constexpr work.
template<U M,Z I> constexpr bool basis_byte() noexcept {
    for(unsigned j=0;j<8;++j){
        BASE b{},out{};b.byte[I]=static_cast<B>(1u<<j);
        const auto f=encode(b);
        if(recover(f,M,out)!=RESULT::RECOVERED||!same(b,out))return false;
    }
    return true;
}
template<U M,Z I> struct BASIS: BASIS<M,I-1>{static_assert(basis_byte<M,I>());};
template<U M> struct BASIS<M,0>{static_assert(basis_byte<M,0>());};
static_assert(sizeof(BASIS<7,31>)&&sizeof(BASIS<11,31>)&&sizeof(BASIS<19,31>)&&
              sizeof(BASIS<13,31>)&&sizeof(BASIS<21,31>)&&sizeof(BASIS<25,31>)&&
              sizeof(BASIS<14,31>)&&sizeof(BASIS<22,31>)&&sizeof(BASIS<26,31>)&&
              sizeof(BASIS<28,31>));
} // namespace GLONASS::BIOFIZZ::CROWN_R03
