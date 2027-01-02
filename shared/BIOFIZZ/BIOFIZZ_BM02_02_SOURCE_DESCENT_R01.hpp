/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "BIOFIZZ_BM02_02_TENSOR_PHASE_R01.hpp"
namespace SWE::BIOFIZZ::BM02_02_SOURCE_DESCENT_R01 {
namespace R=BM02_02_TENSOR_PHASE_R01;
using W=R::W;using U=unsigned long long;using Q=R::Q;using C=R::C;
static_assert(sizeof(W)==8&&sizeof(U)==8);
enum class Status:W { source_domain,source_normalization,matrix_domain,discrepancy,candidate_only };
struct Report {
 Status status{Status::source_domain};
 W pivot{-1LL}; U seal_mask{},hermitian_mask{},minor_mask{},anchor_mask{};
 bool trace_mismatch{},source_mismatch{};
};
namespace detail {
constexpr Q add(Q x,Q y) noexcept {return {x.a+y.a,x.b+y.b};}
constexpr Q sub(Q x,Q y) noexcept {return {x.a-y.a,x.b-y.b};}
constexpr Q mul(Q x,Q y) noexcept {return {x.a*y.a+2LL*x.b*y.b,x.a*y.b+x.b*y.a};}
constexpr C add(C x,C y) noexcept {return {add(x.re,y.re),add(x.im,y.im)};}
constexpr C sub(C x,C y) noexcept {return {sub(x.re,y.re),sub(x.im,y.im)};}
constexpr C conj(C x) noexcept {return {x.re,{-x.im.a,-x.im.b}};}
constexpr C mul(C x,C y) noexcept {
 return {sub(mul(x.re,y.re),mul(x.im,y.im)),add(mul(x.re,y.im),mul(x.im,y.re))};
}
constexpr bool within(Q x,W a,W b) noexcept {
 return x.a>=-a&&x.a<=a&&x.b>=-b&&x.b<=b;
}
constexpr bool within(C x,W a,W b) noexcept {return within(x.re,a,b)&&within(x.im,a,b);}
}
// Externally bound SOURCE is mandatory. All fractions remain equations;
// no divide, square root evaluation, recovery guess or candidate repair.
constexpr Report descend(const R::Input& source,const R::Witness& w) noexcept {
 Report r{};
 if(source.denominator<1LL||source.denominator>96LL)return r;
 for(W i=0LL;i<4LL;++i)if(!detail::within(source.z[i],2LL,2LL))return r;
 Q total{};
 for(W i=0LL;i<4LL;++i){
  total=detail::add(total,detail::mul(source.z[i],detail::conj(source.z[i])).re);
  if(r.pivot<0LL&&!R::same(source.z[i],C{}))r.pivot=i;
 }
 if(r.pivot<0LL||!R::same(total,Q{source.denominator,0LL})){
  r.status=Status::source_normalization;return r;
 }
 const auto& m=w.joint;
 for(W i=0LL;i<4LL;++i)for(W j=0LL;j<4LL;++j)
  if(!detail::within(m[i][j],24LL,16LL)){r.status=Status::matrix_domain;return r;}
 const W p=r.pivot;
 // 5: aggregate SEAL equations, from partial trace and phase cells.
 const C u=detail::add(m[0][0],m[1][1]),v=detail::add(m[2][2],m[3][3]);
 const C b=detail::add(m[0][2],m[1][3]),c=detail::add(m[2][0],m[3][1]);
 const C det=detail::sub(detail::mul(u,v),detail::mul(b,c));
 const Q xx=detail::add(m[0][3].re,m[1][2].re);
 const Q xy=detail::sub(m[1][2].im,m[0][3].im);
 if(!R::same(det,C{w.det_squared,{}}))r.seal_mask|=1ULL;
 if(w.separable!=R::same(det,C{}))r.seal_mask|=2ULL;
 if(!R::same(w.xx,detail::add(xx,xx)))r.seal_mask|=4ULL;
 if(!R::same(w.xy,detail::add(xy,xy)))r.seal_mask|=8ULL;
 // 4/3: all 16 Hermitian and pivot-minor equations; trace separately.
 C trace{};
 for(W i=0LL;i<4LL;++i){
  trace=detail::add(trace,m[i][i]);
  for(W j=0LL;j<4LL;++j){
   const U bit=1ULL<<static_cast<U>(4LL*i+j);
   if(!R::same(m[i][j],detail::conj(m[j][i])))r.hermitian_mask|=bit;
   if(!R::same(detail::mul(m[p][p],m[i][j]),detail::mul(m[i][p],m[p][j])))r.minor_mask|=bit;
  }
 }
 r.trace_mismatch=!R::same(trace,C{{source.denominator,0LL},{}});
 // 2/1: column equation and exact source identity, not physical ray equality.
 for(W i=0LL;i<4LL;++i)
  if(!R::same(m[i][p],detail::mul(source.z[i],detail::conj(source.z[p]))))
   r.anchor_mask|=1ULL<<static_cast<U>(i);
 r.source_mismatch=!R::same(source,w.source);
 r.status=(r.seal_mask||r.hermitian_mask||r.minor_mask||r.anchor_mask||
           r.trace_mismatch||r.source_mismatch)?Status::discrepancy:Status::candidate_only;
 return r;
}
inline constexpr bool NATIVE_QUALIFIED=false,INDEPENDENT_PENCE=false,RELEASE_HOLD=true;
}
