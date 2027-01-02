/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#if !defined(_MSC_VER) || defined(__clang__) || !defined(_WIN32) || \
 (!defined(_M_IX86) && !defined(_M_X64)) || !defined(_MSVC_LANG) || _MSVC_LANG < 202002L
#error Native Windows MSVC C++20 required
#endif
#include "../shared/BIOFIZZ/BIOFIZZ_QUASTAR_TONAR_PROMIBARB_R02.hpp"
namespace {
namespace M=SWE::BIOFIZZ::QUASTAR_TONAR_PROMIBARB_R02;
using W=M::W;using U=M::U;
static_assert(sizeof(W)==8&&sizeof(U)==8);
constexpr U MAX=~0ULL;
constexpr char label[]="PROMIBARB";
constexpr bool flags() noexcept {
 if(sizeof(M::SPECTRAL_NAME)!=sizeof(label))return false;
 for(U i=0ULL;i<sizeof(label);++i)if(M::SPECTRAL_NAME[i]!=label[i])return false;
 return M::RELEASE_HOLD&&!M::NATIVE_QUALIFIED&&!M::INDEPENDENT_PENCE&&
 !M::PHYSICAL_RF_VERIFIED&&!M::ETHERNET_FCS_IMPLEMENTED;
}
static_assert(flags());
constexpr bool same_power(M::Power a,M::Power b) noexcept {
 return a.pw==b.pw&&a.source==b.source;
}
constexpr bool same_input(const M::PromibarbInput& a,const M::PromibarbInput& b) noexcept {
 return a.cycle==b.cycle&&a.protocol==b.protocol&&a.plane==b.plane&&a.band==b.band&&
 same_power(a.signal,b.signal)&&same_power(a.carrier,b.carrier)&&
 same_power(a.noise,b.noise)&&same_power(a.interference,b.interference)&&
 a.disjoint_signal_carrier==b.disjoint_signal_carrier&&
 a.threshold.n==b.threshold.n&&a.threshold.d==b.threshold.d;
}
constexpr bool same_witness(const M::Promibarb& a,const M::Promibarb& b) noexcept {
 return same_input(a.source,b.source)&&a.ratio.n==b.ratio.n&&a.ratio.d==b.ratio.d&&
 a.ratio_available==b.ratio_available&&a.above==b.above;
}
// Fixed semantic witnesses, not an exhaustive arithmetic lattice.
// Raw base pairs and expected states are literal, independent of prominence().
struct Case {W s,c,n,i,tn,td,rn,rd;bool disjoint,available,above;};
constexpr Case cases[7]={
 {7LL,5LL,3LL,1LL,5LL,2LL,12LL,4LL,true,true,true},
 {7LL,5LL,3LL,1LL,6LL,2LL,12LL,4LL,true,true,false},
 {7LL,5LL,3LL,1LL,7LL,2LL,12LL,4LL,true,true,false},
 {0LL,0LL,3LL,1LL,5LL,2LL,0LL,4LL,true,true,false},
 {7LL,5LL,3LL,1LL,5LL,2LL,0LL,0LL,false,false,false},
 {7LL,5LL,0LL,0LL,5LL,2LL,0LL,0LL,true,false,false},
 {7LL,5LL,0LL,0LL,5LL,2LL,0LL,0LL,false,false,false}
};
constexpr void relabel(M::PromibarbInput& x,U k) noexcept {
 if(k==1ULL){
  x.cycle=MAX;x.protocol=MAX;x.plane=MAX;x.band=MAX;
  x.signal.source=MAX-3ULL;x.carrier.source=MAX-2ULL;
  x.noise.source=MAX-1ULL;x.interference.source=MAX;
 }else if(k==2ULL){
  x.cycle=x.signal.source;x.protocol=x.carrier.source;
  x.plane=x.noise.source;x.band=x.interference.source;
 }else if(k==3ULL){
  x.signal.source=24ULL;x.carrier.source=23ULL;
  x.noise.source=22ULL;x.interference.source=21ULL;
 }
}
constexpr M::PromibarbInput input(U index,W scale,W threshold_scale,U ids) noexcept {
 const auto c=cases[index];
 M::PromibarbInput x{11ULL,12ULL,13ULL,14ULL,
  {c.s*scale,21ULL},{c.c*scale,22ULL},{c.n*scale,23ULL},{c.i*scale,24ULL},
  c.disjoint,{c.tn*threshold_scale,c.td*threshold_scale}};
 relabel(x,ids);return x;
}
constexpr M::Promibarb expected(const M::PromibarbInput& x,U index,W scale) noexcept {
 const auto c=cases[index];
 return {x,{c.rn*scale,c.rd*scale},c.available,c.above};
}
constexpr M::Promibarb seed(U k) noexcept {
 if(k==0ULL)return {};
 auto x=expected(input(0ULL,1LL,1LL,0ULL),0ULL,1LL);
 if(k==2ULL){
  x.source.cycle=0ULL;x.source.signal.pw=-1LL;
  x.source.threshold={0LL,-1LL};x.ratio={-7LL,0LL};
  x.ratio_available=false;x.above=true;
 }
 return x;
}
constexpr bool accepted(U index,W scale,W ts,U ids,U s) noexcept {
 const auto x=input(index,scale,ts,ids);const auto original=x;
 auto out=seed(s);const auto want=expected(x,index,scale);
 return M::prominence(x,out)&&same_input(x,original)&&same_witness(out,want);
}
bool semantic_matrix() noexcept {
 U count=0ULL,available=0ULL,above=0ULL;
 for(U i=0ULL;i<7ULL;++i)for(W scale=1LL;scale<=3LL;++scale)
 for(W ts=1LL;ts<=3LL;++ts)for(U ids=0ULL;ids<4ULL;++ids)for(U s=0ULL;s<3ULL;++s){
  if(!accepted(i,scale,ts,ids,s))return false;
  ++count;if(cases[i].available)++available;if(cases[i].above)++above;
 }
 return count==756ULL&&available==432ULL&&above==108ULL;
}
constexpr void invalidate(M::PromibarbInput& x,U k) noexcept {
 U* const meta[4]={&x.cycle,&x.protocol,&x.plane,&x.band};
 U* const power[4]={&x.signal.source,&x.carrier.source,&x.noise.source,&x.interference.source};
 constexpr U pairs[6][2]={{0ULL,1ULL},{0ULL,2ULL},{0ULL,3ULL},{1ULL,2ULL},{1ULL,3ULL},{2ULL,3ULL}};
 if(k<4ULL)*meta[k]=0ULL;
 else if(k<8ULL)*power[k-4ULL]=0ULL;
 else {const U i=k-8ULL;*power[pairs[i][1]]=*power[pairs[i][0]];}
}
bool rejected() noexcept {
 U count=0ULL;
 for(U i=0ULL;i<7ULL;++i)for(U ids=0ULL;ids<4ULL;++ids)
 for(U k=0ULL;k<14ULL;++k)for(U s=0ULL;s<3ULL;++s){
  auto x=input(i,1LL,1LL,ids);invalidate(x,k);
  const auto original=x;const auto prior=seed(s);auto out=prior;
  if(M::prominence(x,out)||!same_input(x,original)||!same_witness(out,prior))return false;
  ++count;
 }
 return count==1176ULL;
}
// One continuously reused witness: a structural rejection retains history;
// a later valid unavailable observation replaces it, including stale above.
bool transitions() noexcept {
 constexpr U order[7]={0ULL,4ULL,3ULL,5ULL,1ULL,6ULL,2ULL};
 auto out=seed(2ULL);
 for(U i:order){
  auto x=input(i,2LL,3LL,2ULL);const auto original=x;
  if(!M::prominence(x,out)||!same_input(x,original)||!same_witness(out,expected(x,i,2LL)))return false;
  invalidate(x,8ULL);const auto invalid=x;const auto prior=out;
  if(M::prominence(x,out)||!same_input(x,invalid)||!same_witness(out,prior))return false;
 }
 return true;
}
}
int main(){
 if(!flags())return 1;
 if(!semantic_matrix())return 2;
 if(!rejected())return 3;
 if(!transitions())return 4;
 return flags()?0:5;
}
