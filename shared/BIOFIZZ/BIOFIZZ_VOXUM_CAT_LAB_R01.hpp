/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
// Isolated classical numerical LAB; no quantum hardware or real capture.
namespace SWE::BIOFIZZ::VOXUM_CAT_LAB_R01 {
using I=long long;using U=unsigned long long;
static_assert(sizeof(I)==8&&sizeof(U)==8&&~U{0}==0xFFFFFFFFFFFFFFFFULL);
enum class Status {candidate_only,short_missing,reject_range,reject_binding,reject_content};
enum class Form:U {PALM,PALMA,OLIV,OLIVE};
struct Complex {I r{},i{};constexpr bool operator==(const Complex&)const noexcept=default;};
struct Ratio {I n{},d{1LL};constexpr bool operator==(const Ratio&)const noexcept=default;};
template<U N> struct Matrix {
 Complex cell[N][N]{};I d{1LL};
 constexpr bool operator==(const Matrix&)const noexcept=default;
};
struct Overlap {I g{},h{},l{},k{1LL};constexpr bool operator==(const Overlap&)const noexcept=default;};
struct RedB {bool present{};U source{},run{};constexpr bool operator==(const RedB&)const noexcept=default;};
struct Input {bool present{};U source{},run{};Overlap gamma{};constexpr bool operator==(const Input&)const noexcept=default;};
struct Branch {
 Ratio probability{};Matrix<2ULL> block{},conditional{};bool defined{};
 constexpr bool operator==(const Branch&)const noexcept=default;
};
struct Witness {
 RedB ground{};Input source{};Matrix<4ULL> joint{};Matrix<2ULL> system{},environment{};
 Branch outcome[2]{};Ratio joint_purity{},system_purity{},environment_purity{},x_plus{},y_plus{},visibility2{},distinguishability2{};
 constexpr bool operator==(const Witness&)const noexcept=default;
};
namespace detail {
// Internal helpers for admitted operands only; not arbitrary I64 algebra.
constexpr Complex add(Complex x,Complex y) noexcept{return {x.r+y.r,x.i+y.i};}
constexpr Complex outer(Complex x,Complex y) noexcept{return {x.r*y.r+x.i*y.i,x.i*y.r-x.r*y.i};}
constexpr I norm(Complex x) noexcept{return x.r*x.r+x.i*x.i;}
template<U N> constexpr Ratio purity(const Matrix<N>& m) noexcept {
 I n=0LL;for(U r=0ULL;r<N;++r)for(U c=0ULL;c<N;++c)n+=norm(m.cell[r][c]);
 return {n,m.d*m.d};
}
constexpr bool bounded(I v,I k) noexcept{return v>=-k&&v<=k;}
}
constexpr bool admit(Overlap a) noexcept {
 if(a.k<1LL||a.k>1024LL)return false;
 if(!detail::bounded(a.g,a.k)||!detail::bounded(a.h,a.k)||!detail::bounded(a.l,a.k))return false;
 return a.g*a.g+a.h*a.h+a.l*a.l==a.k*a.k;
}
constexpr Status evaluate(const RedB& b,const Input& in,Witness& out) noexcept {
 if(!b.present||!in.present||!b.source||!in.source||!b.run||!in.run)return Status::short_missing;
 if(b.run!=in.run)return Status::reject_binding;
 if(!admit(in.gamma))return Status::reject_range;
 const auto a=in.gamma;const I k=a.k,D=2LL*k*k;
 const Complex v[4]={{k,0LL},{0LL,0LL},{a.g,-a.h},{a.l,0LL}};
 Witness w{};w.ground=b;w.source=in;
 w.joint.d=D;w.system.d=D;w.environment.d=D;
 for(U r=0ULL;r<4ULL;++r)for(U c=0ULL;c<4ULL;++c)
  w.joint.cell[r][c]=detail::outer(v[r],v[c]);
 for(U s=0ULL;s<2ULL;++s)for(U t=0ULL;t<2ULL;++t){
  w.system.cell[s][t]=detail::add(w.joint.cell[2ULL*s][2ULL*t],w.joint.cell[2ULL*s+1ULL][2ULL*t+1ULL]);
  w.environment.cell[s][t]=detail::add(w.joint.cell[s][t],w.joint.cell[2ULL+s][2ULL+t]);
 }
 for(U e=0ULL;e<2ULL;++e){
  auto& q=w.outcome[e];q.block.d=D;
  for(U s=0ULL;s<2ULL;++s)for(U t=0ULL;t<2ULL;++t)
   q.block.cell[s][t]=w.joint.cell[2ULL*s+e][2ULL*t+e];
  const I n=q.block.cell[0][0].r+q.block.cell[1][1].r;
  q.probability={n,D};q.defined=n!=0LL;
  if(q.defined){q.conditional=q.block;q.conditional.d=n;}
 }
 w.joint_purity=detail::purity(w.joint);w.system_purity=detail::purity(w.system);
 w.environment_purity=detail::purity(w.environment);
 const auto z=w.system.cell[0][1];
 w.x_plus={D+2LL*z.r,2LL*D};w.y_plus={D-2LL*z.i,2LL*D};
 w.visibility2={a.g*a.g+a.h*a.h,k*k};w.distinguishability2={a.l*a.l,k*k};
 out=w;return Status::candidate_only;
}
// Synthetic receipt history only, separate from derived quantum values.
// Missing records retain raw fields; equality is fieldwise, never padding.
struct Record {
 U run{},sequence{},source{},role{};Form form{};bool present{};
 I real{},imag{};U discrepancy{};
 constexpr bool operator==(const Record&)const noexcept=default;
};
struct History {Record item[44]{};constexpr bool operator==(const History&)const noexcept=default;};
namespace detail {
inline constexpr U route[11]={0ULL,5ULL,6ULL,1ULL,2ULL,7ULL,8ULL,3ULL,4ULL,9ULL,10ULL};
constexpr bool anchor(const RedB& b) noexcept{return b.present&&b.source&&b.run;}
constexpr bool shape(const RedB& b,const Record& r,U i) noexcept {
 return r.run==b.run&&r.sequence==i+1ULL&&r.source&&r.role==i%11ULL&&static_cast<U>(r.form)<4ULL;
}
constexpr U address(U j,U steps,bool reverse) noexcept {
 const U p=steps%11ULL,phase=reverse?(11ULL-p)%11ULL:p;
 return 11ULL*(j/11ULL)+route[(j%11ULL+phase)%11ULL];
}
}
constexpr Status reorder(const RedB& b,const History& canonical,U steps,bool reverse,History& out) noexcept {
 if(!detail::anchor(b))return Status::short_missing;
 for(U i=0ULL;i<44ULL;++i)if(!detail::shape(b,canonical.item[i],i))return Status::reject_binding;
 History w{};for(U j=0ULL;j<44ULL;++j)w.item[j]=canonical.item[detail::address(j,steps,reverse)];
 out=w;return Status::candidate_only;
}
constexpr Status restore(const RedB& b,const History& view,U steps,bool reverse,History& out) noexcept {
 if(!detail::anchor(b))return Status::short_missing;
 History w{};
 for(U j=0ULL;j<44ULL;++j){
  const U i=detail::address(j,steps,reverse);
  if(!detail::shape(b,view.item[j],i))return Status::reject_binding;
  w.item[i]=view.item[j];
 }
 out=w;return Status::candidate_only;
}
constexpr Status audit(const RedB& b,const History& expected,const History& observed) noexcept {
 if(!detail::anchor(b))return Status::short_missing;
 for(U i=0ULL;i<44ULL;++i)
  if(!detail::shape(b,expected.item[i],i)||!detail::shape(b,observed.item[i],i))return Status::reject_binding;
 for(U i=0ULL;i<44ULL;++i)if(!(expected.item[i]==observed.item[i]))return Status::reject_content;
 for(U i=0ULL;i<44ULL;++i)if(!observed.item[i].present)return Status::short_missing;
 return Status::candidate_only; // content matches trusted supplied expectation; not release
}
constexpr bool requires_grounding(Status s) noexcept{return s==Status::short_missing;}
inline constexpr bool NATIVE_QUALIFIED=false,RELEASE_HOLD=true;
}
