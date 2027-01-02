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
#include "../shared/BIOFIZZ/BIOFIZZ_BM02_02_SOURCE_DESCENT_R01.hpp"
namespace {
namespace D=SWE::BIOFIZZ::BM02_02_SOURCE_DESCENT_R01;
namespace R=D::R;using W=D::W;using C=D::C;using S=D::Status;
constexpr R::Input cases[]={
 {4LL,{C{{1LL,0LL},{0LL,0LL}},C{{1LL,0LL},{0LL,0LL}},C{{0LL,1LL},{0LL,0LL}},C{{0LL,0LL},{0LL,0LL}}}} // napkin
, {2LL,{C{{0LL,0LL},{0LL,0LL}},C{{1LL,0LL},{0LL,0LL}},C{{-1LL,0LL},{0LL,0LL}},C{{0LL,0LL},{0LL,0LL}}}} // singlet
, {2LL,{C{{0LL,0LL},{0LL,0LL}},C{{1LL,0LL},{0LL,0LL}},C{{1LL,0LL},{0LL,0LL}},C{{0LL,0LL},{0LL,0LL}}}} // triplet
, {4LL,{C{{1LL,0LL},{0LL,0LL}},C{{1LL,0LL},{0LL,0LL}},C{{1LL,0LL},{0LL,0LL}},C{{1LL,0LL},{0LL,0LL}}}} // product
, {4LL,{C{{1LL,0LL},{0LL,0LL}},C{{1LL,0LL},{0LL,0LL}},C{{1LL,0LL},{0LL,0LL}},C{{-1LL,0LL},{0LL,0LL}}}} // sign
, {2LL,{C{{1LL,0LL},{0LL,0LL}},C{{0LL,0LL},{0LL,0LL}},C{{0LL,0LL},{0LL,0LL}},C{{0LL,0LL},{1LL,0LL}}}} // imag
, {1LL,{C{{0LL,0LL},{0LL,0LL}},C{{0LL,0LL},{0LL,0LL}},C{{0LL,0LL},{0LL,0LL}},C{{1LL,0LL},{0LL,0LL}}}} // last
, {6LL,{C{{1LL,1LL},{0LL,0LL}},C{{1LL,-1LL},{0LL,0LL}},C{{0LL,0LL},{0LL,0LL}},C{{0LL,0LL},{0LL,0LL}}}} // radical
};
constexpr bool good(const R::Input& x,R::Witness& w) noexcept {
 return R::evaluate(x,w)==R::Status::candidate_only&&D::descend(x,w).status==S::candidate_only;
}
constexpr bool named() noexcept {
 for(const auto& x:cases){
  R::Witness w{};if(!good(x,w))return false;
  for(W i=0LL;i<4LL;++i)for(W j=0LL;j<4LL;++j)for(W k=0LL;k<4LL;++k){
   R::Witness m=w;C& a=m.joint[i][j];
   if(k==0LL)++a.re.a;else if(k==1LL)++a.re.b;else if(k==2LL)++a.im.a;else ++a.im.b;
   const auto r=D::descend(x,m);
   if(r.status!=S::discrepancy||!(r.hermitian_mask||r.minor_mask||r.anchor_mask||r.trace_mismatch))return false;
  }
  R::Witness m=w;++m.det_squared.a;if(D::descend(x,m).seal_mask!=1ULL)return false;
  m=w;m.separable=!m.separable;if(D::descend(x,m).seal_mask!=2ULL)return false;
  m=w;++m.xx.a;if(D::descend(x,m).seal_mask!=4ULL)return false;
  m=w;++m.xy.b;if(D::descend(x,m).seal_mask!=8ULL)return false;
  m=w;m.source.denominator=0LL;if(!D::descend(x,m).source_mismatch)return false;
  m=w;m.joint[0][0].re.a=9223372036854775807LL;if(D::descend(x,m).status!=S::matrix_domain)return false;
 }
 R::Witness sing{},trip{};if(!good(cases[1],sing)||!good(cases[2],trip))return false;
 auto r=D::descend(cases[1],trip);
 if(r.status!=S::discrepancy||!r.anchor_mask||r.minor_mask||r.hermitian_mask||r.trace_mismatch||!r.source_mismatch)return false;
 trip.source=sing.source;r=D::descend(cases[1],trip);
 if(r.status!=S::discrepancy||!r.anchor_mask||r.source_mismatch)return false;
 R::Input global=cases[1];global.z[1].re.a=-1LL;global.z[2].re.a=1LL;
 R::Witness g{};if(!good(global,g))return false;
 r=D::descend(cases[1],g);
 if(r.status!=S::discrepancy||r.anchor_mask||r.minor_mask||r.hermitian_mask||r.seal_mask||!r.source_mismatch)return false;
 R::Witness empty{};r=D::descend(cases[1],empty);
 if(r.status!=S::discrepancy||!r.anchor_mask||!r.trace_mismatch)return false;
 R::Input bad=cases[0];bad.z[0].re.a=-9223372036854775807LL-1LL;
 if(D::descend(bad,sing).status!=S::source_domain)return false;
 bad=cases[0];bad.denominator=3LL;
 return D::descend(bad,sing).status==S::source_normalization;
}
bool census() noexcept {
 W count=0LL,pivots[4]{};
 for(W n=0LL;n<6561LL;++n){
  W rem=n;R::Input x{};
  for(W i=0LL;i<4LL;++i){const W k=rem%9LL;rem/=9LL;const W a=k/3LL-1LL,b=k%3LL-1LL;
   x.z[i]={{a,0LL},{b,0LL}};x.denominator+=a*a+b*b;}
  R::Witness w{};if(x.denominator==0LL){if(D::descend(x,w).status!=S::source_domain)return false;continue;}
  if(!good(x,w))return false;
  const auto r=D::descend(x,w);if(r.pivot<0LL||r.pivot>3LL)return false;
  ++pivots[r.pivot];++count;
 }
 return count==6560LL&&pivots[0]==5832LL&&pivots[1]==648LL&&pivots[2]==72LL&&pivots[3]==8LL;
}
static_assert(named());
}
int main(){return named()&&census()&&D::RELEASE_HOLD&&!D::NATIVE_QUALIFIED&&!D::INDEPENDENT_PENCE?0:1;}
