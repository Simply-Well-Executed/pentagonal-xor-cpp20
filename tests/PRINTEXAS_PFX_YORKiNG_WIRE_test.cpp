// SPDX-License-Identifier: 0BSD
#include "../shared/PRINTEXAS/PRINTEXAS_PFX_YORKiNG_WIRE.hpp"
namespace W=PRINTEXAS::PFX::YORKiNG_WIRE;
namespace K=W::K;
namespace F=W::F;
using S=W::STATUS;
static F::BYTES a{},m{},out{};
static K::RECORD r{},changed{};
static W::RECORD wire{},bad{};
int main(){
    // Two 9-byte cases: all-zero sparse residual and dense raw residual.
    for(unsigned mode=0;mode<2;++mode){
        a={};m={};a.length=m.length=9;
        for(unsigned i=0;i<9;++i)a.data[i]=mode?0x55:0;
        F::TAG target{},ref{};
        if(!F::identify(1,2,F::KIND::P,a,target)||
           !F::identify(1,1,F::KIND::P,m,ref))return 1;
        if(K::encode(target,a,ref,m,r)!=S::VERIFIED)return 2;
        wire=W::encode(r);
        if(!wire.valid||wire.size!=(mode?217u:210u))return 3;
        if(W::recover(wire,target,ref,r.coreao,&m,out)!=S::VERIFIED)return 4;
        for(unsigned i=0;i<9;++i)if(out.data[i]!=a.data[i])return 5;
        for(unsigned i=0;i<wire.size;++i)for(unsigned bit=0;bit<8;++bit){
            bad=wire;bad.bytes[i]^=static_cast<unsigned char>(1u<<bit);
            if(W::decode(bad).status==S::VERIFIED)return 6;
        }
        for(unsigned i=0;i<wire.size;++i){
            bad=wire;bad.size=i;
            if(W::decode(bad).status==S::VERIFIED)return 7;
        }
        bad=wire;bad.bytes[bad.size++]=0;
        if(W::decode(bad).status==S::VERIFIED)return 8;
        bad=wire;bad.bytes[W::HEADER+1]|=0x80;
        if(!mode&&W::decode(bad).status==S::VERIFIED)return 9;
        changed=r;changed.folded.data[0]^=1;
        if(!K::seal(changed,changed.coreao))return 10;
        bad=W::encode(changed);
        if(!bad.valid||W::decode(bad).status!=S::VERIFIED)return 11;
        if(W::recover(bad,target,ref,r.coreao,&m,out)!=S::CONFLICT)return 12;
        if(W::recover(bad,target,ref,changed.coreao,&m,out)!=S::CONFLICT)return 13;
        if(W::recover(wire,target,ref,r.coreao,nullptr,out)!=S::HOLD)return 14;
        if(out.length!=9)return 15;
        for(unsigned i=0;i<9;++i)if(out.data[i]!=a.data[i])return 16;
    }
    return W::recovery_admission(W::decode(wire))==S::HOLD?0:17;
}
