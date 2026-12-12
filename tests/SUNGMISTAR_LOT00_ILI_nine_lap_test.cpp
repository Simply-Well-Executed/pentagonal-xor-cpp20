// SPDX-License-Identifier: 0BSD
#include "../shared/SUNGMISTAR.hpp"
// LOT00-IłI-003: independent golden coordinate table, nine repeated laps,
// and deliberate noncryptographic SigmaROLL collision. Native NOT_TESTED.
// Original corpus unchanged; no case folding or normalization.
namespace {
namespace S=PRINTEXAS::SUNGMISTAR;
namespace G=PRINTEXAS::SIGMA;
namespace P=PRINTEXAS::BIPIDI_PIPI;
constexpr unsigned N=35;
constexpr char8_t corpus[]=u8"I\u0142I  AI\u0142I  BI\u0142I  CI\u0142I  qI\u0142I  Q";
constexpr unsigned destination[N]={1,33,17,25,9,29,13,5,21,0,3,19,11,27,7,23,31,15,34,2,18,10,26,6,22,30,14,4,20,28,12,32,16,8,24};
constexpr unsigned char golden_fold[N]={0x82,0x49,0x20,0x49,0x71,0x49,0x82,0x49,0x20,0x20,0x49,0x20,0x82,0x41,0x20,0x49,0x20,0x82,0x43,0x20,0x49,0xc5,0x49,0xc5,0x51,0x49,0xc5,0x42,0xc5,0x20,0x20,0x82,0x49,0xc5,0x20};
constexpr bool trial() {
    if(sizeof(corpus)!=N+1) return false;
    char source[N]{}, observed[N]{}, folded[N]{}, restored[N]{};
    bool seen[N]{};
    for(unsigned i=0;i<N;++i) {
        source[i]=observed[i]=static_cast<char>(corpus[i]);
        unsigned j=0,k=0;
        if(!S::TAROMINT(i,N,j)||j>=N||j!=destination[i]||seen[j]||
           !S::AEROMINT(j,N,k)||k!=i) return false;
        seen[j]=true;
    }
    for(unsigned lap=0;lap<9;++lap) {
        const auto receipt=S::inspect(source,observed,N,folded,restored,N);
        if(!receipt.exact||receipt.completed!=4||receipt.stamp.count!=N||
           receipt.stamp.protocol!=S::PROTOCOL||
           receipt.stamp.roll.count!=N||receipt.stamp.roll.sum!=3077||
           receipt.stamp.roll.weighted!=53880) return false;
        for(unsigned i=0;i<N;++i) {
            if(static_cast<unsigned char>(folded[i])!=golden_fold[i]||
               restored[i]!=source[i]||static_cast<unsigned char>(source[i])!=corpus[i]) return false;
            observed[i]=restored[i];
        }
    }
    // A,B,C -> B,@,D at equally spaced positions: +1,-2,+1.
    // Equal count, sum and weighted sum do not establish identity.
    observed[6]='B'; observed[13]='@'; observed[20]='D';
    if(!G::same(G::SigmaROLL(source,N),G::SigmaROLL(observed,N))) return false;
    if(P::inspect(source,N,observed,N).status!=P::STATUS::CONTRADICTED||
       G::SigmaPiSigmaROLLSigmaDi(source,N,observed,N).status!=G::STATUS::CONTRADICTED||
       S::inspect(source,observed,N,folded,restored,N).exact) return false;
    // Correct the observed copy, not the source. Original bytes remain authority.
    for(unsigned i=0;i<N;++i) observed[i]=source[i];
    return S::inspect(source,observed,N,folded,restored,N).exact;
}
static_assert(trial());
}
int main(){return trial()?0:1;}
