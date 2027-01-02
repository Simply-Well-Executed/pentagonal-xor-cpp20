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
using U=M::U;using W=M::W;
constexpr U MAX=~0ULL;constexpr W HI=9223372036854775807LL,LO=-HI-1LL;
static_assert(sizeof(U)==8&&sizeof(W)==8&&W(-1LL)<W(0LL));
// Frozen source excerpt, not an independently measured result or a new vote.
constexpr char historical37[]=
"COIL=64; Force_N=8; Stiffness_N_per_mm=2; Contact_percent=25;\n"
"Diamond_area_mm2=6144; Displacement_mm=4; Pressure_kPa=5.208333333333333;\n"
"Energy_mJ=16; Curvature_per_mm=0.015575512220320572;\n"
"Torsion_per_mm=-0.0008779507487060021; Review=YES; Native=NOT_TESTED; RELEASE HOLD.";
constexpr char inventory_blob37[]="5a5833fedc15ee160ac01b381c5e913505b9b4be";
// Exact selected-anchor validation, not a general elastic or helix evaluator.
// Roles c,F,k,contact percent,winding,nominal pitch,turn count: bits 1..64.
// Model context always present; bit 128 denotes conditional model dependency.
constexpr W selected[]={64LL,8LL,2LL,25LL,-1LL,24LL,3LL};
enum class State:U { absent,available,unknown,unit_hold };
enum class Units:U { unknown,compatible,incompatible };
struct Rat {W n{},d{};};
struct Quantity {Rat value{};U deps{};State state{};};
// Symbolic (a*pi^power)/(b*pi^2+d), no numeric pi or approximation.
struct Symbolic {W a{},b{},d{};U power{},deps{};State state{};};
struct Report {U cycle{},protocol{},historical_source{},model_source{},known{};
 W raw[7]{};Units units{};};
struct Witness {Report original{};Quantity scale{},height{},area{},contact{},force{},displacement{},
 restoring{},pressure_kpa{},energy_mj{},winding{},pitch{},b_times_pi{};
 Symbolic curvature{},torsion{};
 bool physical_verified{},sensory_verified{},independent_approval{},release_authority{};
};
constexpr bool eq37(Rat a,Rat b) noexcept {return a.n==b.n&&a.d==b.d;}
constexpr bool eq37(Quantity a,Quantity b) noexcept {
 return eq37(a.value,b.value)&&a.deps==b.deps&&a.state==b.state;
}
constexpr bool eq37(Symbolic a,Symbolic b) noexcept {
 return a.a==b.a&&a.b==b.b&&a.d==b.d&&a.power==b.power&&a.deps==b.deps&&a.state==b.state;
}
constexpr bool eq37(const Report& a,const Report& b) noexcept {
 for(U i=0ULL;i<7ULL;++i)if(a.raw[i]!=b.raw[i])return false;
 return a.cycle==b.cycle&&a.protocol==b.protocol&&a.historical_source==b.historical_source&&
 a.model_source==b.model_source&&a.known==b.known&&a.units==b.units;
}
constexpr bool eq37(const Witness& a,const Witness& b) noexcept {
 return eq37(a.original,b.original)&&eq37(a.scale,b.scale)&&eq37(a.height,b.height)&&
 eq37(a.area,b.area)&&eq37(a.contact,b.contact)&&eq37(a.force,b.force)&&
 eq37(a.displacement,b.displacement)&&eq37(a.restoring,b.restoring)&&
 eq37(a.pressure_kpa,b.pressure_kpa)&&eq37(a.energy_mj,b.energy_mj)&&
 eq37(a.winding,b.winding)&&eq37(a.pitch,b.pitch)&&eq37(a.b_times_pi,b.b_times_pi)&&
 eq37(a.curvature,b.curvature)&&eq37(a.torsion,b.torsion)&&
 a.physical_verified==b.physical_verified&&a.sensory_verified==b.sensory_verified&&
 a.independent_approval==b.independent_approval&&a.release_authority==b.release_authority;
}
constexpr State state37(const Report& r,U deps) noexcept {
 const U needed=deps&127ULL;
 return (r.known&needed)!=needed?State::unknown:
 r.units==Units::compatible?State::available:State::unit_hold;
}
constexpr Quantity q37(const Report& r,U deps) noexcept {return {{},deps,state37(r,deps)};}
constexpr Symbolic s37(const Report& r,U deps) noexcept {return {0LL,0LL,0LL,0ULL,deps,state37(r,deps)};}
constexpr bool project37(const Report& r,Witness& out) noexcept {
 if(!r.cycle||!r.protocol||!r.historical_source||!r.model_source||
 r.historical_source==r.model_source||r.known>127ULL||static_cast<U>(r.units)>2ULL)return false;
 for(U i=0ULL;i<7ULL;++i){
  if(r.raw[i]!=((r.known&(1ULL<<i))?selected[i]:0LL))return false;
 }
 Witness w{};w.original=r;
 w.scale=q37(r,1ULL);w.height=q37(r,129ULL);w.area=q37(r,129ULL);
 w.contact=q37(r,137ULL);w.force=q37(r,2ULL);w.displacement=q37(r,134ULL);
 w.restoring=q37(r,134ULL);w.pressure_kpa=q37(r,139ULL);w.energy_mj=q37(r,134ULL);
 w.winding=q37(r,16ULL);w.pitch=q37(r,230ULL);w.b_times_pi=q37(r,230ULL);
 w.curvature=s37(r,231ULL);w.torsion=s37(r,247ULL);
 const W c=r.raw[0],f=r.raw[1],k=r.raw[2],percent=r.raw[3],s=r.raw[4],
 nominal=r.raw[5],turns=r.raw[6];
 if(w.scale.state==State::available)w.scale.value={c,1LL};
 if(w.height.state==State::available)w.height.value={4LL*c,1LL};
 if(w.area.state==State::available)w.area.value={3LL*c*c,2LL};
 if(w.contact.state==State::available)w.contact.value={w.area.value.n*percent,200LL};
 if(w.force.state==State::available)w.force.value={f,1LL};
 if(w.displacement.state==State::available){w.displacement.value={f,k};w.restoring.value={-f,1LL};
  w.energy_mj.value={f*f,2LL*k};}
 if(w.pressure_kpa.state==State::available)w.pressure_kpa.value={1000LL*f*w.contact.value.d,w.contact.value.n};
 if(w.winding.state==State::available)w.winding.value={s,1LL};
 if(w.pitch.state==State::available){
  w.pitch.value={nominal*turns*k-f,turns*k};
  w.b_times_pi.value={w.pitch.value.n,2LL*w.pitch.value.d};
 }
 if(w.curvature.state==State::available){
  const W n=w.b_times_pi.value.n,d=w.b_times_pi.value.d;
  w.curvature={c*d*d,c*c*d*d,n*n,2ULL,231ULL,State::available};
  if(w.torsion.state==State::available)
   w.torsion={s*n*d,c*c*d*d,n*n,1ULL,247ULL,State::available};
 }
 out=w;return true;
}
constexpr Report base37(U mask,U unit,U p) noexcept {
 Report r{11ULL,12ULL,13ULL,14ULL,mask,{},static_cast<Units>(unit)};
 for(U i=0ULL;i<7ULL;++i)r.raw[i]=(mask&(1ULL<<i))?selected[i]:0LL;
 if(p==1ULL){r.cycle=MAX;r.protocol=MAX-1ULL;r.historical_source=MAX-2ULL;r.model_source=MAX-3ULL;}
 else if(p==2ULL){r.cycle=r.historical_source;r.protocol=r.model_source;}
 else if(p==3ULL)r.cycle=0ULL;
 else if(p==4ULL)r.protocol=0ULL;
 else if(p==5ULL)r.historical_source=0ULL;
 else if(p==6ULL)r.model_source=0ULL;
 else if(p==7ULL)r.model_source=r.historical_source;
 return r;
}
// Independent literal exact anchor and dependency table. Fractions unreduced.
constexpr Quantity expect37(const Report& r,U deps,Rat value) noexcept {
 const bool known=(r.known&(deps&127ULL))==(deps&127ULL);
 const auto st=!known?State::unknown:r.units==Units::compatible?State::available:State::unit_hold;
 return {st==State::available?value:Rat{},deps,st};
}
constexpr Symbolic sym37(const Report& r,U deps,W a,U power) noexcept {
 const auto st=expect37(r,deps,{}).state;
 return st==State::available?Symbolic{a,589824LL,18496LL,power,deps,st}:
 Symbolic{0LL,0LL,0LL,0ULL,deps,st};
}
constexpr Witness oracle37(const Report& r) noexcept {
 Witness w{};w.original=r;
 w.scale=expect37(r,1ULL,{64LL,1LL});w.height=expect37(r,129ULL,{256LL,1LL});
 w.area=expect37(r,129ULL,{12288LL,2LL});w.contact=expect37(r,137ULL,{307200LL,200LL});
 w.force=expect37(r,2ULL,{8LL,1LL});w.displacement=expect37(r,134ULL,{8LL,2LL});
 w.restoring=expect37(r,134ULL,{-8LL,1LL});w.pressure_kpa=expect37(r,139ULL,{1600000LL,307200LL});
 w.energy_mj=expect37(r,134ULL,{64LL,4LL});w.winding=expect37(r,16ULL,{-1LL,1LL});
 w.pitch=expect37(r,230ULL,{136LL,6LL});w.b_times_pi=expect37(r,230ULL,{136LL,12LL});
 w.curvature=sym37(r,231ULL,9216LL,2ULL);w.torsion=sym37(r,247ULL,-1632LL,1ULL);
 return w;
}
constexpr Witness seed37(U seed) noexcept {
 Witness w{};if(seed)w=oracle37(base37(127ULL,1ULL,0ULL));
 if(seed==2ULL){w.original.known=MAX;w.area={{LO,HI},MAX,State::available};
  w.physical_verified=w.sensory_verified=w.independent_approval=w.release_authority=true;}
 return w;
}
constexpr bool challenge37(const Report& r,U seed,bool ok) noexcept {
 const auto original=r;const auto old=seed37(seed);auto w=old;
 if(project37(r,w)!=ok||!eq37(r,original))return false;
 return eq37(w,ok?oracle37(r):old);
}
constexpr bool flags37() noexcept {
 return M::RELEASE_HOLD&&!M::NATIVE_QUALIFIED&&!M::INDEPENDENT_PENCE&&
 !M::PHYSICAL_RF_VERIFIED&&!M::ETHERNET_FCS_IMPLEMENTED;
}
static_assert(flags37());
static_assert(challenge37(base37(127ULL,1ULL,0ULL),2ULL,true));
static_assert(challenge37(base37(0ULL,1ULL,0ULL),2ULL,true));
static_assert(challenge37(base37(128ULL,1ULL,0ULL),2ULL,false));
bool matrix37() noexcept {
 constexpr U units[]={0ULL,1ULL,2ULL,3ULL,MAX};
 U calls=0ULL,yes=0ULL;
 for(U i=0ULL;i<130ULL;++i)for(U u:units)for(U p=0ULL;p<8ULL;++p)for(U s=0ULL;s<3ULL;++s){
  const U mask=i==129ULL?MAX:i;const bool ok=mask<=127ULL&&u<3ULL&&p<3ULL;
  if(!challenge37(base37(mask,u,p),s,ok))return false;++calls;if(ok)++yes;
 }
 return calls==15600ULL&&yes==3456ULL;
}
bool mutations37() noexcept {
 constexpr W bad[]={LO,-2LL,0LL,1LL,HI};
 U calls=0ULL,yes=0ULL;
 for(U role=0ULL;role<7ULL;++role)for(W v:bad)for(U known=0ULL;known<2ULL;++known)
 for(U p=0ULL;p<3ULL;++p)for(U s=0ULL;s<3ULL;++s){
  const U mask=known?127ULL:127ULL^(1ULL<<role);
  auto r=base37(mask,1ULL,p);r.raw[role]=v;
  const bool ok=v==(known?selected[role]:0LL);
  if(!challenge37(r,s,ok))return false;++calls;if(ok)++yes;
 }
 return calls==630ULL&&yes==63ULL;
}
bool transitions37() noexcept {
 U calls=0ULL;
 for(U p=0ULL;p<3ULL;++p)for(U s=0ULL;s<3ULL;++s){
  auto w=seed37(s);const auto full=base37(127ULL,1ULL,p);
  if(!project37(full,w)||!eq37(w,oracle37(full)))return false;++calls;
  const auto old=w;auto bad=full;bad.raw[4]=1LL;
  if(project37(bad,w)||!eq37(w,old))return false;++calls;
  constexpr U masks[]={111ULL,125ULL,123ULL,126ULL,119ULL,95ULL,63ULL,0ULL,127ULL};
  for(U m:masks){const auto r=base37(m,1ULL,p);
   if(!project37(r,w)||!eq37(w,oracle37(r)))return false;++calls;}
  const auto held=base37(127ULL,2ULL,p);
  if(!project37(held,w)||!eq37(w,oracle37(held)))return false;++calls;
  if(!project37(full,w)||!eq37(w,old))return false;++calls;
 }
 return calls==117ULL;
}
}
int main(){
 if(!flags37())return 1;
 if(!matrix37())return 2;
 if(!mutations37())return 3;
 if(!transitions37())return 4;
 return flags37()?0:5;
}
