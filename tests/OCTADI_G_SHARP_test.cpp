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
    if(!G::QUALIFY(219,36)||G::QUALIFY(223,36)||(36|32)!=36)return 10;
    for(unsigned n=1;n<=64;++n){
        G::U64 mask=0;
        for(unsigned i=0;i<n;++i)mask=mask*2+1;
        const G::U64 cases[]{0,mask,mask/3,mask/2,1};
        for(auto x:cases){
            G::U64 y=0;
            if(!G::TRANSFORM(x,n,y)||y!=mask-x||!G::WORD(y,x,n))return 11;
            for(unsigned i=0;i<n;++i)if(G::WORD(x,y^(1ULL<<i),n))return 12;
        }
    }
    G::U64 sentinel=42;
    if(G::TRANSFORM(1,0,sentinel)||G::TRANSFORM(1,65,sentinel)||
       G::TRANSFORM(256,8,sentinel)||sentinel!=42)return 13;
    G::WIDE<2> source{{0x123456789abcdef0ULL,1}},out{},back{};
    if(!G::LADDERDI(source,65,out)||out.limb[0]!=0xedcba9876543210fULL||out.limb[1]!=0||
       !G::LADDERDI(out,65,back)||back.limb[0]!=source.limb[0]||back.limb[1]!=1)return 14;
    auto orientation=G::ORIENT(out,true);
    if(orientation.physical.limb[0]!=0||G::UNORIENT(orientation).limb[0]!=out.limb[0])return 15;
    G::WIDE<16> full{},wide{};
    if(!G::LADDERDI(full,1024,wide))return 16;
    for(auto v:wide.limb)if(v!=~0ULL)return 17;
    for(unsigned n=0;n<=255;++n)for(unsigned d=1;d<=255;++d){
        auto f=G::FOLD(n,d);auto r=G::UNFOLD(f);
        if(!r.valid||r.north!=n||r.south!=d||f.folded!=(n!=0&&d>=3*n))return 18;
    }
    if(G::UNFOLD({2,1,true,true}).valid||G::UNFOLD({1,3,false,true}).valid||
       G::FOLD(1,0).valid)return 19;
    auto ratio=G::UNFOLD(G::FOLD(1,~0ULL));
    if(!ratio.valid||ratio.north!=1||ratio.south!=~0ULL)return 20;
    G::KEY key{1,4094,7,9};G::SNAPSHOT<2> snap{};
    if(!snap.bind(key,source,65)||snap.bind(key,source,65)||!snap.verify(key,out))return 21;
    auto stale=key;++stale.generation;
    if(snap.verify(stale,out))return 22;
    auto tamper=out;tamper.limb[1]=2;
    if(snap.verify(key,tamper))return 23;
    G::BUDGET budget{100,20,2,4,120,100,128};
    G::WIDE<2> published{{42,42}};
    if(G::EXECUTE(key,source,65,G::ORIENT(tamper,true),budget,published)!=STATE::CONTRADICTED||
       published.limb[0]!=42||published.limb[1]!=42)return 24;
    if(G::EXECUTE(key,source,65,orientation,budget,published)!=STATE::EXACT||
       published.limb[0]!=out.limb[0]||published.limb[1]!=out.limb[1])return 25;
    budget.credits=0;
    if(G::EXECUTE(key,source,65,orientation,budget,published)!=STATE::INVALID)return 26;
    return 0;
}
