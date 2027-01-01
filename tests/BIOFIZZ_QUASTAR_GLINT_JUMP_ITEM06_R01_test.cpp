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
// Independent literal expectations: raw rational representation is contractual.
constexpr M::Spectrum expected[7]={
 {B::l,{{1LL,1LL},{2LL,1LL}},{{1LL,3LL},{2LL,3LL}},{{3LL,1LL},{6LL,1LL}}},
 {B::s,{{2LL,1LL},{4LL,1LL}},{{2LL,3LL},{4LL,3LL}},{{6LL,1LL},{12LL,1LL}}},
 {B::c,{{4LL,1LL},{8LL,1LL}},{{4LL,3LL},{8LL,3LL}},{{12LL,1LL},{24LL,1LL}}},
 {B::x,{{8LL,1LL},{12LL,1LL}},{{8LL,3LL},{12LL,3LL}},{{24LL,1LL},{36LL,1LL}}},
 {B::ku,{{12LL,1LL},{18LL,1LL}},{{12LL,3LL},{18LL,3LL}},{{36LL,1LL},{54LL,1LL}}},
 {B::k,{{18LL,1LL},{27LL,1LL}},{{18LL,3LL},{27LL,3LL}},{{54LL,1LL},{81LL,1LL}}},
 {B::ka,{{27LL,1LL},{40LL,1LL}},{{27LL,3LL},{40LL,3LL}},{{81LL,1LL},{120LL,1LL}}}
};
constexpr W widths[7]={1LL,2LL,4LL,4LL,6LL,9LL,13LL};
constexpr U invalid[7]={0ULL,8ULL,9ULL,0xffffffffULL,0x100000001ULL,1ULL<<63ULL,~0ULL};
constexpr M::Spectrum malformed{static_cast<B>(~0ULL),
 {{-1LL,0LL},{-2LL,-3LL}},{{7LL,0LL},{1LL,2LL}},{{-9LL,5LL},{-4LL,7LL}}};
constexpr bool same(R a,R b) noexcept {return a.n==b.n&&a.d==b.d;}
constexpr bool same(const M::Range& a,const M::Range& b) noexcept {
 return same(a.low,b.low)&&same(a.high,b.high);
}
constexpr bool same(const M::Spectrum& a,const M::Spectrum& b) noexcept {
 return a.source==b.source&&same(a.nominal,b.nominal)&&
 same(a.glint,b.glint)&&same(a.jump,b.jump);
}
constexpr bool seed_matrix(U s) noexcept {
 if(s>=9ULL)return false;
 const M::Spectrum seed=s<7ULL?expected[s]:s==7ULL?M::Spectrum{}:malformed;
 for(const auto& want:expected){
  auto out=seed;
  if(!M::spectrum(want.source,out)||!same(out,want))return false;
 }
 for(U tag:invalid){
  auto out=seed;
  if(M::spectrum(static_cast<B>(tag),out)||!same(out,seed))return false;
 }
 return true;
}
// Call only after matching all raw canonical fields. No arbitrary ratio API.
// n, g and j denote nominal, GLINT and JUMP coordinate witnesses.
constexpr bool reverse(R n,R g,R j) noexcept {
 return (3LL*g.n)*n.d==n.n*g.d&&
 j.n*n.d==n.n*(3LL*j.d)&&
 j.n*g.d==(9LL*g.n)*j.d;
}
constexpr bool geometry() noexcept {
 M::Spectrum v[7]{};
 W sum_n=0LL,sum_g=0LL,sum_j=0LL;
 for(U i=0ULL;i<7ULL;++i){
  if(!M::spectrum(expected[i].source,v[i])||!same(v[i],expected[i]))return false;
  const auto& n=v[i].nominal;const auto& g=v[i].glint;const auto& j=v[i].jump;
  if(!reverse(n.low,g.low,j.low)||!reverse(n.high,g.high,j.high))return false;
  const W dn=n.high.n-n.low.n,dg=g.high.n-g.low.n,dj=j.high.n-j.low.n;
  if(dn!=widths[i]||dg!=widths[i]||dj!=3LL*widths[i])return false;
  if(dn<=0LL||dg<=0LL||dj<=0LL)return false;
  sum_n+=dn;sum_g+=dg;sum_j+=dj;
  if(i!=0ULL){
   const auto& prev=v[i-1ULL];
   if(!same(prev.nominal.high,n.low)||!same(prev.glint.high,g.low)||
    !same(prev.jump.high,j.low))return false;
  }
 }
 return sum_n==39LL&&sum_g==39LL&&sum_j==117LL;
}
constexpr bool flags() noexcept {
 return M::RELEASE_HOLD&&!M::NATIVE_QUALIFIED&&!M::INDEPENDENT_PENCE&&
 !M::PHYSICAL_RF_VERIFIED&&!M::T::RF_RANGE_QUALIFIED;
}
static_assert(flags());
static_assert(seed_matrix(0ULL)&&seed_matrix(1ULL)&&seed_matrix(2ULL));
static_assert(seed_matrix(3ULL)&&seed_matrix(4ULL)&&seed_matrix(5ULL));
static_assert(seed_matrix(6ULL)&&seed_matrix(7ULL)&&seed_matrix(8ULL));
static_assert(geometry());
}
int main(){
 if(!flags())return 1;
 volatile U start=0ULL;
 const U first=start%9ULL;
 for(U i=0ULL;i<9ULL;++i)if(!seed_matrix((first+i)%9ULL))return 2;
 return geometry()?0:3;
}
