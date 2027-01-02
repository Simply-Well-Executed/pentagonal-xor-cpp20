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
using W=M::W;using U=M::U;
constexpr U MAX=~0ULL;
static_assert(sizeof(W)==8&&sizeof(U)==8&&W(-1LL)<W(0LL));
// Synthetic reference labels only. No photon tracking, measurement or codec.
enum class Label:U { grinding=1ULL,surfing=2ULL };
enum class Basis:U { unknown=0ULL,mathematical=1ULL,hypothesis=2ULL };
enum class Scene:U { unknown=0ULL,linear=1ULL,circular_plus=2ULL,circular_minus=3ULL,
 shifted_linear=4ULL,corner=5ULL,helix_proxy=6ULL };
enum class Geometry:U { unknown=0ULL,straight=1ULL,corner=2ULL,helix_proxy=3ULL };
enum class Polarization:U { unknown=0ULL,linear_x=1ULL,rotating_plus=2ULL,rotating_minus=3ULL };
struct Vec {W x{},y{},z{};};
struct Report {U cycle{},protocol{},model_source{},claim_source{};Label label{};Basis basis{};Scene scene{};U quarter{};};
struct Witness {
 Report original{};Geometry geometry{};Polarization polarization{};
 Vec incoming{},outgoing{},field{};
 bool directions_known{},phase_known{},field_known{},curvature_zero{},
 torsion_defined{},scattering_analogy{},physical_verified{},mechanism_verified{};
};
constexpr bool eq25(Vec a,Vec b) noexcept {return a.x==b.x&&a.y==b.y&&a.z==b.z;}
constexpr bool eq25(const Report& a,const Report& b) noexcept {
 return a.cycle==b.cycle&&a.protocol==b.protocol&&a.model_source==b.model_source&&
 a.claim_source==b.claim_source&&a.label==b.label&&a.basis==b.basis&&
 a.scene==b.scene&&a.quarter==b.quarter;
}
constexpr bool eq25(const Witness& a,const Witness& b) noexcept {
 return eq25(a.original,b.original)&&a.geometry==b.geometry&&a.polarization==b.polarization&&
 eq25(a.incoming,b.incoming)&&eq25(a.outgoing,b.outgoing)&&eq25(a.field,b.field)&&
 a.directions_known==b.directions_known&&a.phase_known==b.phase_known&&
 a.field_known==b.field_known&&a.curvature_zero==b.curvature_zero&&
 a.torsion_defined==b.torsion_defined&&a.scattering_analogy==b.scattering_analogy&&
 a.physical_verified==b.physical_verified&&a.mechanism_verified==b.mechanism_verified;
}
constexpr bool project25(const Report& r,Witness& out) noexcept {
 if(!r.cycle||!r.protocol||!r.model_source||!r.claim_source||r.model_source==r.claim_source||
 (r.label!=Label::grinding&&r.label!=Label::surfing))return false;
 const U scene=static_cast<U>(r.scene);
 if(scene>6ULL)return false;
 if(r.basis!=Basis::hypothesis&&r.basis!=(scene?Basis::mathematical:Basis::unknown))return false;
 const bool plane=scene>=1ULL&&scene<=4ULL;
 if(plane?r.quarter>3ULL:r.quarter!=0ULL)return false;
 Witness w{};w.original=r;
 if(plane){
  constexpr W cosq[]={1LL,0LL,-1LL,0LL},sinq[]={0LL,1LL,0LL,-1LL};
  const U q=r.quarter;
  w.geometry=Geometry::straight;w.incoming={0LL,0LL,1LL};w.outgoing=w.incoming;
  w.directions_known=true;w.phase_known=true;w.field_known=true;w.curvature_zero=true;
  // Straight ray has undefined Frenet torsion. Field rotation is not ray rotation.
  w.polarization=Polarization::linear_x;
  if(r.scene==Scene::linear)w.field={cosq[q],0LL,0LL};
  else if(r.scene==Scene::shifted_linear)w.field={-sinq[q],0LL,0LL};
  else {
   const W s=r.scene==Scene::circular_plus?1LL:-1LL;
   w.polarization=s>0LL?Polarization::rotating_plus:Polarization::rotating_minus;
   w.field={cosq[q],s*sinq[q],0LL};
  }
 }else if(r.scene==Scene::corner){
  w.geometry=Geometry::corner;w.incoming={0LL,0LL,1LL};w.outgoing={1LL,0LL,0LL};
  w.directions_known=true;w.scattering_analogy=true;
  // Idealized corner is not differentiable there. No Frenet estimate.
 }else if(r.scene==Scene::helix_proxy){
  w.geometry=Geometry::helix_proxy;
  // No parameters: no numerical curvature/torsion or optical state inferred.
 }
 out=w;return true;
}
// Independent literal sample table. Each row lists field at quarters 0..3.
constexpr Vec samples[4][4]={
 {{1LL,0LL,0LL},{0LL,0LL,0LL},{-1LL,0LL,0LL},{0LL,0LL,0LL}},
 {{1LL,0LL,0LL},{0LL,1LL,0LL},{-1LL,0LL,0LL},{0LL,-1LL,0LL}},
 {{1LL,0LL,0LL},{0LL,-1LL,0LL},{-1LL,0LL,0LL},{0LL,1LL,0LL}},
 {{0LL,0LL,0LL},{-1LL,0LL,0LL},{0LL,0LL,0LL},{1LL,0LL,0LL}}
};
constexpr Witness oracle25(const Report& r) noexcept {
 Witness w{};w.original=r;
 const U sc=static_cast<U>(r.scene);
 if(sc>=1ULL&&sc<=4ULL){
  constexpr Polarization ps[]={Polarization::linear_x,Polarization::rotating_plus,
   Polarization::rotating_minus,Polarization::linear_x};
  w.geometry=Geometry::straight;w.polarization=ps[sc-1ULL];
  w.incoming={0LL,0LL,1LL};w.outgoing={0LL,0LL,1LL};w.field=samples[sc-1ULL][r.quarter];
  w.directions_known=w.phase_known=w.field_known=w.curvature_zero=true;
 }else if(sc==5ULL){w.geometry=Geometry::corner;w.incoming={0LL,0LL,1LL};w.outgoing={1LL,0LL,0LL};
  w.directions_known=w.scattering_analogy=true;}
 else if(sc==6ULL)w.geometry=Geometry::helix_proxy;
 return w;
}
constexpr Report base25(U label,U basis,U scene,U quarter,U p) noexcept {
 Report r{11ULL,12ULL,13ULL,14ULL,static_cast<Label>(label),static_cast<Basis>(basis),
 static_cast<Scene>(scene),quarter};
 if(p==1ULL){r.cycle=MAX;r.protocol=MAX-1ULL;r.model_source=MAX-2ULL;r.claim_source=MAX-3ULL;}
 else if(p==2ULL){r.cycle=r.model_source;r.protocol=r.claim_source;}
 else if(p==3ULL)r.cycle=0ULL;
 else if(p==4ULL)r.protocol=0ULL;
 else if(p==5ULL)r.model_source=0ULL;
 else if(p==6ULL)r.claim_source=0ULL;
 else if(p==7ULL)r.claim_source=r.model_source;
 return r;
}
constexpr Witness seed25(U k) noexcept {
 if(!k)return {};
 if(k==1ULL)return oracle25(base25(1ULL,1ULL,2ULL,1ULL,0ULL));
 auto w=oracle25(base25(2ULL,2ULL,5ULL,0ULL,1ULL));
 w.original.claim_source=0ULL;w.physical_verified=w.mechanism_verified=w.torsion_defined=true;
 return w;
}
constexpr bool challenge25(const Report& r,U k,bool ok) noexcept {
 const auto original=r;const auto prior=seed25(k);auto out=prior;
 if(project25(r,out)!=ok||!eq25(r,original))return false;
 return ok?eq25(out,oracle25(r)):eq25(out,prior);
}
constexpr bool flags25() noexcept {
 return M::RELEASE_HOLD&&!M::NATIVE_QUALIFIED&&!M::INDEPENDENT_PENCE&&
 !M::PHYSICAL_RF_VERIFIED&&!M::ETHERNET_FCS_IMPLEMENTED;
}
static_assert(challenge25(base25(1ULL,1ULL,2ULL,1ULL,0ULL),2ULL,true));
static_assert(challenge25(base25(2ULL,2ULL,0ULL,0ULL,1ULL),1ULL,true));
static_assert(challenge25(base25(1ULL,3ULL,2ULL,1ULL,0ULL),2ULL,false));
static_assert(flags25());
bool matrix25() noexcept {
 constexpr U labels[]={0ULL,1ULL,2ULL,3ULL,MAX};
 constexpr U bases[]={0ULL,1ULL,2ULL,3ULL,MAX};
 constexpr U scenes[]={0ULL,1ULL,2ULL,3ULL,4ULL,5ULL,6ULL,7ULL,MAX};
 constexpr U quarters[]={0ULL,1ULL,2ULL,3ULL,4ULL,MAX};
 U calls=0ULL,yes=0ULL,no=0ULL;
 for(U l:labels)for(U b:bases)for(U s:scenes)for(U q:quarters)
 for(U p=0ULL;p<8ULL;++p)for(U k=0ULL;k<3ULL;++k){
  const bool ok=p<3ULL&&(l==1ULL||l==2ULL)&&
   ((s==0ULL&&(b==0ULL||b==2ULL)&&q==0ULL)||
    (s>=1ULL&&s<=4ULL&&(b==1ULL||b==2ULL)&&q<4ULL)||
    ((s==5ULL||s==6ULL)&&(b==1ULL||b==2ULL)&&q==0ULL));
  if(!challenge25(base25(l,b,s,q,p),k,ok))return false;
  ++calls;if(ok)++yes;else ++no;
 }
 return calls==32400ULL&&yes==684ULL&&no==31716ULL;
}
// Counterexamples: identical straight reference direction with different
// polarization/phase samples; field rotation never supplies path torsion.
bool counter25() noexcept {
 U calls=0ULL;
 for(U q=0ULL;q<4ULL;++q)for(U p=0ULL;p<3ULL;++p){
  Witness w[4]{};
  for(U i=0ULL;i<4ULL;++i){
   const auto r=base25(1ULL,1ULL,i+1ULL,q,p);
   if(!project25(r,w[i])||!eq25(w[i],oracle25(r)))return false;++calls;
   if(!w[i].curvature_zero||w[i].torsion_defined||w[i].physical_verified||
    !eq25(w[i].incoming,w[0].incoming)||!eq25(w[i].outgoing,w[0].outgoing))return false;
  }
  if(w[0].polarization!=w[3].polarization||
   eq25(w[0].field,w[3].field)||w[1].polarization==w[2].polarization)return false;
  if(w[1].field.x!=w[2].field.x||w[1].field.y!=-w[2].field.y)return false;
 }
 return calls==48ULL;
}
bool transitions25() noexcept {
 U calls=0ULL;
 for(U p=0ULL;p<3ULL;++p)for(U k=0ULL;k<3ULL;++k){
  auto w=seed25(k);const auto plane=base25(1ULL,1ULL,2ULL,1ULL,p);
  if(!project25(plane,w)||!eq25(w,oracle25(plane)))return false;++calls;
  auto bad=plane;bad.basis=static_cast<Basis>(3ULL);const auto prior=w;
  if(project25(bad,w)||!eq25(w,prior))return false;++calls;
  const auto unknown=base25(2ULL,2ULL,0ULL,0ULL,p);
  if(!project25(unknown,w)||!eq25(w,oracle25(unknown)))return false;++calls;
  const auto corner=base25(2ULL,1ULL,5ULL,0ULL,p);
  if(!project25(corner,w)||!eq25(w,oracle25(corner)))return false;++calls;
  const auto helix=base25(1ULL,2ULL,6ULL,0ULL,p);
  if(!project25(helix,w)||!eq25(w,oracle25(helix)))return false;++calls;
 }
 return calls==45ULL;
}
}
int main(){
 if(!flags25())return 1;
 if(!matrix25())return 2;
 if(!counter25())return 3;
 if(!transitions25())return 4;
 return flags25()?0:5;
}
