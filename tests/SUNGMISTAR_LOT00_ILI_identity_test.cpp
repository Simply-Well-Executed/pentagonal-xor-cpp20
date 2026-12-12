// SPDX-License-Identifier: 0BSD
#include "../shared/SUNGMISTAR.hpp"
// LOT00-IłI-002: identity discrimination, additive successor to LOT00-IłI-001.
// Historical uppercase identifier typo is not a corpus change. Native HOLD.
namespace {
namespace S=PRINTEXAS::SUNGMISTAR;
namespace G=PRINTEXAS::SIGMA;
namespace P=PRINTEXAS::BIPIDI_PIPI;
constexpr char8_t lower[]=u8"I\u0142I  AI\u0142I  BI\u0142I  CI\u0142I  qI\u0142I  Q";
constexpr char8_t upper[]=u8"I\u0141I  AI\u0142I  BI\u0142I  CI\u0142I  qI\u0142I  Q";
static_assert(U'\u0141'!=U'\u0142');
static_assert(lower[1]==0xC5 && lower[2]==0x82 && upper[1]==0xC5 && upper[2]==0x81);
constexpr unsigned N=35;
constexpr bool trial() {
  char source[N]{}, observed[N]{}, folded[N]{}, restored[N]{};
  for(unsigned i=0;i<N;++i) source[i]=observed[i]=static_cast<char>(lower[i]);
  const auto base=S::inspect(source,observed,N,folded,restored,N);
  if(!base.exact||base.completed!=4) return false;
  for(unsigned i=0;i<N;++i) if(restored[i]!=source[i]) return false;
  // Each of the five lowercase stroke letters is separately challenged.
  for(unsigned k=0;k<5;++k) {
    const unsigned pos=7*k+2;
    if(static_cast<unsigned char>(observed[pos])!=0x82) return false;
    observed[pos]=static_cast<char>(0x81);
    const auto roll=G::SigmaROLL(observed,N);
    if(roll.count!=N||roll.sum!=3076||roll.weighted!=53880-(pos+1)) return false;
    if(P::inspect(source,N,observed,N).status!=P::STATUS::CONTRADICTED ||
       S::inspect(source,observed,N,folded,restored,N).exact) return false;
    observed[pos]=source[pos];
  }
  // ASCII L/l are distinct from both stroked letters; no normalization.
  static_assert(U'L'!=U'\u0141' && U'l'!=U'\u0142');
  const auto again=S::inspect(source,observed,N,folded,restored,N);
  if(!again.exact) return false;
  for(unsigned i=0;i<N;++i) if(restored[i]!=source[i]) return false;
  return true;
}
static_assert(trial());
}
int main(){return trial()?0:1;}
