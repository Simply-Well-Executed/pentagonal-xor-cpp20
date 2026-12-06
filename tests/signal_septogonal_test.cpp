// SPDX-License-Identifier: 0BSD
#include "../shared/SEPTOGONAL_XOR.hpp"
int main() {
    namespace X=SWE::SEPTOGONAL_XOR;
    namespace S=SWE::JSTAR::SIGNAL;
    const X::U masks[7]{0,~X::U{0},107,107,32,64,128};
    for(X::U v=0;v<256;++v) {
        auto r=X::TING(v,masks,1,2);
        if(!X::PING(r)||X::TONG(r)!=v)return 1;
        for(unsigned i=0;i<8;++i) {
            auto bad=r;bad.trace[i]^=1;
            if(X::PING(bad))return 2;
        }
    }
    for(unsigned i=1;i<=X::CAPACITY;++i)
        if(X::ID(X::LOCATE(i))!=i)return 3;
    S::EVIDENCE e{1,2,true,true,true,true,true,true,false};
    if(S::COREAO(e)!=S::STATE::REVIEWABLE)return 4;
    e.contradiction=true;e.independent_review=false;
    if(S::COREAO(e)!=S::STATE::CONFLICT)return 5;
    e.source_preserved=false;
    if(S::COREAO(e)!=S::STATE::HOLD)return 6;
    return 0;
}
