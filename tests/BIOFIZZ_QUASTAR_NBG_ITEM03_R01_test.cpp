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
namespace T=M::T;
using U=M::U;using W=M::W;using F=M::Wireless;using Ratio=M::Ratio;
static_assert(sizeof(U)==8&&sizeof(W)==8);
constexpr M::Starstar expected[3]={
 {F::n,{1337LL,100LL},666LL,M::Flavor::banana,M::Taste::sweet,false},
 {F::b,{4444LL,25LL},999LL,M::Flavor::coconut,M::Taste::savory,false},
 {F::g,{1111LL,25LL},1388LL,M::Flavor::toast,M::Taste::tangy,false}
};
constexpr W cents[3]={1337LL,17776LL,4444LL};
constexpr U invalid[5]={0ULL,4ULL,5ULL,6ULL,~0ULL};
constexpr bool same_ratio(Ratio a,Ratio b) noexcept {
 return a.n==b.n&&a.d==b.d;
}
constexpr bool same(const M::Starstar& a,const M::Starstar& b) noexcept {
 return a.profile==b.profile&&same_ratio(a.coefficient,b.coefficient)&&
 a.arc_j==b.arc_j&&a.flavor==b.flavor&&a.taste==b.taste&&
 a.taste_confirmed==b.taste_confirmed;
}
constexpr bool lookup(M::Starstar (&records)[3]) noexcept {
 for(U i=0ULL;i<3ULL;++i){
  Ratio c{};
  if(!T::coefficient(expected[i].profile,c)||!same_ratio(c,expected[i].coefficient))return false;
  if(!M::starstar(expected[i].profile,records[i])||!same(records[i],expected[i]))return false;
  for(U j=0ULL;j<5ULL;++j){
   c=expected[i].coefficient;
   if(T::coefficient(static_cast<F>(invalid[j]),c)||!same_ratio(c,expected[i].coefficient))return false;
  }
 }
 return true;
}
// Crossed numerical fields are caller seeds only, not newly admitted profiles.
constexpr bool seeds(U p) noexcept {
 if(p>=3ULL)return false;
 for(U c=0ULL;c<3ULL;++c)for(U e=0ULL;e<3ULL;++e){
  M::Starstar seed=expected[p];
  seed.coefficient=expected[c].coefficient;seed.arc_j=expected[e].arc_j;
  for(U j=0ULL;j<3ULL;++j){
   auto out=seed;
   if(!M::starstar(expected[j].profile,out)||!same(out,expected[j]))return false;
  }
  for(U j=0ULL;j<5ULL;++j){
   auto out=seed;
   if(M::starstar(static_cast<F>(invalid[j]),out)||!same(out,seed))return false;
  }
 }
 return true;
}
constexpr W gcd(W a,W b) noexcept {
 // Only positive bounded constants supplied by exact_math after literal checks.
 while(b!=0LL){const W r=a%b;a=b;b=r;}
 return a;
}
constexpr bool exact_math(const M::Starstar (&v)[3]) noexcept {
 constexpr W dc[3][3]={{0LL,16439LL,3107LL},{-16439LL,0LL,-13332LL},{-3107LL,13332LL,0LL}};
 constexpr W de[3][3]={{0LL,333LL,722LL},{-333LL,0LL,389LL},{-722LL,-389LL,0LL}};
 constexpr W det[3][3]={{0LL,-10503153LL,-1103948LL},{10503153LL,0LL,20233532LL},{1103948LL,-20233532LL,0LL}};
 // Validate raw canonical fields before any arithmetic.
 for(U i=0ULL;i<3ULL;++i)if(!same(v[i],expected[i]))return false;
 W x[3]{};
 for(U i=0ULL;i<3ULL;++i){
  const W n=v[i].coefficient.n,d=v[i].coefficient.d;
  if(d<=0LL||n<=0LL||100LL%d!=0LL||gcd(n,d)!=1LL)return false;
  x[i]=n*(100LL/d);
  if(x[i]!=cents[i])return false;
  for(W k=1LL;k<=128LL;++k){
   const W a=n*k,b=d*k;
   if(a*d!=n*b||(a+1LL)*d==n*b||a*d==n*(b+1LL))return false;
  }
 }
 for(U i=0ULL;i<3ULL;++i)for(U j=0ULL;j<3ULL;++j){
  if(x[j]-x[i]!=dc[i][j]||v[j].arc_j-v[i].arc_j!=de[i][j]||
   x[i]*v[j].arc_j-x[j]*v[i].arc_j!=det[i][j])return false;
 }
 if(x[1]!=4LL*x[2]||v[1].arc_j>=v[2].arc_j)return false;
 return (x[1]-x[0])*(v[2].arc_j-v[0].arc_j)-
  (x[2]-x[0])*(v[1].arc_j-v[0].arc_j)==10834327LL;
}
constexpr bool canonical() noexcept {
 M::Starstar v[3]{};
 return lookup(v)&&exact_math(v);
}
static_assert(canonical());
static_assert(seeds(0ULL)&&seeds(1ULL)&&seeds(2ULL));
}
int main(){
 if(!M::RELEASE_HOLD||M::NATIVE_QUALIFIED||M::INDEPENDENT_PENCE)return 1;
 if(!canonical())return 2;
 volatile U start=0ULL;
 const U first=start%3ULL;
 for(U i=0ULL;i<3ULL;++i)if(!seeds((first+i)%3ULL))return 3;
 return 0;
}
