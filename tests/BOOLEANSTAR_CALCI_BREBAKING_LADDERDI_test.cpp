// SPDX-License-Identifier: 0BSD
#include "../include/BOOLEANSTAR_CALCI_BREBAKING_LADDERDI.hpp"
namespace B=BOOLEANSTAR::CALCI::BREBAKING;
using B::U64;using B::BYTE;
// Independent one-bit truth-table oracle, no word addition/subtraction.
template<unsigned N>
bool oracle(const U64 (&a)[N],const U64 (&b)[N],U64 (&o)[N],bool sub) noexcept {
    bool c=false;
    for(unsigned i=0;i<N;++i){
        o[i]=0;
        for(unsigned j=0;j<64;++j){
            bool x=((a[i]>>j)&1)!=0,y=((b[i]>>j)&1)!=0;
            bool z=(x!=y)!=c;
            if(z)o[i]|=1ULL<<j;
            c=sub?(!x&&(y||c))||(y&&c):(x&&y)||(x&&c)||(y&&c);
        }
    }
    return c;
}
constexpr U64 step(U64& s) noexcept {
    s^=s<<13;s^=s>>7;s^=s<<17;return s;
}
template<unsigned N>
bool fixture(const U64 (&a)[N],const U64 (&b)[N]) noexcept {
    U64 actual[N]{},expected[N]{},wide[N+1]{},alias[N]{},decoded[N]{};
    BYTE bus[8*N]{};
    B::TX(a,bus);B::RX(bus,decoded);
    for(unsigned i=0;i<N;++i){
        if(decoded[i]!=a[i])return false;
        U64 t=a[i];
        for(unsigned j=0;j<8;++j){if(bus[8*i+j]!=BYTE(t%256))return false;t/=256;}
    }
    bool c=oracle(a,b,expected,false);
    if(B::LADDERDI_ADD(a,b,actual)!=c)return false;
    B::LADDERDI_WIDE_ADD(a,b,wide);
    if(wide[N]!=U64(c))return false;
    for(unsigned i=0;i<N;++i){if(actual[i]!=expected[i]||wide[i]!=expected[i])return false;alias[i]=a[i];}
    if(B::LADDERDI_ADD(alias,b,alias)!=c)return false;
    for(unsigned i=0;i<N;++i)if(alias[i]!=expected[i])return false;
    c=oracle(a,b,expected,true);
    if(B::LADDERDI_SUB(a,b,actual)!=c)return false;
    for(unsigned i=0;i<N;++i){if(actual[i]!=expected[i])return false;alias[i]=b[i];}
    if(B::LADDERDI_SUB(a,alias,alias)!=c)return false;
    for(unsigned i=0;i<N;++i)if(alias[i]!=expected[i])return false;
    return true;
}
template<unsigned N>
bool width() noexcept {
    U64 a[N]{},b[N]{};
    if(!fixture(a,b))return false;
    for(unsigned i=0;i<N;++i)a[i]=B::MAX;
    b[0]=1;if(!fixture(a,b)||!fixture(b,a))return false;
    for(unsigned i=0;i<N;++i){a[i]=0;b[i]=B::MAX;}
    if(!fixture(a,b)||!fixture(b,b))return false;
    for(unsigned bit=0;bit<64*N;++bit){
        for(unsigned i=0;i<N;++i){a[i]=0;b[i]=0;}
        a[bit/64]=1ULL<<(bit%64);b[bit/64]=a[bit/64];
        if(!fixture(a,b))return false;
    }
    U64 seed=0x8b12c0ffee123457ULL^N;
    for(unsigned k=0;k<1024;++k){
        for(unsigned i=0;i<N;++i){a[i]=step(seed);b[i]=step(seed);}
        if(!fixture(a,b))return false;
    }
    return true;
}
int main(){
    BYTE bytes[8]{};B::TX64(0x0123456789abcdefULL,bytes);
    constexpr BYTE witness[8]{0xef,0xcd,0xab,0x89,0x67,0x45,0x23,0x01};
    for(unsigned i=0;i<8;++i)if(bytes[i]!=witness[i])return 1;
    if(B::RX64(witness)!=0x0123456789abcdefULL)return 2;
    return width<1>()&&width<2>()&&width<3>()&&width<4>()&&
           width<5>()&&width<6>()&&width<7>()&&width<8>()&&
           width<9>()&&width<10>()&&width<11>()&&width<12>()&&
           width<13>()&&width<14>()&&width<15>()&&width<16>()?0:3;
}
