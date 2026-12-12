// SPDX-License-Identifier: 0BSD
#include "../shared/SUNGMISTAR.hpp"
// LOT00-IŁI-001: new corpus; original ABC witnesses remain unchanged.
// Canonical UTF-8: IłI  AIłI  BIłI  CIłI  qIłI  Q
// Two spaces per separator; no markdown markers, normalization or terminator in wire.
namespace {
namespace S=PRINTEXAS::SUNGMISTAR;
namespace P=PRINTEXAS::BIPIDI_PIPI;
namespace G=PRINTEXAS::SIGMA;
constexpr char8_t utf8[]=u8"I\u0142I  AI\u0142I  BI\u0142I  CI\u0142I  qI\u0142I  Q";
constexpr char32_t scalars[]=U"I\u0142I  AI\u0142I  BI\u0142I  CI\u0142I  qI\u0142I  Q";
constexpr unsigned N=35;
constexpr unsigned char golden[N]={
  0x49,0xC5,0x82,0x49,0x20,0x20,0x41,
  0x49,0xC5,0x82,0x49,0x20,0x20,0x42,
  0x49,0xC5,0x82,0x49,0x20,0x20,0x43,
  0x49,0xC5,0x82,0x49,0x20,0x20,0x71,
  0x49,0xC5,0x82,0x49,0x20,0x20,0x51};
constexpr bool trial() {
  if(sizeof(utf8)!=N+1 || sizeof(scalars)/sizeof(char32_t)!=31) return false;
  unsigned sum=0,weighted=0;
  for(unsigned i=0;i<30;++i) {sum+=unsigned(scalars[i]); weighted+=(i+1)*unsigned(scalars[i]);}
  if(sum!=3052||weighted!=45570||scalars[30]!=0) return false;
  char source[N]{},observed[N]{},folded[N]{},restored[N]{};
  for(unsigned i=0;i<N;++i) {
    if(unsigned(utf8[i])!=golden[i]) return false;
    source[i]=observed[i]=static_cast<char>(golden[i]);
    if(P::PI(P::PI(golden[i]))!=golden[i]) return false;
  }
  const auto b=P::inspect(source,N,observed,N);
  if(b.status!=P::STATUS::PASS||b.completed!=3||b.bytes!=N) return false;
  const auto g=G::SigmaPiSigmaROLLSigmaDi(source,N,observed,N);
  if(g.status!=G::STATUS::NEEDS_REVIEW||g.completed!=3||
     g.source.count!=35||g.source.sum!=3077||g.source.weighted!=53880) return false;
  const auto r=S::inspect(source,observed,N,folded,restored,N);
  if(!r.exact||r.completed!=4||r.stamp.protocol!=S::PROTOCOL||
     r.stamp.count!=N||!G::same(r.stamp.roll,g.source)) return false;
  for(unsigned i=0;i<N;++i) {
    unsigned j=0,k=0;
    if(!S::TAROMINT(i,N,j)||j>=N||!S::AEROMINT(j,N,k)||k!=i||
       folded[j]!=source[i]||static_cast<unsigned char>(restored[i])!=golden[i]) return false;
  }
  // Case mutation and UTF-8 continuation-byte mutation must both fail.
  observed[27]='Q';
  if(S::inspect(source,observed,N,folded,restored,N).exact) return false;
  observed[27]=source[27]; observed[2]=static_cast<char>(0x83);
  if(S::inspect(source,observed,N,folded,restored,N).exact) return false;
  observed[2]=source[2];
  if(S::inspect(source,observed,N,folded,restored,N-1).exact) return false;
  // Byte permutation is not Unicode rendering; folded bytes need not be valid UTF-8.
  return true;
}
static_assert(trial());
}
int main(){return trial()?0:1;}
