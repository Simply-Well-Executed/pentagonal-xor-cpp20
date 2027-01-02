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
using U=M::U;using W=M::W;using R=M::Ratio;using D=M::Duplex;
static_assert(sizeof(U)==8&&sizeof(W)==8);
constexpr U limit=1000000ULL,words=limit/64ULL+1ULL;
static_assert(M::PRIME_MAX==1000000LL&&words==15626ULL);
// Independent marking oracle; no call to the production trial-division predicate.
// Static storage, initially zero, built once in main; not a production component.
struct Sieve {
 U bits[words]{};
 bool marked(U x) const noexcept {return (bits[x/64ULL]&(1ULL<<(x%64ULL)))!=0ULL;}
 void mark(U x) noexcept {bits[x/64ULL]|=1ULL<<(x%64ULL);}
};
static Sieve oracle{};
static_assert(sizeof(Sieve)==125008ULL);
void build() noexcept {
 oracle.mark(0ULL);oracle.mark(1ULL);
 for(U p=2ULL;p*p<=limit;++p){
  if(oracle.marked(p))continue;
  for(U k=p*p;k<=limit;k+=p)oracle.mark(k);
 }
}
constexpr bool same(R a,R b) noexcept {return a.n==b.n&&a.d==b.d;}
constexpr bool same(const D& a,const D& b) noexcept {
 return a.magnitude==b.magnitude&&a.prine==b.prine&&a.prime_negative==b.prime_negative&&
 same(a.tx,b.tx)&&same(a.rx,b.rx)&&same(a.tx_return,b.tx_return)&&same(a.rx_return,b.rx_return);
}
constexpr bool canonical(W p,const D& d) noexcept {
 if(p<2LL||p>1000000LL)return false;
 const W triple=3LL*p;
 const D want{p,p,-p,{triple,1LL},{-p,3LL},{triple,3LL},{-triple,3LL}};
 if(!same(d,want))return false;
 return d.prine+d.prime_negative==0LL&&
  d.tx.n==3LL*d.prine*d.tx.d&&
  3LL*d.rx.n==d.prime_negative*d.rx.d&&
  d.tx.n*d.tx_return.d==3LL*d.tx_return.n*d.tx.d&&
  3LL*d.rx.n*d.rx_return.d==d.rx_return.n*d.rx.d&&
  d.tx_return.n==d.prine*d.tx_return.d&&
  d.rx_return.n==d.prime_negative*d.rx_return.d;
}
constexpr bool flags() noexcept {
 return M::RELEASE_HOLD&&!M::NATIVE_QUALIFIED&&!M::INDEPENDENT_PENCE&&
 !M::PHYSICAL_RF_VERIFIED&&!M::NINE_DIMENSIONS_DEFINED&&!M::SIXNDY_NUMERIC_DEFINED;
}
static_assert(flags());
static_assert(canonical(2LL,{2LL,2LL,-2LL,{6LL,1LL},{-2LL,3LL},{6LL,3LL},{-6LL,3LL}}));
static_assert(!canonical(2LL,{2LL,2LL,2LL,{6LL,1LL},{2LL,3LL},{6LL,3LL},{6LL,3LL}}));
static_assert(!canonical(2LL,{2LL,2LL,-2LL,{6LL,1LL},{-2LL,3LL},{2LL,1LL},{-2LL,1LL}}));
}
int main(){
 if(!flags())return 1;
 build();
 U count=0ULL;
 for(U u=2ULL;u<=limit;++u)if(!oracle.marked(u))++count;
 if(count!=78498ULL||!oracle.marked(0ULL)||!oracle.marked(1ULL))return 2;
 D out{-23LL,7LL,8LL,{-1LL,0LL},{9LL,-3LL},{0LL,0LL},{7LL,2LL}};
 U admitted=0ULL,composites=0ULL,negative_rejects=0ULL;
 for(U u=2ULL;u<=limit;++u){
  const W p=static_cast<W>(u);
  const bool yes=!oracle.marked(u);
  if(M::prime(p)!=yes)return 3;
  const D prior=out;
  if(M::duplex(p,out)!=yes)return 4;
  if(yes){
   if(!canonical(p,out))return 5;
   ++admitted;
   const D signed_prior=out;
   if(M::prime(-p)||M::duplex(-p,out)||!same(out,signed_prior))return 6;
   ++negative_rejects;
  }else{
   if(!same(out,prior))return 7;
   ++composites;
  }
 }
 return admitted==78498ULL&&composites==921501ULL&&negative_rejects==78498ULL&&flags()?0:8;
}
