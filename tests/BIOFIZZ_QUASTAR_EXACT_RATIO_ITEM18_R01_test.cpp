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
constexpr W P=1000000000000LL,T=1000000LL;
constexpr W HI=9223372036854775807LL,LO=-HI-1LL;
static_assert(sizeof(W)==8&&sizeof(U)==8&&W(-1LL)<W(0LL));
static_assert(P<=HI/2LL&&2LL*P<=HI/T);
static_assert(2LL*P*T==2000000000000000000LL);
constexpr bool flags() noexcept {
 return M::RELEASE_HOLD&&!M::NATIVE_QUALIFIED&&!M::INDEPENDENT_PENCE&&
 !M::PHYSICAL_RF_VERIFIED&&!M::ETHERNET_FCS_IMPLEMENTED&&!M::XP_SETTINGS_VERIFIED;
}
constexpr bool eq18_power(M::Power a,M::Power b) noexcept {
 return a.pw==b.pw&&a.source==b.source;
}
constexpr bool eq18_input(const M::PromibarbInput& a,const M::PromibarbInput& b) noexcept {
 return a.cycle==b.cycle&&a.protocol==b.protocol&&a.plane==b.plane&&a.band==b.band&&
 eq18_power(a.signal,b.signal)&&eq18_power(a.carrier,b.carrier)&&
 eq18_power(a.noise,b.noise)&&eq18_power(a.interference,b.interference)&&
 a.disjoint_signal_carrier==b.disjoint_signal_carrier&&
 a.threshold.n==b.threshold.n&&a.threshold.d==b.threshold.d;
}
constexpr bool eq18_witness(const M::Promibarb& a,const M::Promibarb& b) noexcept {
 return eq18_input(a.source,b.source)&&a.ratio.n==b.ratio.n&&a.ratio.d==b.ratio.d&&
 a.ratio_available==b.ratio_available&&a.above==b.above;
}
// Independent quotient/remainder oracle, only for nonnegative numerators
// and positive denominators. Reciprocation reverses ordering. Each new
// denominator is a strictly smaller positive remainder, so termination
// follows from Euclid. No products, negation of input, float or rounding.
constexpr W compare18(W n,W d,W a,W b) noexcept {
 if(n<0LL||a<0LL||d<=0LL||b<=0LL)return 2LL; // invalid oracle domain
 W sense=1LL;
 for(;;){
  const W q=n/d,v=a/b;
  if(q!=v)return q>v?sense:-sense;
  const W r=n%d,s=a%b;
  if(!r||!s){if(r==s)return 0LL;return r?sense:-sense;}
  n=d;d=r;a=b;b=s;sense=-sense;
 }
}
static_assert(compare18(0LL,1LL,1LL,1LL)==-1LL);
static_assert(compare18(3LL,2LL,6LL,4LL)==0LL);
static_assert(compare18(5LL,3LL,8LL,5LL)==1LL);
static_assert(compare18(1LL,0LL,1LL,1LL)==2LL);
constexpr M::PromibarbInput input(W s,W c,W n,W i,W a,W b,bool dis) noexcept {
 return {11ULL,12ULL,13ULL,14ULL,{s,21ULL},{c,22ULL},{n,23ULL},{i,24ULL},dis,{a,b}};
}
constexpr M::Promibarb seed(U k) noexcept {
 if(!k)return {};
 return {input(LO,HI,1LL,0LL,0LL,-1LL,false),{LO,HI},false,true};
}
struct Counts {U calls{},available{},unavailable{},above{},equal{},below{},zero{};};
// Only admitted-domain author fixtures reach this oracle.
bool accepted(const M::PromibarbInput& x,U k,Counts& count) noexcept {
 const auto original=x;auto out=seed(k);M::Promibarb want{};want.source=x;
 const W n=x.signal.pw+x.carrier.pw,d=x.noise.pw+x.interference.pw;
 ++count.calls;
 if(x.disjoint_signal_carrier&&d>0LL){
  const W cmp=compare18(n,d,x.threshold.n,x.threshold.d);
  if(cmp==2LL)return false;
  want.ratio={n,d};want.ratio_available=true;want.above=cmp>0LL;
  ++count.available;if(!n)++count.zero;
  if(cmp>0LL)++count.above;else if(!cmp)++count.equal;else ++count.below;
 }else ++count.unavailable;
 return M::prominence(x,out)&&eq18_input(x,original)&&eq18_witness(out,want);
}
bool lattice() noexcept {
 constexpr W p[]={0LL,1LL,2LL,P/2LL,P-1LL,P};
 constexpr W t[]={1LL,2LL,3LL,T-1LL,T};
 Counts count{};
 for(W s:p)for(W c:p)for(W n:p)for(W i:p)for(W a:t)for(W b:t)
 for(U dis=0ULL;dis<2ULL;++dis)for(U k=0ULL;k<2ULL;++k)
  if(!accepted(input(s,c,n,i,a,b,dis!=0ULL),k,count))return false;
 return count.calls==129600ULL&&count.available==63000ULL&&count.unavailable==66600ULL&&
 count.above==30052ULL&&count.equal==1146ULL&&count.below==31802ULL&&count.zero==1750ULL;
}
// Split exact sums without losing raw numerator/denominator. Inputs below
// are literal in [0,2P], so subtraction is bounded and each term <= P.
constexpr M::PromibarbInput sums(W n,W d,W a,W b) noexcept {
 const W s=n>P?P:n,noise=d>P?P:d;
 return input(s,n-s,noise,d-noise,a,b,true);
}
struct Edge {W n,d,a,b,delta;};
constexpr Edge edges[]={
 {1999997000000LL,1999998999999LL,999999LL,1000000LL,-1LL},
 {1999997000001LL,1999999000000LL,999999LL,1000000LL,0LL},
 {1999997000002LL,1999999000001LL,999999LL,1000000LL,1LL},
 {2LL*P,2LL*P,T,T,0LL},
 {2LL*P,1LL,1LL,T,1999999999999999999LL},
 {1LL,2LL*P,T,1LL,-1999999999999999999LL},
 {0LL,2LL*P,T,1LL,-2000000000000000000LL}
};
bool edges18() noexcept {
 Counts count{};
 for(const auto e:edges){
  // Each product in [0,2e18]; their signed difference in [-2e18,2e18].
  if(e.n*e.b-e.d*e.a!=e.delta)return false;
  const W cmp=compare18(e.n,e.d,e.a,e.b);
  if(cmp!=(e.delta>0LL?1LL:e.delta<0LL?-1LL:0LL))return false;
  for(U k=0ULL;k<2ULL;++k)if(!accepted(sums(e.n,e.d,e.a,e.b),k,count))return false;
 }
 return count.calls==14ULL&&count.available==14ULL&&!count.unavailable&&
 count.above==4ULL&&count.equal==4ULL&&count.below==6ULL&&count.zero==2ULL;
}
// Numeric mutation codes 0..15: four power fields x four invalid values;
// 16..25: two threshold fields x five invalid values. Never compute with them.
constexpr void bad_numeric(M::PromibarbInput& x,U k) noexcept {
 W* const p[]={&x.signal.pw,&x.carrier.pw,&x.noise.pw,&x.interference.pw};
 constexpr W pv[]={LO,-1LL,P+1LL,HI},tv[]={LO,-1LL,0LL,T+1LL,HI};
 if(k<16ULL)*p[k/4ULL]=pv[k%4ULL];
 else {const U j=k-16ULL;W* const t[]={&x.threshold.n,&x.threshold.d};*t[j/5ULL]=tv[j%5ULL];}
}
// Four missing metadata, four missing power sources, six unordered collisions.
constexpr void bad_provenance(M::PromibarbInput& x,U k) noexcept {
 U* const meta[]={&x.cycle,&x.protocol,&x.plane,&x.band};
 U* const p[]={&x.signal.source,&x.carrier.source,&x.noise.source,&x.interference.source};
 constexpr U pairs[6][2]={{0ULL,1ULL},{0ULL,2ULL},{0ULL,3ULL},{1ULL,2ULL},{1ULL,3ULL},{2ULL,3ULL}};
 if(k<4ULL)*meta[k]=0ULL;
 else if(k<8ULL)*p[k-4ULL]=0ULL;
 else {const U j=k-8ULL;*p[pairs[j][1]]=*p[pairs[j][0]];}
}
constexpr M::PromibarbInput base(U k) noexcept {
 if(k==0ULL)return input(P,P,P,P,T,T,true);
 if(k==1ULL)return input(P,P,0LL,0LL,T,T,true);
 return input(P,P,P,P,T,T,false);
}
bool reject18(const M::PromibarbInput& x,U k) noexcept {
 const auto original=x;const auto prior=seed(k);
 auto out=prior;
 return !M::prominence(x,out)&&eq18_input(x,original)&&eq18_witness(out,prior);
}
bool invalid18() noexcept {
 U count=0ULL;
 for(U b=0ULL;b<3ULL;++b)for(U s=0ULL;s<2ULL;++s){
  for(U n=0ULL;n<26ULL;++n){
   auto x=base(b);bad_numeric(x,n);
   if(!reject18(x,s))return false;++count;
   for(U p=0ULL;p<14ULL;++p){
    auto y=x;bad_provenance(y,p);
    if(!reject18(y,s))return false;++count;
   }
  }
  for(U p=0ULL;p<14ULL;++p){
   auto x=base(b);bad_provenance(x,p);
   if(!reject18(x,s))return false;++count;
  }
 }
 return count==2424ULL;
}
}
int main(){
 if(!flags())return 1;
 if(!lattice())return 2;
 if(!edges18())return 3;
 if(!invalid18())return 4;
 return flags()?0:5;
}
