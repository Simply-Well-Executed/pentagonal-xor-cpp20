// SPDX-License-Identifier: 0BSD
#include "../include/BOOLEANSTAR_CALCI_LADDERDI_RAMEN_DIVISION.hpp"
namespace B=BOOLEANSTAR::CALCI::BREBAKING;
namespace R=B::RAMEN;
using B::U64;
// Independent base-2^16 schoolbook multiplication and addition.
// Each digit accumulation fits in 64 bits; no production carry or division helpers.
template<unsigned N>
bool reconstruct(const U64 (&n)[N],const U64 (&d)[N],const U64 (&q)[N],const U64 (&r)[N]) noexcept {
    constexpr unsigned K=4*N;
    U64 digits[2*K+1]{};
    for(unsigned i=0;i<K;++i){
        U64 qi=(q[i/4]>>(16*(i%4)))&65535ULL;
        for(unsigned j=0;j<K;++j)
            digits[i+j]+=qi*((d[j/4]>>(16*(j%4)))&65535ULL);
        digits[i]+=(r[i/4]>>(16*(i%4)))&65535ULL;
    }
    for(unsigned i=0;i<2*K;++i){digits[i+1]+=digits[i]/65536ULL;digits[i]%=65536ULL;}
    for(unsigned i=0;i<K;++i)if(digits[i]!=((n[i/4]>>(16*(i%4)))&65535ULL))return false;
    for(unsigned i=K;i<=2*K;++i)if(digits[i])return false;
    // Compare remainder independently, most significant differing digit first.
    for(unsigned i=K;i!=0;--i){
        unsigned j=i-1;
        U64 rd=(r[j/4]>>(16*(j%4)))&65535ULL,dd=(d[j/4]>>(16*(j%4)))&65535ULL;
        if(rd!=dd)return rd<dd;
    }
    return false;
}
constexpr U64 next(U64& s) noexcept {s^=s<<13;s^=s>>7;s^=s<<17;return s;}
template<unsigned N>
bool fixture(const U64 (&n)[N],const U64 (&d)[N]) noexcept {
    U64 q[N]{},r[N]{},nn[N]{},dd[N]{};
    for(unsigned i=0;i<N;++i){nn[i]=n[i];dd[i]=d[i];}
    if(R::DIVIDE(n,d,q,r)!=R::STATE::EXACT||!reconstruct(nn,dd,q,r))return false;
    for(unsigned i=0;i<N;++i)if(n[i]!=nn[i]||d[i]!=dd[i])return false;
    if constexpr(N==1)if(q[0]!=n[0]/d[0]||r[0]!=n[0]%d[0])return false;
    return true;
}
template<unsigned N>
bool width() noexcept {
    U64 n[N]{},d[N]{},q[N]{},r[N]{};
    q[0]=17;r[0]=23;
    if(R::DIVIDE(n,d,q,r)!=R::STATE::INVALID||q[0]!=17||r[0]!=23)return false;
    d[0]=1;
    if(!fixture(n,d))return false;
    for(unsigned i=0;i<N;++i)n[i]=B::MAX;
    if(!fixture(n,d))return false;
    for(unsigned i=0;i<N;++i)d[i]=B::MAX;
    if(!fixture(n,d))return false;
    n[0]=0;if(!fixture(n,d))return false;
    // Alias rejection must not mutate either source.
    if(R::DIVIDE(n,d,n,r)!=R::STATE::INVALID||n[0]!=0)return false;
    if(R::DIVIDE(n,d,q,q)!=R::STATE::INVALID||q[0]!=17)return false;
    for(unsigned k=0;k<64*N;++k){
        for(unsigned i=0;i<N;++i){n[i]=B::MAX;d[i]=0;}
        d[k/64]=1ULL<<(k%64);
        if(!fixture(n,d))return false;
    }
    U64 s=0x98b712a3c4d5e6f1ULL^N;
    for(unsigned k=0;k<256;++k){
        for(unsigned i=0;i<N;++i){n[i]=next(s);d[i]=next(s);}
        // Vary divisor significant width and exercise large quotients.
        for(unsigned i=1+k%N;i<N;++i)d[i]=0;
        d[0]|=1;
        if(!fixture(n,d))return false;
    }
    return true;
}
int main(){
    U64 n[1]{31},d[1]{4},q[1]{},r[1]{};
    if(R::DIVIDE(n,d,q,r)!=R::STATE::EXACT||q[0]!=7||r[0]!=3)return 1;
    for(U64 a=0;a<128;++a)for(U64 b=1;b<128;++b){
        n[0]=a;d[0]=b;if(!fixture(n,d))return 2;
    }
    return width<1>()&&width<2>()&&width<3>()&&width<4>()&&
           width<5>()&&width<6>()&&width<7>()&&width<8>()&&
           width<9>()&&width<10>()&&width<11>()&&width<12>()&&
           width<13>()&&width<14>()&&width<15>()&&width<16>()?0:3;
}
