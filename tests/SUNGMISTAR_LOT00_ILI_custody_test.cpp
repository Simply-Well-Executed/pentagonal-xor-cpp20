// SPDX-License-Identifier: 0BSD
#include "../shared/SUNGMISTAR.hpp"
// LOT00-IłI-005: final pitstop, ordered byte custody and rejection atomicity.
// Frozen corpus; native NOT_TESTED. No physical publication or rendering claim.
namespace {
namespace S=PRINTEXAS::SUNGMISTAR;
namespace G=PRINTEXAS::SIGMA;
constexpr char8_t corpus[]=u8"I\u0142I  AI\u0142I  BI\u0142I  CI\u0142I  qI\u0142I  Q";
constexpr unsigned N=35;
static_assert(sizeof(corpus)==N+1);
constexpr bool trial() {
    char source[N]{}, observed[N]{}, fold[N+2]{}, back[N+2]{};
    for(unsigned i=0;i<N;++i) source[i]=observed[i]=static_cast<char>(corpus[i]);
    for(unsigned i=0;i<N+2;++i) fold[i]=back[i]='Z';
    // Every uppercase-stroke substitution must leave destination canaries intact.
    for(unsigned k=0;k<5;++k) {
        const unsigned pos=7*k+2;
        observed[pos]=static_cast<char>(0x81);
        const auto r=S::inspect(source,observed,N,fold+1,back+1,N);
        if(r.exact||r.completed!=0||r.stamp.protocol||r.stamp.count) return false;
        for(unsigned i=0;i<N+2;++i) if(fold[i]!='Z'||back[i]!='Z') return false;
        observed[pos]=source[pos];
    }
    for(unsigned cap=0;cap<N;++cap) {
        if(S::inspect(source,observed,N,fold+1,back+1,cap).exact) return false;
        for(unsigned i=0;i<N+2;++i) if(fold[i]!='Z'||back[i]!='Z') return false;
    }
    if(S::inspect(source,observed,N,nullptr,back+1,N).exact||
       S::inspect(source,observed,N,fold+1,nullptr,N).exact) return false;
    const auto good=S::inspect(source,observed,N,fold+1,back+1,N);
    if(!good.exact||good.completed!=4||good.stamp.protocol!=S::PROTOCOL||
       good.stamp.count!=N||good.stamp.roll.sum!=3077||good.stamp.roll.weighted!=53880) return false;
    if(fold[0]!='Z'||fold[N+1]!='Z'||back[0]!='Z'||back[N+1]!='Z') return false;
    for(unsigned i=0;i<N;++i) {
        if(back[i+1]!=source[i]||source[i]!=observed[i]||
           static_cast<unsigned char>(source[i])!=corpus[i]) return false;
    }
    return true;
}
}
int main(){return trial()?0:1;}
