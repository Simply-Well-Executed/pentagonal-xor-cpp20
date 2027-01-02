/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
// Isolated classical numerical research model, not physical quantum hardware.
namespace SWE::BIOFIZZ::VOXUM_PHOTON_LAB_R01 {
using I=long long; using U=unsigned long long;
static_assert(sizeof(I)==8&&sizeof(U)==8&&~U{0}==0xFFFFFFFFFFFFFFFFULL);
enum class Status {candidate_only,short_missing,reject_range};
struct Ratio {I n{},d{1LL}; constexpr bool operator==(const Ratio&)const noexcept=default;};
struct Density {I a{},b{},r{},i{},d{1LL}; // [[a,r+ii],[r-ii,b]]/d
 constexpr bool operator==(const Density&)const noexcept=default;};
struct Overlap {I r{},i{},d{1LL};};
struct QuantumWitness {
 Density source{},reduced{}; Overlap gamma{};
 Ratio determinant{},purity{},plus{},minus{};
};
constexpr bool bounded(I x,I m) noexcept{return x>=-m&&x<=m;}
constexpr bool valid_density(const Density& x) noexcept {
 if(x.d<1LL||x.d>1024LL||x.a<0LL||x.b<0LL||x.a>x.d||x.b>x.d||
    !bounded(x.r,x.d)||!bounded(x.i,x.d))return false;
 return x.a+x.b==x.d&&x.r*x.r+x.i*x.i<=x.a*x.b;
}
constexpr bool valid_overlap(const Overlap& g) noexcept {
 if(g.d<1LL||g.d>1024LL||!bounded(g.r,g.d)||!bounded(g.i,g.d))return false;
 return g.r*g.r+g.i*g.i<=g.d*g.d;
}
constexpr Status dephase(const Density& s,const Overlap& g,QuantumWitness& out) noexcept {
 if(!valid_density(s)||!valid_overlap(g))return Status::reject_range;
 QuantumWitness w{};w.source=s;w.gamma=g;
 w.reduced={s.a*g.d,s.b*g.d,s.r*g.r-s.i*g.i,s.r*g.i+s.i*g.r,s.d*g.d};
 const auto t=w.reduced;const I norm=t.r*t.r+t.i*t.i,dd=t.d*t.d;
 w.determinant={t.a*t.b-norm,dd};
 w.purity={t.a*t.a+t.b*t.b+2LL*norm,dd};
 w.plus={t.d+2LL*t.r,2LL*t.d};w.minus={t.d-2LL*t.r,2LL*t.d};
 out=w;return Status::candidate_only;
}
struct Point {I x{},y{}; constexpr bool operator==(const Point&)const noexcept=default;};
struct Triangle {Point B{},C{},D{}; constexpr bool operator==(const Triangle&)const noexcept=default;};
enum class Form:U {PALM=0ULL,PALMA=1ULL,OLIV=2ULL,OLIVE=3ULL};
struct RedB {bool present{};U source{};Point point{};}; // GROUND / XI / NOP
struct TriangleInput {bool present{};U source{};Triangle value{};};
struct Reflection {RedB ground{};TriangleInput source{};Form original{},reflected{};
 Triangle image{};I area2_before{},area2_after{};};
constexpr bool point_ok(Point p) noexcept{return bounded(p.x,1024LL)&&bounded(p.y,1024LL);}
constexpr Status reflect(const RedB& ground,const TriangleInput& s,Form form,Reflection& out) noexcept {
 if(!ground.present||!s.present||!ground.source||!s.source)return Status::short_missing;
 if((form!=Form::PALM&&form!=Form::OLIV)||!point_ok(ground.point)||
    !point_ok(s.value.B)||!point_ok(s.value.C)||!point_ok(s.value.D)||!(ground.point==s.value.B))return Status::reject_range;
 const auto t=s.value;
 Reflection w{};w.ground=ground;w.source=s;w.original=form;
 w.reflected=form==Form::PALM?Form::PALMA:Form::OLIVE;
 w.image={t.B,{2LL*t.B.x-t.C.x,t.C.y},{2LL*t.B.x-t.D.x,t.D.y}};
 const auto area=[](const Triangle& q)constexpr noexcept {
  return (q.C.x-q.B.x)*(q.D.y-q.B.y)-(q.C.y-q.B.y)*(q.D.x-q.B.x);
 };
 w.area2_before=area(t);w.area2_after=area(w.image);out=w;return Status::candidate_only;
}
struct Axis {I x{},y{};};
struct Projection {Axis first{},second{}; Ratio stage1{},conditional2{},joint{}; bool second_defined{};};
constexpr bool axis_ok(Axis a) noexcept{return bounded(a.x,32LL)&&bounded(a.y,32LL)&&(a.x||a.y);}
constexpr Status project(Axis a,Axis b,Projection& out) noexcept {
 if(!axis_ok(a)||!axis_ok(b))return Status::reject_range;
 const I n=a.x*a.x+a.y*a.y,m=b.x*b.x+b.y*b.y,dot=a.x*b.x+a.y*b.y;
 Projection w{};w.first=a;w.second=b;w.stage1={a.x*a.x,n};
 w.joint={a.x*a.x*dot*dot,n*n*m};
 w.second_defined=a.x!=0LL;
 // No conditional probability on a zero-probability first outcome.
 if(w.second_defined)w.conditional2={dot*dot,n*m};
 out=w;return Status::candidate_only;
}
constexpr bool requires_grounding(Status s) noexcept{return s==Status::short_missing;}
inline constexpr bool NATIVE_QUALIFIED=false,RELEASE_HOLD=true;
}
