/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "BIOFIZZ_BM02_02_DUPLO_R01.hpp"
namespace SWE::BIOFIZZ::BM02_02_DUPLEX_DISTURBED_R01 {
namespace P=BM02_02_DUPLO_R01;namespace D=P::D;namespace R=P::R;namespace L=P::L;
using W=P::W;using U=P::U;using C=R::C;using Q=R::Q;
enum class Status:W { pair_rejected,residual_mismatch,no_disturbance,disturbed_candidate };
struct Equation { C clean{},a{},b{},both{},interaction{}; };
struct Report {
 Status status{Status::pair_rejected}; P::Report routes{};
 R::Witness disturbed{}; Equation eq[L::EQUATIONS]{};
 U failed{},nonzero_interaction{},hidden_interaction{};
};
namespace detail {
constexpr U bit(W e) noexcept {return 1ULL<<static_cast<U>(e);}
constexpr C real(Q x) noexcept {return {x,{}};}
constexpr void residual(const R::Input& source,const R::Witness& w,W p,C (&out)[L::EQUATIONS]) noexcept {
 // Internal only: source, cells and frozen metadata admitted by DUPLO.
 namespace A=D::detail;
 const auto& m=w.joint;
 const C u=A::add(m[0][0],m[1][1]),v=A::add(m[2][2],m[3][3]);
 const C b=A::add(m[0][2],m[1][3]),c=A::add(m[2][0],m[3][1]);
 const C d=A::sub(A::mul(u,v),A::mul(b,c));
 out[0]=A::sub(d,real(w.det_squared));
 out[1]=real({w.separable!=R::same(d,C{})?1LL:0LL,0LL}); // Boolean equation only
 const Q xx=A::add(m[0][3].re,m[1][2].re),xy=A::sub(m[1][2].im,m[0][3].im);
 out[2]=real(A::sub(A::add(xx,xx),w.xx));out[3]=real(A::sub(A::add(xy,xy),w.xy));
 C trace{};
 for(W i=0LL;i<4LL;++i){
  trace=A::add(trace,m[i][i]);
  for(W j=0LL;j<4LL;++j){
   const W k=4LL*i+j;
   out[4LL+k]=A::sub(m[i][j],A::conj(m[j][i]));
   out[20LL+k]=A::sub(A::mul(m[p][p],m[i][j]),A::mul(m[i][p],m[p][j]));
  }
  out[36LL+i]=A::sub(m[i][p],A::mul(source.z[i],A::conj(source.z[p])));
 }
 out[40]=A::sub(trace,real({source.denominator,0LL}));
}
constexpr U mask(const C (&x)[L::EQUATIONS]) noexcept {
 U f=0ULL;for(W e=0LL;e<L::EQUATIONS;++e)if(!R::same(x[e],C{}))f|=bit(e);return f;
}
}
constexpr Report duplex(const R::Input& source,const R::Witness& base,
 const R::Witness& observed,W a,W b) noexcept {
 Report r{};r.routes=P::duplo(source,base,observed,a,b);
 if(r.routes.status!=P::Status::candidate_only)return r;
 const auto d=D::descend(source,base);const W p=d.pivot;
 if(d.status!=D::Status::candidate_only||p<0LL||p>3LL){r.status=Status::residual_mismatch;return r;}
 R::Witness x=base,y=base;
 P::detail::copy_cell(x,observed,a);P::detail::copy_cell(y,observed,b);
 C c0[L::EQUATIONS]{},ca[L::EQUATIONS]{},cb[L::EQUATIONS]{},cab[L::EQUATIONS]{};
 detail::residual(source,base,p,c0);detail::residual(source,x,p,ca);
 detail::residual(source,y,p,cb);detail::residual(source,observed,p,cab);
 const auto& ab=r.routes.ab;
 if(detail::mask(c0)!=ab.clean||detail::mask(ca)!=ab.first_only||
    detail::mask(cb)!=ab.second_only||detail::mask(cab)!=ab.both){
  r.status=Status::residual_mismatch;return r;
 }
 r.failed=ab.both;
 for(W e=0LL;e<L::EQUATIONS;++e){
  const C j=D::detail::add(D::detail::sub(D::detail::sub(cab[e],ca[e]),cb[e]),c0[e]);
  r.eq[e]={c0[e],ca[e],cb[e],cab[e],j};
  if(!R::same(j,C{})){
   r.nonzero_interaction|=detail::bit(e);
   if(e!=1LL&&r.routes.interaction[e]==0LL)r.hidden_interaction|=detail::bit(e);
  }
 }
 if(!r.failed){r.status=Status::no_disturbance;return r;}
 // Only the jointly disturbed witness is the result of this diagnostic.
 // It is retained exactly, not repaired or accepted for release.
 r.disturbed=observed;r.status=Status::disturbed_candidate;return r;
}
inline constexpr bool NATIVE_QUALIFIED=false,INDEPENDENT_PENCE=false,RELEASE_HOLD=true;
}
