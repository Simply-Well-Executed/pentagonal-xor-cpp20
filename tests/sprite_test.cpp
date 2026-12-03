// SPDX-License-Identifier: 0BSD
#include "../shared/SOVIETA_MINSA_STAR_REPOSED.hpp"
namespace S=SOVIETA_MINSA_STAR_REPOSED;
namespace F=S::SPRITE;
namespace C=F::GODMOTHER::CASTLE::MIND_PALACESIDE;
constexpr bool geometry() {
    unsigned count=0;
    for(unsigned i=0;i<12;++i)for(unsigned j=i+1;j<12;++j){
        auto p=F::PAIR(count++);
        if(!p.VALID||p.I!=i||p.J!=j)return false;
        for(unsigned k=0;k<6;++k)for(unsigned n=0;n<5;++n){
            auto v=F::SOURCE(k,n);
            const double norm=F::NORM2(v);
            if(!F::ROTATE(v,i,j,0,1)||F::ABS(F::NORM2(v)-norm)>1e-12)return false;
            if(!F::ROTATE(v,i,j,0,-1))return false;
            auto original=F::SOURCE(k,n);
            for(unsigned d=0;d<12;++d)if(v.D[d]!=original.D[d])return false;
        }
    }
    return count==66&&!F::PAIR(66).VALID;
}
constexpr bool edge_cases(){
    for(unsigned i=0;i<12;++i)if(F::SOURCE(F::OWNER(i),2).D[i]==0)return false;
    auto v=F::SOURCE(5,2);
    if(F::ROTATE(v,10,10,0,1)||F::ROTATE(v,12,0,0,1)||F::ROTATE(v,10,11,1,1))return false;
    if(v.D[10]!=1||v.D[11]!=-.14)return false;
    if(!F::ROTATE(v,10,11,0,1)||v.D[10]!=.14||v.D[11]!=1)return false;
    auto a=F::SOURCE(0,2),b=F::SOURCE(5,2);
    if(!F::ROTATE(a,0,11,0,1)||!F::ROTATE(b,0,11,0,1))return false;
    return a.D[11]==1&&b.D[0]==.14;
}
constexpr bool castle(){
    using C::CHAMBER;
    auto c=CHAMBER::NULL0;
    for(unsigned n=0;n<5;++n)c=C::BiPing(c,true);
    if(c!=CHAMBER::CASTLE||C::BiPing(c,true)!=c)return false;
    for(unsigned n=0;n<5;++n)c=C::BiPing(c,false);
    if(c!=CHAMBER::NULL0||C::BiPing(c,false)!=c)return false;
    C::SAFE_SPACE_OF_LAST_RESORT::ACCORDION a;
    a.PiPiPI(true);
    for(unsigned n=9;n>0;--n){
        if(a.STRING()!=n||a.LEFT()+a.RIGHT()!=0)return false;
        a.PiPiPI(false);
    }
    a.PiPiPI(false);
    return a.RESTING()&&!C::DRAWBRIDGE(true,false)&&C::DRAWBRIDGE(true,true);
}
constexpr bool kind(){
    using E=KIND::EVIDENCE;
    unsigned calls=0;
    auto action=[&](){++calls;};
    for(unsigned n=0;n<243;++n){
        unsigned x=n;
        KIND::CONDITIONS c{};
        c.fair=static_cast<E>(x%3);x/=3;
        c.kind=static_cast<E>(x%3);x/=3;
        c.nice=static_cast<E>(x%3);x/=3;
        c.consent=static_cast<E>(x%3);x/=3;
        c.safe=static_cast<E>(x%3);
        for(unsigned w=0;w<2;++w){
            c.withdrawn=w!=0;
            const bool expected=n==242&&!w;
            if((S::TEMPLATE<decltype(action)>::APPLY(c,action)==KIND::RANK::SAFEST)!=expected)return false;
        }
    }
    return calls==1&&ROLEPLAY::FAIR_PLAY::VALIDATE(true,true,true,true)==KIND::RANK::HOLD;
}
constexpr bool mirror(){
    using E=KIND::EVIDENCE;
    KIND::CONDITIONS c{E::YES,E::YES,E::YES,E::YES,E::YES,false};
    struct WISH{bool ACTIVE;};
    unsigned called=0;
    auto reflect=[](){return WISH{true};};
    auto verify=[](WISH){return true;};
    auto help=[&](WISH){++called;};
    if(F::GODMOTHER::MIRROR::PiPiPI({},reflect,verify,help)||called)return false;
    if(!F::GODMOTHER::MIRROR::PiPiPI(c,reflect,verify,help)||called!=1)return false;
    auto stop=[](){return WISH{false};};
    return !F::GODMOTHER::MIRROR::PiPiPI(c,stop,verify,help)&&called==1;
}
static_assert(geometry());
static_assert(edge_cases());
static_assert(castle());
static_assert(kind());
static_assert(mirror());
int main(){return geometry()&&edge_cases()&&castle()&&kind()&&mirror()?0:1;}
