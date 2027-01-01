/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "BIOFIZZ_VOXUM_CAT_LAB_R01.hpp"
// Qualification candidate; no independent or native approval implied.
namespace SWE::BIOFIZZ::VOXUM_CAT_QUALIFICATION_R02 {
namespace C=::SWE::BIOFIZZ::VOXUM_CAT_LAB_R01;
using C::I;using C::U;using C::Matrix;using C::Complex;using C::Status;
inline constexpr I LIMIT=2097152LL;
// Arbitrary caller-supplied matrix: check EVERY entry before any negation/product.
constexpr bool rank_one(const Matrix<4ULL>& m) noexcept {
 if(m.d<1LL||m.d>LIMIT)return false;
 for(U r=0ULL;r<4ULL;++r)for(U c=0ULL;c<4ULL;++c){
  const auto z=m.cell[r][c];
  if(z.r < -LIMIT||z.r>LIMIT||z.i < -LIMIT||z.i>LIMIT)return false;
 }
 I trace=0LL;
 for(U r=0ULL;r<4ULL;++r){
  trace+=m.cell[r][r].r;
  for(U c=0ULL;c<4ULL;++c){
   const auto x=m.cell[r][c],y=m.cell[c][r];
   if(x.r!=y.r||x.i!=-y.i)return false;
  }
 }
 if(trace!=m.d)return false;
 for(U r=0ULL;r<4ULL;++r)for(U c=0ULL;c<4ULL;++c){
  I re=0LL,im=0LL;
  for(U j=0ULL;j<4ULL;++j){
   const auto x=m.cell[r][j],y=m.cell[j][c];
   re+=x.r*y.r-x.i*y.i;im+=x.r*y.i+x.i*y.r;
  }
  const auto z=m.cell[r][c];
  if(re!=m.d*z.r||im!=m.d*z.i)return false;
 }
 return true;
}
// Source-bound literal symbolic matrix, not an invocation of the COMPACT candidate.
constexpr bool exact_joint(C::Overlap a,const Matrix<4ULL>& m) noexcept {
 if(!C::admit(a))return false;
 const I g=a.g,h=a.h,l=a.l,k=a.k,K=k*k,G=g*g+h*h,L=l*l;
 const Matrix<4ULL> expected{{
  {{K,0LL},{0LL,0LL},{k*g,k*h},{k*l,0LL}},
  {{0LL,0LL},{0LL,0LL},{0LL,0LL},{0LL,0LL}},
  {{k*g,-k*h},{0LL,0LL},{G,0LL},{g*l,-h*l}},
  {{k*l,0LL},{0LL,0LL},{g*l,h*l},{L,0LL}}
 },2LL*K};
 return m==expected;
}
// Full witness comparison with immutable R01 reference plus literal joint oracle.
constexpr Status verify(const C::RedB& b,const C::Input& in,const C::Witness& w) noexcept {
 C::Witness expected{};
 const auto st=C::evaluate(b,in,expected);
 if(st!=Status::candidate_only)return st;
 if(w.ground!=b||w.source!=in)return Status::reject_binding;
 if(!rank_one(w.joint)||!exact_joint(in.gamma,w.joint)||w!=expected)return Status::reject_content;
 return Status::candidate_only;
}
enum class Conditional {available,impossible,rejected};
// Impossible branch is not a missing observation. Never publish a default zero state.
constexpr Conditional conditional(const C::RedB& b,const C::Input& in,const C::Witness& w,
 U e,Matrix<2ULL>& out) noexcept {
 if(e>=2ULL||verify(b,in,w)!=Status::candidate_only)return Conditional::rejected;
 if(!w.outcome[e].defined)return Conditional::impossible;
 out=w.outcome[e].conditional;return Conditional::available;
}
inline constexpr bool NATIVE_QUALIFIED=false,RELEASE_HOLD=true;
}
