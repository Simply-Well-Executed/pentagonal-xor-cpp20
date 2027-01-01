/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "BIOFIZZ_VOXUM_CAT_LAB_R01.hpp"
// Separate numerical candidate, not a replacement of R01 or the qualification oracle.
namespace SWE::BIOFIZZ::VOXUM_CAT_JUT_COMPACT_R01 {
namespace C=::SWE::BIOFIZZ::VOXUM_CAT_LAB_R01;
using C::I;using C::U;using C::Matrix;using C::Complex;using C::Status;
namespace detail {
constexpr Status preflight(const C::RedB& b,const C::Input& in) noexcept {
 if(!b.present||!in.present||!b.source||!in.source||!b.run||!in.run)return Status::short_missing;
 if(b.run!=in.run)return Status::reject_binding;
 return C::admit(in.gamma)?Status::candidate_only:Status::reject_range;
}
struct Terms {
 I K{},G{},L{},D{};Complex R{},T{};
};
// Called only after preflight, preserving signed h and l.
constexpr Terms terms(C::Overlap a) noexcept {
 const I K=a.k*a.k,G=a.g*a.g+a.h*a.h,L=a.l*a.l;
 return {K,G,L,2LL*K,{a.k*a.g,a.k*a.h},{a.g*a.l,-a.h*a.l}};
}
constexpr Complex conjugate(Complex z) noexcept{return {z.r,-z.i};}
constexpr Matrix<2ULL> system(const Terms& q) noexcept {
 return {{{{q.K,0LL},q.R},{conjugate(q.R),{q.K,0LL}}},q.D};
}
constexpr Matrix<2ULL> environment(const Terms& q) noexcept {
 return {{{{q.K+q.G,0LL},q.T},{conjugate(q.T),{q.L,0LL}}},q.D};
}
}
struct Reduced {
 C::RedB ground{};C::Input source{};Matrix<2ULL> system{},environment{};
 constexpr bool operator==(const Reduced&)const noexcept=default;
};
// No 4x4 joint matrix constructed on this path.
constexpr Status reduce(const C::RedB& b,const C::Input& in,Reduced& out) noexcept {
 const auto st=detail::preflight(b,in);if(st!=Status::candidate_only)return st;
 const auto q=detail::terms(in.gamma);
 const Reduced w{b,in,detail::system(q),detail::environment(q)};
 out=w;return Status::candidate_only;
}
// Full materialization on demand, preserving the exact unreduced R01 representation.
constexpr Status evaluate(const C::RedB& b,const C::Input& in,C::Witness& out) noexcept {
 const auto st=detail::preflight(b,in);if(st!=Status::candidate_only)return st;
 const auto q=detail::terms(in.gamma);const I D=q.D,K=q.K,G=q.G,L=q.L;
 const Complex Z{},R=q.R,T=q.T,A{in.gamma.k*in.gamma.l,0LL};
 C::Witness w{};w.ground=b;w.source=in;
 w.joint={{{{K,0LL},Z,R,A},{Z,Z,Z,Z},
  {detail::conjugate(R),Z,{G,0LL},T},{A,Z,detail::conjugate(T),{L,0LL}}},D};
 w.system=detail::system(q);w.environment=detail::environment(q);
 w.outcome[0].block={{{{K,0LL},R},{detail::conjugate(R),{G,0LL}}},D};
 w.outcome[1].block={{{Z,Z},{Z,{L,0LL}}},D};
 for(U e=0ULL;e<2ULL;++e){
  auto& o=w.outcome[e];const I n=e==0ULL?K+G:L;
  o.probability={n,D};o.defined=n!=0LL;
  if(o.defined){o.conditional=o.block;o.conditional.d=n;}
 }
 const I dd=D*D,pp=2LL*K*(K+G);
 w.joint_purity={dd,dd};w.system_purity={pp,dd};w.environment_purity={pp,dd};
 w.x_plus={D+2LL*R.r,2LL*D};w.y_plus={D-2LL*R.i,2LL*D};
 w.visibility2={G,K};w.distinguishability2={L,K};
 out=w;return Status::candidate_only;
}
// Read-only local XI storage view; no synthetic evidence regenerated from arithmetic.
// Check complete canonical shape, then copy one record; candidate is addressing only.
constexpr Status read_record(const C::RedB& b,const C::History& h,U slot,U steps,bool reverse,C::Record& out) noexcept {
 if(!b.present||!b.source||!b.run)return Status::short_missing;
 if(slot>=44ULL)return Status::reject_range;
 for(U i=0ULL;i<44ULL;++i){
  const auto& r=h.item[i];
  if(r.run!=b.run||r.sequence!=i+1ULL||!r.source||r.role!=i%11ULL||static_cast<U>(r.form)>=4ULL)
   return Status::reject_binding;
 }
 constexpr U route[11]={0ULL,5ULL,6ULL,1ULL,2ULL,7ULL,8ULL,3ULL,4ULL,9ULL,10ULL};
 const U p=steps%11ULL,phase=reverse?(11ULL-p)%11ULL:p;
 const U j=11ULL*(slot/11ULL)+route[(slot%11ULL+phase)%11ULL];
 out=h.item[j];return Status::candidate_only;
}
inline constexpr bool NATIVE_QUALIFIED=false,RELEASE_HOLD=true;
}
