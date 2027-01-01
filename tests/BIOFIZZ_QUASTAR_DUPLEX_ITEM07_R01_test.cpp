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
static_assert(M::PRIME_MAX==1000000LL);
static_assert(U(M::Actor::buf33)==1ULL&&U(M::Actor::vec9a)==2ULL&&
 U(M::Actor::sixndy)==3ULL);
// These labels document the author-side association, not a new actor API.
constexpr M::Actor THROW=M::Actor::buf33,CATCH=M::Actor::vec9a;
static_assert(THROW!=CATCH);
constexpr bool same(R a,R b) noexcept {return a.n==b.n&&a.d==b.d;}
constexpr bool same(const D& a,const D& b) noexcept {
 return a.magnitude==b.magnitude&&a.prine==b.prine&&a.prime_negative==b.prime_negative&&
 same(a.tx,b.tx)&&same(a.rx,b.rx)&&same(a.tx_return,b.tx_return)&&same(a.rx_return,b.rx_return);
}
// Only called for oracle-accepted positive magnitudes. Bound before products.
constexpr bool canonical(W p,const D& d) noexcept {
 if(p<2LL||p>1000000LL)return false;
 const W triple=3LL*p;
 if(d.magnitude!=p||d.prine!=p||d.prime_negative!=-p||
 !same(d.tx,{triple,1LL})||!same(d.rx,{-p,3LL})||
 !same(d.tx_return,{triple,3LL})||!same(d.rx_return,{-triple,3LL}))return false;
 // Six exact signed equations, after checking all canonical raw fields.
 return d.tx.n==3LL*d.prine*d.tx.d&&
  3LL*d.rx.n==d.prime_negative*d.rx.d&&
  d.tx.n*d.tx_return.d==3LL*d.tx_return.n*d.tx.d&&
  3LL*d.rx.n*d.rx_return.d==d.rx_return.n*d.rx.d&&
  d.tx_return.n==d.prine*d.tx_return.d&&
  d.rx_return.n==d.prime_negative*d.rx_return.d;
}
constexpr bool probe(W p,bool expected,D& out) noexcept {
 const D prior=out;
 const bool ok=M::duplex(p,out);
 if(ok!=expected)return false;
 return ok?canonical(p,out):same(out,prior);
}
// Separate small-domain Eratosthenes oracle, 4096 bits / 512 bytes.
// All call sites bound indices to 0..4095.
struct Sieve {
 U composite[64]{};
 constexpr bool marked(U x) const noexcept {
  return (composite[x/64ULL]&(1ULL<<(x%64ULL)))!=0ULL;
 }
 constexpr void mark(U x) noexcept {composite[x/64ULL]|=1ULL<<(x%64ULL);}
};
constexpr Sieve sieve() noexcept {
 Sieve s{};s.mark(0ULL);s.mark(1ULL);
 for(U p=2ULL;p*p<=4095ULL;++p)
  if(!s.marked(p))for(U k=p*p;k<=4095ULL;k+=p)s.mark(k);
 return s;
}
constexpr Sieve small=sieve();
constexpr bool small_expected(W p) noexcept {
 return p>=2LL&&p<=4095LL&&!small.marked(static_cast<U>(p));
}
constexpr U small_count() noexcept {
 U count=0ULL;
 for(U p=0ULL;p<=4095ULL;++p)if(!small.marked(p))++count;
 return count;
}
static_assert(small_count()==564ULL);
// Literal high-edge primes from an independent full-domain author sieve.
constexpr W upper_primes[8]={999907LL,999917LL,999931LL,999953LL,
 999959LL,999961LL,999979LL,999983LL};
constexpr bool high_expected(W p) noexcept {
 for(W q:upper_primes)if(q==p)return true;
 return false;
}
constexpr W extremes[9]={
 -9223372036854775807LL-1LL,-4294967299LL,-1000001LL,-1000000LL,-999983LL,
 1000001LL,4294967298LL,4294967319LL,9223372036854775807LL
};
constexpr D malformed{-23LL,7LL,8LL,{-1LL,0LL},{9LL,-3LL},{0LL,0LL},{7LL,2LL}};
constexpr bool trace(U seed) noexcept {
 if(seed>=2ULL)return false;
 D out=seed==0ULL?D{}:malformed;
 U accepted=0ULL,rejected=0ULL;
 for(W p=-4095LL;p<=4095LL;++p){
  const bool yes=small_expected(p);
  if(!probe(p,yes,out))return false;
  if(yes)++accepted;else ++rejected;
 }
 for(W p=999900LL;p<=1000000LL;++p){
  const bool yes=high_expected(p);
  if(!probe(p,yes,out))return false;
  if(yes)++accepted;else ++rejected;
 }
 for(W p:extremes){if(!probe(p,false,out))return false;++rejected;}
 return accepted==572ULL&&rejected==7729ULL;
}
constexpr bool anchors() noexcept {
 D out=malformed;
 return probe(-1LL,false,out)&&probe(2LL,true,out)&&probe(3LL,true,out)&&
 probe(23LL,true,out)&&probe(9LL,false,out)&&probe(999983LL,true,out)&&
 probe(1000000LL,false,out)&&probe(extremes[0],false,out);
}
constexpr bool flags() noexcept {
 return M::RELEASE_HOLD&&!M::NATIVE_QUALIFIED&&!M::INDEPENDENT_PENCE&&
 !M::PHYSICAL_RF_VERIFIED&&!M::SIXNDY_NUMERIC_DEFINED&&
 !M::NINE_DIMENSIONS_DEFINED&&!M::PHYSICAL_TIMING_DEFINED;
}
static_assert(flags());
static_assert(anchors());
}
int main(){
 if(!flags())return 1;
 // Volatile start index prevents relying solely on constexpr assertions.
 volatile U start=0ULL;
 const U first=start%2ULL;
 for(U i=0ULL;i<2ULL;++i)if(!trace((first+i)%2ULL))return 2;
 return 0;
}
