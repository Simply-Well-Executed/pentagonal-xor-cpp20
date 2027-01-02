// SPDX-License-Identifier: 0BSD
#include "../shared/PRINTEXAS/PRINTEXAS_PFX_YORKiNG.hpp"
namespace K=PRINTEXAS::PFX::YORKiNG;
namespace F=K::F;
namespace Y=K::Y;
using S=K::STATUS;
static F::BYTES a{},m{},back{},wrong{};
static K::RECORD record{},bad{};
int main(){
    // Every nonempty supported length, both directions of the triple fold.
    for(unsigned n=1;n<=F::CAPACITY;++n){
        for(unsigned i=0;i<n;++i){
            const unsigned j=K::coordinate(n,i,false);
            const unsigned k=K::coordinate(n,i,true);
            if(j>=n||k>=n||K::coordinate(n,j,true)!=i||
               K::coordinate(n,k,false)!=i)return 1;
            const unsigned x=Y::fold(n,i);
            if(x>=n||Y::unfold(n,x)!=i)return 2;
        }
    }
    if(K::coordinate(0,0,false)!=F::CAPACITY||
       K::coordinate(F::CAPACITY+1,0,true)!=F::CAPACITY||
       K::coordinate(7,7,false)!=F::CAPACITY)return 3;
    constexpr unsigned sizes[]{1,2,3,4,5,7,8,9,10,31,32,33,98,99,100,8191,8192};
    for(unsigned n:sizes){
        a={};m={};a.length=m.length=n;
        for(unsigned i=0;i<n;++i){
            a.data[i]=static_cast<unsigned char>((i*37u+11u)&255u);
            m.data[i]=static_cast<unsigned char>((i*19u+7u)&255u);
        }
        constexpr F::KIND kinds[]{F::KIND::I,F::KIND::P,F::KIND::B};
        for(auto kind:kinds) {
            F::TAG t{},mt{};
            if(!F::identify(17,2,kind,a,t)||!F::identify(17,1,kind,m,mt))return 4;
            if(K::encode(t,a,mt,m,record)!=S::VERIFIED)return 5;
            const auto anchor=record.coreao;
            if(K::recover(record,t,mt,anchor,&m,back)!=S::VERIFIED||
               back.length!=n)return 6;
            for(unsigned i=0;i<n;++i)if(back.data[i]!=a.data[i])return 7;
            // All failures must preserve the previously verified output.
            if(K::recover(record,t,mt,anchor,nullptr,back)!=S::HOLD)return 8;
            wrong=m;wrong.data[n-1]^=1;
            if(K::recover(record,t,mt,anchor,&wrong,back)!=S::CONFLICT)return 9;
            bad=record;bad.terminal^=1;
            if(K::recover(bad,t,mt,anchor,&m,back)!=S::CONFLICT)return 10;
            bad=record;bad.folded.data[n-1]^=1;
            if(!K::seal(bad,bad.coreao))return 11;
            if(K::recover(bad,t,mt,anchor,&m,back)!=S::CONFLICT)return 12;
            // Even a resealed record cannot match the independent target.
            if(K::recover(bad,t,mt,bad.coreao,&m,back)!=S::CONFLICT)return 13;
            bad=record;bad.protocol=2;
            if(K::recover(bad,t,mt,anchor,&m,back)!=S::INVALID)return 14;
            auto wrong_tag=t;++wrong_tag.revision;
            if(K::recover(record,wrong_tag,mt,anchor,&m,back)!=S::CONFLICT)return 15;
            if(back.length!=n)return 16;
            for(unsigned i=0;i<n;++i)if(back.data[i]!=a.data[i])return 17;
        }
    }
    if(K::recovery_admission(record)!=S::HOLD)return 18;
    return 0;
}
