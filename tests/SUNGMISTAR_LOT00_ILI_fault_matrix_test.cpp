// SPDX-License-Identifier: 0BSD
#include "../shared/SUNGMISTAR.hpp"
// LOT00-IłI-004: frozen corpus, exhaustive single-byte substitution,
// truncation and overlapping-output rejection. Native NOT_TESTED.
// No normalization, case folding, or change to prior trial IDs.
namespace {
namespace S=PRINTEXAS::SUNGMISTAR;
namespace P=PRINTEXAS::BIPIDI_PIPI;
constexpr char8_t corpus[]=u8"I\u0142I  AI\u0142I  BI\u0142I  CI\u0142I  qI\u0142I  Q";
constexpr unsigned N=35;
static_assert(sizeof(corpus)==N+1);
constexpr bool trial() {
    char source[N]{}, observed[N]{}, folded[N]{}, restored[N]{};
    for(unsigned i=0;i<N;++i) source[i]=observed[i]=static_cast<char>(corpus[i]);
    if(!S::inspect(source,observed,N,folded,restored,N).exact) return false;
    unsigned rejected=0;
    for(unsigned i=0;i<N;++i) {
        for(unsigned v=0;v<256;++v) {
            if(v==static_cast<unsigned char>(source[i])) continue;
            observed[i]=static_cast<char>(v);
            if(P::inspect(source,N,observed,N).status!=P::STATUS::CONTRADICTED||
               S::inspect(source,observed,N,folded,restored,N).exact) return false;
            ++rejected;
        }
        observed[i]=source[i];
    }
    if(rejected!=8925) return false;
    for(unsigned n=1;n<N;++n) {
        if(P::inspect(source,N,observed,n).status!=P::STATUS::CONTRADICTED||
           S::inspect(source,observed,N,folded,restored,n).exact) return false;
    }
    if(P::inspect(source,N,observed,0).status!=P::STATUS::HOLD) return false;
    char arena[2*N]{};
    for(unsigned i=0;i<2*N;++i) arena[i]='Z';
    for(unsigned offset=0;offset<N;++offset) {
        if(S::inspect(source,observed,N,arena,arena+offset,N).exact) return false;
        for(unsigned i=0;i<2*N;++i) if(arena[i]!='Z') return false;
    }
    // Adjacent but disjoint ranges must be accepted.
    if(!S::inspect(source,observed,N,arena,arena+N,N).exact) return false;
    for(unsigned i=0;i<N;++i) {
        if(arena[N+i]!=source[i]||static_cast<unsigned char>(source[i])!=corpus[i]||
           observed[i]!=source[i]) return false;
    }
    return true;
}
}
int main(){return trial()?0:1;}
