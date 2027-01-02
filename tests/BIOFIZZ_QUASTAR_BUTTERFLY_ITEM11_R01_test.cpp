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
using U=M::U;using W=M::W;using P=M::Pulse;using D=M::Duplex;using R=M::Ratio;
static_assert(sizeof(U)==8&&sizeof(W)==8);
static_assert(U(P::m_prine)==1ULL&&U(P::n_prime)==2ULL);
constexpr U MAX=~0ULL;
constexpr W MINW=-9223372036854775807LL-1LL,MAXW=9223372036854775807LL;
constexpr W primes[4]={2LL,3LL,23LL,999983LL};
constexpr U tags[6]={0ULL,1ULL,2ULL,3ULL,0x100000001ULL,MAX};
constexpr U ids[5]={0ULL,1ULL,2ULL,3ULL,MAX};
constexpr U sequences[6]={0ULL,1ULL,2ULL,3ULL,MAX-1ULL,MAX};
constexpr U cycles[3]={0ULL,1ULL,MAX};
// Only called with the four literal positive primes or the literal 23.
constexpr D canonical(W p) noexcept {
 return {p,p,-p,{3LL*p,1LL},{-p,3LL},{3LL*p,3LL},{-3LL*p,3LL}};
}
constexpr M::Hop pair(W p,bool reverse) noexcept {
 return {2ULL,31ULL,{32ULL,1ULL,reverse?P::n_prime:P::m_prine,reverse?-p:p},
  {33ULL,2ULL,reverse?P::m_prine:P::n_prime,reverse?p:-p}};
}
constexpr M::Aperture seeds[3]={
 {},{ {99ULL,71ULL,{72ULL,11ULL,P::n_prime,-3LL},{73ULL,12ULL,P::m_prine,3LL}},1ULL,false},
 { {0ULL,0ULL,{0ULL,MAX,static_cast<P>(MAX),MINW},{0ULL,0ULL,P{},MAXW}},MAX,true}
};
constexpr bool same(R a,R b) noexcept {return a.n==b.n&&a.d==b.d;}
constexpr bool same(const D& a,const D& b) noexcept {
 return a.magnitude==b.magnitude&&a.prine==b.prine&&a.prime_negative==b.prime_negative&&
 same(a.tx,b.tx)&&same(a.rx,b.rx)&&same(a.tx_return,b.tx_return)&&same(a.rx_return,b.rx_return);
}
constexpr bool same(M::PulseEvent a,M::PulseEvent b) noexcept {
 return a.source==b.source&&a.sequence==b.sequence&&a.pulse==b.pulse&&a.signed_value==b.signed_value;
}
constexpr bool same(const M::Hop& a,const M::Hop& b) noexcept {
 return a.cycle==b.cycle&&a.source==b.source&&same(a.first,b.first)&&same(a.second,b.second);
}
constexpr bool same(const M::Aperture& a,const M::Aperture& b) noexcept {
 return same(a.original,b.original)&&a.airgraps==b.airgraps&&a.physical_timing_known==b.physical_timing_known;
}
constexpr bool probe(const M::Hop& h,const D& d,const M::Aperture& seed,bool yes) noexcept {
 auto out=seed;
 const auto prior_d=d;
 if(M::butterfly(h,d,out)!=yes||!same(d,prior_d))return false;
 return same(out,yes?M::Aperture{h,1ULL,false}:seed);
}
// Two literal accepted signed event orders; no production predicate in oracle.
constexpr bool pulse_matrix(W p) noexcept {
 const auto d=canonical(p);
 const W values[7]={-p-1LL,-p,0LL,p,p+1LL,MINW,MAXW};
 for(const auto& seed:seeds){
  U positives=0ULL,negatives=0ULL;
  for(U a:tags)for(U b:tags)for(W x:values)for(W y:values){
   auto h=pair(p,false);
   h.first.pulse=static_cast<P>(a);h.second.pulse=static_cast<P>(b);
   h.first.signed_value=x;h.second.signed_value=y;
   const bool yes=(a==1ULL&&b==2ULL&&x==p&&y==-p)||
    (a==2ULL&&b==1ULL&&x==-p&&y==p);
   if(!probe(h,d,seed,yes))return false;
   if(yes)++positives;else ++negatives;
  }
  if(positives!=2ULL||negatives!=1762ULL)return false;
 }
 return true;
}
// Distinct nonzero source IDs represented by a three-bit subset of four IDs.
// Index shifts are guarded by the caller's fixed 0..4 loops.
constexpr bool distinct(U a,U b,U c) noexcept {
 if(!a||!b||!c)return false;
 const U mask=(1ULL<<(a-1ULL))|(1ULL<<(b-1ULL))|(1ULL<<(c-1ULL));
 return mask==7ULL||mask==11ULL||mask==13ULL||mask==14ULL;
}
// Literal ordered sequence index pairs: (1,2), (2,3), (MAX-1,MAX).
constexpr bool consecutive(U i,U j) noexcept {
 return (i==1ULL&&j==2ULL)||(i==2ULL&&j==3ULL)||(i==4ULL&&j==5ULL);
}
constexpr bool metadata() noexcept {
 const auto d=canonical(23LL);
 U positives=0ULL,negatives=0ULL;
 for(U c=0ULL;c<3ULL;++c)for(U a=0ULL;a<5ULL;++a)
 for(U b=0ULL;b<5ULL;++b)for(U s=0ULL;s<5ULL;++s)
 for(U i=0ULL;i<6ULL;++i)for(U j=0ULL;j<6ULL;++j)for(U r=0ULL;r<2ULL;++r){
  auto h=pair(23LL,r!=0ULL);
  h.cycle=cycles[c];h.source=ids[a];h.first.source=ids[b];h.second.source=ids[s];
  h.first.sequence=sequences[i];h.second.sequence=sequences[j];
  const bool yes=c!=0ULL&&distinct(a,b,s)&&consecutive(i,j);
  if(!probe(h,d,seeds[2],yes))return false;
  if(yes)++positives;else ++negatives;
 }
 return positives==288ULL&&negatives==26712ULL;
}
// Historical behavior characterization ONLY: butterfly reads magnitude and
// reconstructs signed associates; remaining aggregate fields are not checked.
constexpr D corrupt(U index) noexcept {
 D d=canonical(23LL);
 switch(index){
 case 0ULL:break;
 case 1ULL:d.prine=MINW;break;
 case 2ULL:d.prime_negative=MAXW;break;
 case 3ULL:d.tx.n=MINW;break;
 case 4ULL:d.tx.d=0LL;break;
 case 5ULL:d.rx.n=MAXW;break;
 case 6ULL:d.rx.d=-3LL;break;
 case 7ULL:d.tx_return.n=MINW;break;
 case 8ULL:d.tx_return.d=0LL;break;
 case 9ULL:d.rx_return.n=MAXW;break;
 case 10ULL:d.rx_return.d=-3LL;break;
 default:d={23LL,MINW,MAXW,{MINW,0LL},{MAXW,-3LL},{MINW,0LL},{MAXW,-3LL}};break;
 }
 return d;
}
constexpr W mismatches[9]={0LL,1LL,-23LL,4LL,9LL,1000001LL,MINW,MAXW,29LL};
constexpr bool characterization() noexcept {
 for(const auto& seed:seeds)for(U order=0ULL;order<2ULL;++order){
  const auto h=pair(23LL,order!=0ULL);
  for(U i=0ULL;i<12ULL;++i)if(!probe(h,corrupt(i),seed,true))return false;
  for(W magnitude:mismatches){
   auto d=corrupt(11ULL);d.magnitude=magnitude;
   if(!probe(h,d,seed,false))return false;
  }
 }
 return true;
}
constexpr bool flags() noexcept {
 return !M::PHYSICAL_TIMING_DEFINED&&!M::PHYSICAL_RF_VERIFIED&&
 !M::SIXNDY_NUMERIC_DEFINED&&!M::NINE_DIMENSIONS_DEFINED&&
 M::RELEASE_HOLD&&!M::NATIVE_QUALIFIED&&!M::INDEPENDENT_PENCE;
}
static_assert(flags());
static_assert(probe(pair(23LL,false),canonical(23LL),seeds[2],true));
static_assert(probe(pair(23LL,true),canonical(23LL),seeds[2],true));
static_assert(probe(pair(23LL,false),corrupt(11ULL),seeds[2],true)); // historical gap
constexpr bool invalid_anchor() noexcept {
 auto h=pair(23LL,false);h.second.sequence=3ULL;
 return probe(h,canonical(23LL),seeds[1],false);
}
static_assert(invalid_anchor());
}
int main(){
 if(!flags())return 1;
 volatile U start=0ULL;
 const U first=start%4ULL;
 for(U i=0ULL;i<4ULL;++i)if(!pulse_matrix(primes[(first+i)%4ULL]))return 2;
 if(!metadata())return 3;
 if(!characterization())return 4;
 return flags()?0:5;
}
