// SPDX-License-Identifier: 0BSD
#include "../shared/PRINTEXAS/PRINTEXAS_PFX_COREAO_WIRE.hpp"
#include "../shared/PRINTEXAS/PRINTEXAS_PFX_YORKiNG_WIRE.hpp"
#include <cstdio>
namespace X=PRINTEXAS::PFX::COREAO_WIRE;
namespace W=PRINTEXAS::PFX::YORKiNG_WIRE;
namespace F=X::F;
namespace K=W::K;
using S=F::STATUS;
static F::BYTES prior{},target{},a{},b{};
static F::FRAME xf{};
static K::RECORD yf{};
static X::RECORD xw{};
static W::RECORD yw{};
constexpr unsigned lengths[]{1,2,3,7,8,9,99,256,1024,8192};
constexpr unsigned cases=6;
// Synthetic corpus R01: fixed formulas, no PRNG or external files.
// All pairs share equal lengths and identical reference bytes.
void corpus(unsigned n,unsigned pattern){
    prior={};target={};prior.length=target.length=n;
    for(unsigned i=0;i<n;++i){
        const auto v=static_cast<unsigned char>((37u*i+11u)&255u);
        prior.data[i]=pattern==0?0:v;
        target.data[i]=prior.data[i];
        switch(pattern){
        case 0: break;
        case 1: break;
        case 2: if(i==n/2)target.data[i]^=1;break;
        case 3: if(i%16==0)target.data[i]^=0x5a;break;
        case 4: target.data[i]^=0xff;break;
        case 5: target.data[i]=static_cast<unsigned char>((13u*i+97u)&255u);break;
        }
    }
}
bool equal(const F::BYTES& p,const F::BYTES& q){
    if(p.length!=q.length)return false;
    for(unsigned i=0;i<p.length;++i)if(p.data[i]!=q.data[i])return false;
    return true;
}
void digest(const F::H::Digest& d){
    for(unsigned i=0;i<32;++i)std::printf("%02x",static_cast<unsigned>(d.bytes[i]));
}
int main(){
    unsigned count=0,xwins=0,ywins=0,ties=0;
    F::U xtotal=0,ytotal=0;
    for(unsigned n:lengths)for(unsigned p=0;p<cases;++p){
        corpus(n,p);
        F::TAG t{},ref{};
        if(!F::identify(1,2,F::KIND::P,target,t)||
           !F::identify(1,1,F::KIND::P,prior,ref))return 1;
        if(F::encode(t,target,ref,&prior,{},nullptr,xf)!=S::VERIFIED||
           K::encode(t,target,ref,prior,yf)!=S::VERIFIED)return 2;
        xw=X::encode(xf);yw=W::encode(yf);
        if(!xw.valid||!yw.valid)return 3;
        if(X::recover(xw,t,ref,{},&prior,nullptr,a)!=S::VERIFIED||
           W::recover(yw,t,ref,yf.coreao,&prior,b)!=S::VERIFIED)return 4;
        if(!equal(a,target)||!equal(b,target)||!equal(a,b))return 5;
        unsigned xn=0,yn=0;
        for(unsigned i=0;i<n;++i){
            if(xf.residual.data[i])++xn;
            if(yf.folded.data[i])++yn;
        }
        const unsigned bitmap=(n+7)/8;
        const unsigned xp=bitmap+xn<n?bitmap+xn:n;
        const unsigned yp=bitmap+yn<n?bitmap+yn:n;
        if(xw.size!=X::HEADER+xp+32||yw.size!=W::HEADER+yp+32)return 6;
        // Record exact wire counts and input identities, not floating ratios.
        std::printf("YORKING_R01|n=%u|pattern=%u|ref=",n,p);digest(ref.digest);
        std::printf("|target=");digest(t.digest);
        std::printf("|xor_nonzero=%u|yor_nonzero=%u|xor_wire=%u|yor_wire=%u\n",xn,yn,xw.size,yw.size);
        ++count;xtotal+=xw.size;ytotal+=yw.size;
        if(xw.size<yw.size)++xwins;
        else if(yw.size<xw.size)++ywins;
        else ++ties;
    }
    if(count!=60||xwins+ywins+ties!=count)return 7;
    std::printf("YORKING_R01|cases=%u|xor_wins=%u|yor_wins=%u|ties=%u|xor_total=%llu|yor_total=%llu\n",
        count,xwins,ywins,ties,static_cast<unsigned long long>(xtotal),static_cast<unsigned long long>(ytotal));
    return 0;
}
// Measurement only: no performance timing, no B/I equivalence claim.
// stdio is a test receipt boundary; no standard library in codec headers.
