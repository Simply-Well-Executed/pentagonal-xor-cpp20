/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
// Exact, bounded Cartesian algebra; no standard-library dependency.
namespace SWE::VECTORLONGA_R11 {
using I=long long;using U=unsigned long long;
static_assert(sizeof(I)==8&&sizeof(U)==8);
inline constexpr I limit=1000000;
enum class Status:unsigned {PASS,REJECTED,HOLD};
struct Vec {I x[3]{};};
struct RationalVector {Vec n{};U d{};};
struct Scalar {I n{};U d{};};
struct Operand {U source{},frame{},unit{};RationalVector value{};};
constexpr bool same(Vec a,Vec b) noexcept {
 for(unsigned i=0;i<3;++i)if(a.x[i]!=b.x[i])return false;
 return true;
}
constexpr bool same(RationalVector a,RationalVector b) noexcept {return a.d==b.d&&same(a.n,b.n);}
constexpr bool same(Scalar a,Scalar b) noexcept {return a.n==b.n&&a.d==b.d;}
constexpr bool valid(const Operand& a) noexcept {
 if(!a.source||!a.frame||!a.unit||!a.value.d||a.value.d>static_cast<U>(limit))return false;
 for(unsigned i=0;i<3;++i)if(a.value.n.x[i]<-limit||a.value.n.x[i]>limit)return false;
 return true;
}
// Internal kernels only: call with bounded inputs as used by evaluate.
// First-level cross <=2e12; nested cross <=4e18; dot*component <=3e18.
// Two expanded terms or scalar triple <=6e18; denominator <=1e18.
namespace detail {
constexpr I dot(Vec a,Vec b) noexcept {
 I n=0;for(unsigned i=0;i<3;++i)n+=a.x[i]*b.x[i];return n;
}
constexpr Vec cross(Vec a,Vec b) noexcept {
 return {{a.x[1]*b.x[2]-a.x[2]*b.x[1],a.x[2]*b.x[0]-a.x[0]*b.x[2],a.x[0]*b.x[1]-a.x[1]*b.x[0]}};
}
}
struct Report {
 Operand a{},b{},c{};I multiplier{};
 RationalVector sum{},difference{},scaled{},cross_ab{},nested{},expanded{},other_association{};
 Scalar dot_ab{},norm_a_squared{},norm_b_squared{},scalar_triple{},cyclic_triple{};
 Scalar projection_coefficient{};bool projection_defined{},associative_in_case{};
};
// All operands share a declared right-handed Cartesian frame and unit.
// Dot/norm/cross have unit power 2, triple products power 3, projection
// coefficient is dimensionless. Norm is the symbolic sqrt of norm_squared.
constexpr Status evaluate(const Operand& a,const Operand& b,const Operand& c,I scale,Report& out) noexcept {
 if(!valid(a)||!valid(b)||!valid(c)||a.frame!=b.frame||a.frame!=c.frame||
 a.unit!=b.unit||a.unit!=c.unit||scale<-limit||scale>limit)return Status::REJECTED;
 Report z{};z.a=a;z.b=b;z.c=c;z.multiplier=scale;
 const auto x=a.value.n,y=b.value.n,w=c.value.n;
 const U da=a.value.d,db=b.value.d,dc=c.value.d,ab=da*db,abc=ab*dc;
 const I xy=detail::dot(x,y),xw=detail::dot(x,w),yy=detail::dot(y,y);
 z.sum.d=z.difference.d=z.cross_ab.d=ab;z.scaled.d=da;
 for(unsigned i=0;i<3;++i){
  z.sum.n.x[i]=x.x[i]*static_cast<I>(db)+y.x[i]*static_cast<I>(da);
  z.difference.n.x[i]=x.x[i]*static_cast<I>(db)-y.x[i]*static_cast<I>(da);
  z.scaled.n.x[i]=x.x[i]*scale;
  z.expanded.n.x[i]=y.x[i]*xw-w.x[i]*xy;
 }
 z.dot_ab={xy,ab};z.norm_a_squared={detail::dot(x,x),da*da};z.norm_b_squared={yy,db*db};
 const auto bc=detail::cross(y,w),cross_ab=detail::cross(x,y);
 z.cross_ab.n=cross_ab;z.nested={detail::cross(x,bc),abc};z.expanded.d=abc;
 z.other_association={detail::cross(cross_ab,w),abc};
 z.scalar_triple={detail::dot(x,bc),abc};z.cyclic_triple={detail::dot(w,cross_ab),abc};
 if(!same(z.nested,z.expanded)||!same(z.scalar_triple,z.cyclic_triple)||
 detail::dot(x,cross_ab)||detail::dot(y,cross_ab))return Status::HOLD;
 z.associative_in_case=same(z.nested,z.other_association);
 z.projection_defined=yy!=0;
 if(z.projection_defined)z.projection_coefficient={xy*static_cast<I>(db),static_cast<U>(yy)*da};
 out=z;return Status::PASS;
}
// Canonical receipt reconstruction. No authority or cryptographic claim.
constexpr bool audit(const Report& r) noexcept {
 Report z{};if(evaluate(r.a,r.b,r.c,r.multiplier,z)!=Status::PASS)return false;
 return same(z.sum,r.sum)&&same(z.difference,r.difference)&&same(z.scaled,r.scaled)&&
 same(z.cross_ab,r.cross_ab)&&same(z.nested,r.nested)&&same(z.expanded,r.expanded)&&
 same(z.other_association,r.other_association)&&same(z.dot_ab,r.dot_ab)&&
 same(z.norm_a_squared,r.norm_a_squared)&&same(z.norm_b_squared,r.norm_b_squared)&&
 same(z.scalar_triple,r.scalar_triple)&&same(z.cyclic_triple,r.cyclic_triple)&&
 same(z.projection_coefficient,r.projection_coefficient)&&
 z.projection_defined==r.projection_defined&&z.associative_in_case==r.associative_in_case;
}
// Six LONGA lane positions remain X1,Y1,X2,Y3,Q,R. Explicit selection
// of three distinct slots; never infer X/Y/Z from their historical labels.
struct Six {U source{},frame{},unit{};Scalar lane[6]{};};
struct Mapping {unsigned axis[3]{};};
struct Selection {Six source{};Mapping mapping{};Operand selected{};};
constexpr U gcd(U a,U b) noexcept {while(b){const U r=a%b;a=b;b=r;}return a;}
constexpr bool select(const Six& s,Mapping map,Selection& out) noexcept {
 if(!s.source||!s.frame||!s.unit)return false;
 for(unsigned i=0;i<6;++i)if(!s.lane[i].d||s.lane[i].d>static_cast<U>(limit)||
 s.lane[i].n<-limit||s.lane[i].n>limit)return false;
 U den=1;
 for(unsigned i=0;i<3;++i){
  const unsigned k=map.axis[i];if(k>=6)return false;
  for(unsigned j=0;j<i;++j)if(map.axis[j]==k)return false;
  const U d=s.lane[k].d;den=(den/gcd(den,d))*d;
  if(den>static_cast<U>(limit))return false;
 }
 Selection z{};z.source=s;z.mapping=map;z.selected={s.source,s.frame,s.unit,{{},den}};
 for(unsigned i=0;i<3;++i){
  const auto q=s.lane[map.axis[i]];
  z.selected.value.n.x[i]=q.n*static_cast<I>(den/q.d);
 }
 if(!valid(z.selected))return false;
 out=z;return true;
}
inline constexpr bool ACCEPTED=false,RELEASE_HOLD=true;
}
