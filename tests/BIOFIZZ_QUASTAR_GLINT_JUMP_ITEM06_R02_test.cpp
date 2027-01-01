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
using U=M::U;using W=M::W;using B=M::Band;using R=M::Ratio;
static_assert(sizeof(U)==8&&sizeof(W)==8);
static_assert(U(B::l)==1ULL&&U(B::s)==2ULL&&U(B::c)==3ULL&&U(B::x)==4ULL&&
 U(B::ku)==5ULL&&U(B::k)==6ULL&&U(B::ka)==7ULL);
// Literal raw oracle carried from the R01 author challenge, not new production data.
constexpr M::Spectrum expected[7]={
 {B::l,{{1LL,1LL},{2LL,1LL}},{{1LL,3LL},{2LL,3LL}},{{3LL,1LL},{6LL,1LL}}},
 {B::s,{{2LL,1LL},{4LL,1LL}},{{2LL,3LL},{4LL,3LL}},{{6LL,1LL},{12LL,1LL}}},
 {B::c,{{4LL,1LL},{8LL,1LL}},{{4LL,3LL},{8LL,3LL}},{{12LL,1LL},{24LL,1LL}}},
 {B::x,{{8LL,1LL},{12LL,1LL}},{{8LL,3LL},{12LL,3LL}},{{24LL,1LL},{36LL,1LL}}},
 {B::ku,{{12LL,1LL},{18LL,1LL}},{{12LL,3LL},{18LL,3LL}},{{36LL,1LL},{54LL,1LL}}},
 {B::k,{{18LL,1LL},{27LL,1LL}},{{18LL,3LL},{27LL,3LL}},{{54LL,1LL},{81LL,1LL}}},
 {B::ka,{{27LL,1LL},{40LL,1LL}},{{27LL,3LL},{40LL,3LL}},{{81LL,1LL},{120LL,1LL}}}
};
constexpr W lower[7]={1LL,2LL,4LL,8LL,12LL,18LL,27LL};
constexpr W width[7]={1LL,2LL,4LL,4LL,6LL,9LL,13LL};
constexpr U prefixes[3]={1ULL<<32ULL,1ULL<<63ULL,0xffffffff00000000ULL};
constexpr bool same(R a,R b) noexcept {return a.n==b.n&&a.d==b.d;}
constexpr bool same(const M::Range& a,const M::Range& b) noexcept {
 return same(a.low,b.low)&&same(a.high,b.high);
}
constexpr bool same(const M::Spectrum& a,const M::Spectrum& b) noexcept {
 return a.source==b.source&&same(a.nominal,b.nominal)&&
 same(a.glint,b.glint)&&same(a.jump,b.jump);
}
// The full output witness must survive each rejection, not merely the last call.
constexpr bool rejects(U tag,M::Spectrum& out,const M::Spectrum& prior) noexcept {
 return !M::spectrum(static_cast<B>(tag),out)&&same(out,prior);
}
constexpr bool low_domain(M::Spectrum& out,const M::Spectrum& prior) noexcept {
 for(U tag=0ULL;tag<=255ULL;++tag){
  if(tag>=1ULL&&tag<=7ULL)continue;
  if(!rejects(tag,out,prior))return false;
 }
 return true;
}
constexpr bool high_aliases(M::Spectrum& out,const M::Spectrum& prior) noexcept {
 for(U prefix:prefixes)for(U tag=1ULL;tag<=7ULL;++tag)
  if(!rejects(prefix|tag,out,prior))return false;
 return true;
}
// LAB-only interpolation, applied exclusively to a checked canonical spectrum.
// Each lane has the same positive denominator at both ends.
constexpr R point(const M::Range& lane,W k) noexcept {
 return {(16LL-k)*lane.low.n+k*lane.high.n,16LL*lane.low.d};
}
constexpr bool from_glint(R x,R g) noexcept {
 return 3LL*g.n*x.d==x.n*g.d;
}
constexpr bool from_jump(R x,R j) noexcept {
 return j.n*x.d==3LL*x.n*j.d;
}
constexpr bool branch(R g,R j) noexcept {
 return j.n*g.d==9LL*g.n*j.d;
}
constexpr bool lattice(U i,const M::Spectrum& out) noexcept {
 if(i>=7ULL||!same(out,expected[i]))return false;
 for(W k=0LL;k<=16LL;++k){
  const R x=point(out.nominal,k),g=point(out.glint,k),j=point(out.jump,k);
  const W n=16LL*lower[i]+k*width[i];
  if(!same(x,{n,16LL})||!same(g,{n,48LL})||!same(j,{3LL*n,16LL}))return false;
  if(!from_glint(x,g)||!from_jump(x,j)||!branch(g,j))return false;
  // A one-unit numerator perturbation is not a valid inverse witness.
  if(from_glint(x,{g.n-1LL,g.d})||from_glint(x,{g.n+1LL,g.d})||
   from_jump(x,{j.n-1LL,j.d})||from_jump(x,{j.n+1LL,j.d}))return false;
 }
 return true;
}
constexpr bool trace(U i) noexcept {
 if(i>=7ULL)return false;
 M::Spectrum out{};
 const auto prior=expected[i];
 if(!M::spectrum(prior.source,out)||!same(out,prior))return false;
 if(!low_domain(out,prior)||!high_aliases(out,prior)||!lattice(i,out))return false;
 const auto next=expected[(i+1ULL)%7ULL];
 return M::spectrum(next.source,out)&&same(out,next);
}
constexpr bool flags() noexcept {
 return M::RELEASE_HOLD&&!M::NATIVE_QUALIFIED&&!M::INDEPENDENT_PENCE&&
 !M::PHYSICAL_RF_VERIFIED&&!M::T::RF_RANGE_QUALIFIED;
}
static_assert(flags());
static_assert(trace(0ULL));
static_assert(trace(1ULL));
static_assert(trace(2ULL));
static_assert(trace(3ULL));
static_assert(trace(4ULL));
static_assert(trace(5ULL));
static_assert(trace(6ULL));
}
int main(){
 if(!flags())return 1;
 volatile U start=0ULL;
 const U first=start%7ULL;
 for(U i=0ULL;i<7ULL;++i)if(!trace((first+i)%7ULL))return 2;
 return 0;
}
