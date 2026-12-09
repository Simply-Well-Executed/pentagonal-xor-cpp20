// SPDX-License-Identifier: 0BSD
#include "../octadi/G_SHARP.hpp"
namespace G=SWE::OCTADI::G_SHARP;
using G::STATE;
int main(){
    unsigned accepted=0,rejected=0;
    for(int a=0;a<256;++a)for(int b=0;b<256;++b){
        // Independent test oracle: arithmetic sum, not the CHEEK implementation.
        const bool expected=a+b==255;
        const auto r=G::INSPECT(a,b);
        if(G::CHECK_CHEEK(a,b)!=expected||G::QUALIFY(a,b)!=expected||
           r.state!=(expected?STATE::EXACT:STATE::CONTRADICTED)||
           r.top_match!=expected||r.bottom_match!=expected||
           r.bridge_match!=expected||r.cheek_match!=expected)return 1;
        if(expected)++accepted;else ++rejected;
    }
    if(accepted!=256||rejected!=65280)return 2;
    for(int a=0;a<256;++a){
        const int b=255-a;
        if(!G::QUALIFY(b,a))return 3;
        for(unsigned bit=0;bit<8;++bit)
            if(G::QUALIFY(a,b^(1<<bit)))return 4;
    }
    constexpr int invalid[]{-2147483647-1,-256,-1,256,257,2147483647};
    for(int x:invalid)for(int y=0;y<256;++y)
        if(G::INSPECT(x,y).state!=STATE::INVALID||
           G::INSPECT(y,x).state!=STATE::INVALID)return 5;
    if(!G::INTEGRITY()||G::OBSERVE(93,162)!=STATE::EXACT||!G::INTEGRITY())return 6;
    if(G::OBSERVE(-1,0)!=STATE::INVALID||!G::INTEGRITY())return 7;
    if(G::OBSERVE(219,32)!=STATE::CONTRADICTED||G::INTEGRITY()||
       G::TOP||G::BOTTOM||G::BRIDGE||G::CHEEK)return 8;
    if(G::OBSERVE(219,36)!=STATE::EXACT||G::INTEGRITY())return 9;
    if(!SWE::OCTADI::canary())return 10;
    return 0;
}
