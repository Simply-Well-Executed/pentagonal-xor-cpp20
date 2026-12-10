// SPDX-License-Identifier: 0BSD
#include "../include/BOOLEANSTAR_CALCI_LADDERDI_MULTIPLICATION.hpp"
namespace B=BOOLEANSTAR::CALCI::BREBAKING;
namespace P=B::PRODUCT;
using B::U64;using B::BYTE;
// Independent binary shift-and-add oracle, using bit-level full-adder logic.
// No production multiplication, radix-32 digit arithmetic or word carries.
template<unsigned N,unsigned M>
bool oracle(const U64 (&a)[N],const U64 (&b)[M],U64 (&out)[N+M]) noexcept {
    for(unsigned i=0;i<N+M;++i)out[i]=0;
    for(unsigned j=0;j<64*M;++j){
        if(!((b[j/64]>>(j%64))&1ULL))continue;
        bool carry=false;
        for(unsigned k=j;k<64*(N+M);++k){
            unsigned src=k-j;
            bool x=src<64*N&&((a[src/64]>>(src%64))&1ULL);
            bool y=((out[k/64]>>(k%64))&1ULL)!=0;
            bool sum=(x!=y)!=carry;
            carry=(x&&y)||(x&&carry)||(y&&carry);
            U64 mask=1ULL<<(k%64);
            if(sum)out[k/64]|=mask;else out[k/64]&=~mask;
        }
        if(carry)return false;
    }
    return true;
}
// Independent base-65536 convolution with delayed normalization.
template<unsigned N,unsigned M>
bool oracle16(const U64 (&a)[N],const U64 (&b)[M],const U64 (&out)[N+M]) noexcept {
    U64 digits[4*(N+M)+1]{};
    for(unsigned i=0;i<4*N;++i)for(unsigned j=0;j<4*M;++j)
        digits[i+j]+=((a[i/4]>>(16*(i%4)))&65535ULL)*((b[j/4]>>(16*(j%4)))&65535ULL);
    for(unsigned i=0;i<4*(N+M);++i){
        digits[i+1]+=digits[i]/65536ULL;digits[i]%=65536ULL;
        if(digits[i]!=((out[i/4]>>(16*(i%4)))&65535ULL))return false;
    }
    return digits[4*(N+M)]==0;
}
template<unsigned N,unsigned M>
bool fixture(const U64 (&a)[N],const U64 (&b)[M]) noexcept {
    U64 actual[N+M]{},expected[N+M]{},reverse[N+M]{},rx[N+M]{},aa[N]{},bb[M]{};
    BYTE bus[8*(N+M)]{};
    for(unsigned i=0;i<N;++i)aa[i]=a[i];
    for(unsigned i=0;i<M;++i)bb[i]=b[i];
    if(P::MULTIPLY(a,b,actual)!=P::STATE::EXACT||
       P::MULTIPLY(b,a,reverse)!=P::STATE::EXACT||
       !oracle(aa,bb,expected)||!oracle16(aa,bb,actual))return false;
    for(unsigned i=0;i<N;++i)if(a[i]!=aa[i])return false;
    for(unsigned i=0;i<M;++i)if(b[i]!=bb[i])return false;
    P::TX_PRODUCT(actual,bus);P::RX_PRODUCT(bus,rx);
    for(unsigned i=0;i<N+M;++i){
        if(actual[i]!=expected[i]||reverse[i]!=expected[i]||rx[i]!=expected[i])return false;
        U64 t=expected[i];
        for(unsigned j=0;j<8;++j){if(bus[8*i+j]!=BYTE(t%256))return false;t/=256;}
    }
    return true;
}
constexpr U64 next(U64& s) noexcept {s^=s<<13;s^=s>>7;s^=s<<17;return s;}
template<unsigned N,unsigned M>
bool widths() noexcept {
    U64 a[N]{},b[M]{};
    if(!fixture(a,b))return false;
    for(unsigned i=0;i<N;++i)a[i]=B::MAX;
    if(!fixture(a,b))return false;
    b[0]=1;if(!fixture(a,b))return false;
    for(unsigned i=0;i<M;++i)b[i]=B::MAX;
    if(!fixture(a,b))return false;
    for(unsigned i=0;i<N;++i)a[i]=0;
    a[N-1]=1ULL<<63;
    for(unsigned i=0;i<M;++i)b[i]=0;
    b[M-1]=1ULL<<63;
    if(!fixture(a,b))return false;
    U64 s=0x8123456789abcdefULL^(U64(N)<<8)^M;
    for(unsigned k=0;k<8;++k){
        for(unsigned i=0;i<N;++i)a[i]=next(s);
        for(unsigned i=0;i<M;++i)b[i]=next(s);
        if(!fixture(a,b))return false;
    }
    return true;
}
template<unsigned N,unsigned M=1>
bool row() noexcept {
    if(!widths<N,M>())return false;
    if constexpr(M<16)return row<N,M+1>();
    return true;
}
template<unsigned N=1>
bool matrix() noexcept {
    if(!row<N>())return false;
    if constexpr(N<16)return matrix<N+1>();
    return true;
}
int main(){
    U64 a[1]{31},b[1]{29},out[2]{};
    if(P::MULTIPLY(a,b,out)!=P::STATE::EXACT||out[0]!=899||out[1])return 1;
    // Exhaustive small operands against native scalar multiplication.
    for(U64 x=0;x<128;++x)for(U64 y=0;y<128;++y){
        a[0]=x;b[0]=y;
        if(P::MULTIPLY(a,b,out)!=P::STATE::EXACT||out[0]!=x*y||out[1])return 2;
    }
    return matrix()?0:3;
}
