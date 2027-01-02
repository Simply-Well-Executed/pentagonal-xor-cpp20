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
#include "../shared/BIOFIZZ/BIOFIZZ_NORP_SHUNT_TENSOR_R01.hpp"
namespace {
using namespace SWE::BIOFIZZ::NORP_SHUNT_TENSOR_R01;
// Same-author independent-form oracle: no candidate carry or XOR routine.
constexpr U parity(U a,U b) noexcept {
 U p=1ULL,v=0ULL;
 for(U i=0ULL;i<5ULL;++i){
  v+=((a%2ULL+b%2ULL)%2ULL)*p;a/=2ULL;b/=2ULL;p*=2ULL;
 }
 return v;
}
constexpr bool check(const Cousin6ndy& a,const Buf33& b,const Tensor& t) noexcept {
 if(!(a==t.a)||!(b==t.b))return false;
 for(U r=0ULL;r<3ULL;++r)for(U c=0ULL;c<3ULL;++c){
  const U u=static_cast<U>(a.axis[r]),v=static_cast<U>(b.cell[r][c]),k=3ULL*r+c;
  const U x=parity(3ULL*u,3ULL*v),s=u+v,q=parity(x,s);
  if(t.X.lane[k]!=x||t.Q.lane[k]!=q||t.S.lane[k]!=s)return false;
 }
 return true;
}
constexpr bool sample() noexcept {
 constexpr Cousin6ndy a{1ULL,{1LL,3LL,8LL}};
 constexpr Buf33 b{2ULL,{{0LL,1LL,2LL},{3LL,7LL,9LL},{2LL,4LL,8LL}}};
 constexpr Vec9a X{{3,0,5,0,28,18,30,20,0}};
 constexpr Vec9a Q{{2,2,6,6,22,30,20,24,16}};
 constexpr Vec9a S{{1,2,3,6,10,12,10,12,16}};
 Tensor t{};
 return evaluate(a,b,t)==Status::candidate_only&&check(a,b,t)&&t.X==X&&t.Q==Q&&t.S==S;
}
constexpr bool uniform() noexcept {
 U tensors=0ULL,lanes=0ULL;
 for(I u=0LL;u<10LL;++u)for(I v=0LL;v<10LL;++v){
  Cousin6ndy a{1ULL,{u,u,u}};Buf33 b{2ULL,{{v,v,v},{v,v,v},{v,v,v}}};
  Tensor t{};if(evaluate(a,b,t)!=Status::candidate_only||!check(a,b,t))return false;
  ++tensors;lanes+=9ULL;
 }
 return tensors==100ULL&&lanes==900ULL;
}
constexpr bool negative() noexcept {
 constexpr Cousin6ndy a{1ULL,{1LL,3LL,8LL}};
 constexpr Buf33 b{2ULL,{{0LL,1LL,2LL},{3LL,7LL,9LL},{2LL,4LL,8LL}}};
 constexpr I bad[]={-1LL,10LL,(-9223372036854775807LL-1LL),9223372036854775807LL};
 Tensor t{};if(evaluate(a,b,t)!=Status::candidate_only)return false;const Tensor prior=t;
 U count=0ULL;
 for(U k=0ULL;k<12ULL;++k)for(I v:bad){
  auto aa=a;auto bb=b;
  if(k<3ULL)aa.axis[k]=v;else bb.cell[(k-3ULL)/3ULL][(k-3ULL)%3ULL]=v;
  const auto s=evaluate(aa,bb,t);
  if(s!=Status::reject_range||requires_grounding(s)||!(t==prior))return false;++count;
 }
 for(U mask=1ULL;mask<=3ULL;++mask){
  auto aa=a;auto bb=b;if(mask&1ULL)aa.source=0ULL;if(mask&2ULL)bb.source=0ULL;
  const auto s=evaluate(aa,bb,t);
  if(s!=Status::short_missing||!requires_grounding(s)||!(t==prior))return false;
 }
 // Valid call after failures, including output aliasing its own retained inputs.
 return count==48ULL&&evaluate(t.a,t.b,t)==Status::candidate_only&&t==prior;
}
static_assert(sample()&&uniform()&&negative());
}
int main(){return sample()&&uniform()&&negative()?0:1;}
