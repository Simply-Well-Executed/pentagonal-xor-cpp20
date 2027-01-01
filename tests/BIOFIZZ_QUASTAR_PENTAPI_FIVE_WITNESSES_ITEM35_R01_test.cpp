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
constexpr W HI=9223372036854775807LL,LO=-HI-1LL,B=10000LL,P=4000LL;
constexpr U MAX=~0ULL;
static_assert(sizeof(W)==8&&sizeof(U)==8&&W(-1LL)<W(0LL));
static_assert(B<=HI/3LL/B/B&&P<=HI/3LL/P/P/P/P);
enum class State:U { absent,available,unknown,unit_hold,range_hold,undefined };
enum class Units:U { unknown,compatible,incompatible };
struct Rat {W n{},d{};};
struct Quantity {Rat value{};State state{};U dependencies{};};
// Source roles: c=1,k=2,x=4,contact fraction=8,model=16.
// Global unit declaration gates all results, not a new measurement.
struct Report {U cycle{},protocol{},source[5]{};Rat c{},k{},x{},fraction{};Units units{};};
struct Witness {Report original{};Quantity geometry{},force{},displacement{},pressure{},energy{},contact{};
 bool physical_verified{},sensory_verified{},independent_measurements{};};
constexpr bool eq35(Rat a,Rat b) noexcept {return a.n==b.n&&a.d==b.d;}
constexpr bool eq35(Quantity a,Quantity b) noexcept {
 return eq35(a.value,b.value)&&a.state==b.state&&a.dependencies==b.dependencies;
}
constexpr bool eq35(const Report& a,const Report& b) noexcept {
 for(U i=0ULL;i<5ULL;++i)if(a.source[i]!=b.source[i])return false;
 return a.cycle==b.cycle&&a.protocol==b.protocol&&eq35(a.c,b.c)&&eq35(a.k,b.k)&&
 eq35(a.x,b.x)&&eq35(a.fraction,b.fraction)&&a.units==b.units;
}
constexpr bool eq35(const Witness& a,const Witness& b) noexcept {
 return eq35(a.original,b.original)&&eq35(a.geometry,b.geometry)&&eq35(a.force,b.force)&&
 eq35(a.displacement,b.displacement)&&eq35(a.pressure,b.pressure)&&eq35(a.energy,b.energy)&&
 eq35(a.contact,b.contact)&&a.physical_verified==b.physical_verified&&
 a.sensory_verified==b.sensory_verified&&a.independent_measurements==b.independent_measurements;
}
constexpr bool valid35(Rat r,bool signed_n) noexcept {
 return r.d>=0LL&&(r.d||!r.n)&&(signed_n||r.n>=0LL);
}
constexpr bool bounded35(Rat r,W b) noexcept {return r.n>=-b&&r.n<=b&&r.d<=b;}
constexpr bool sources35(const Report& r) noexcept {
 if(!r.cycle||!r.protocol)return false;
 for(U i=0ULL;i<5ULL;++i){
  if(!r.source[i])return false;
  for(U j=0ULL;j<i;++j)if(r.source[i]==r.source[j])return false;
 }
 return true;
}
constexpr State operand35(Rat r) noexcept {
 return !r.d?State::unknown:!bounded35(r,B)?State::range_hold:State::available;
}
constexpr State combine35(State a,State b) noexcept {
 if(a==State::unknown||b==State::unknown)return State::unknown;
 if(a==State::unit_hold||b==State::unit_hold)return State::unit_hold;
 if(a==State::range_hold||b==State::range_hold)return State::range_hold;
 return State::available;
}
constexpr Quantity q35(State s,U deps) noexcept {return {{},s,deps};}
constexpr bool project35(const Report& r,Witness& out) noexcept {
 if(!sources35(r)||static_cast<U>(r.units)>2ULL||!valid35(r.c,false)||
 !valid35(r.k,false)||!valid35(r.x,true)||!valid35(r.fraction,false)||
 r.fraction.n>r.fraction.d)return false;
 Witness w{};w.original=r;
 const auto cs=operand35(r.c),ks=operand35(r.k),xs=operand35(r.x),fs=operand35(r.fraction);
 const auto us=r.units==Units::compatible?State::available:State::unit_hold;
 w.geometry=q35(combine35(cs,us),17ULL);
 w.force=q35(combine35(combine35(ks,xs),us),22ULL);
 w.displacement=q35(!r.x.d?State::unknown:us,4ULL);
 w.energy=q35(w.force.state,22ULL);
 w.contact=q35(combine35(combine35(cs,fs),us),25ULL);
 w.pressure=q35(combine35(w.contact.state,w.force.state),31ULL);
 if(w.displacement.state==State::available)w.displacement.value=r.x;
 if(w.geometry.state==State::available)
  w.geometry.value={3LL*r.c.n*r.c.n,2LL*r.c.d*r.c.d};
 if(w.force.state==State::available){
  w.force.value={r.k.n*r.x.n,r.k.d*r.x.d};
  w.energy.value={r.k.n*r.x.n*r.x.n,2LL*r.k.d*r.x.d*r.x.d};
 }
 if(w.contact.state==State::available){
  w.contact.value={w.geometry.value.n*r.fraction.n,w.geometry.value.d*r.fraction.d};
  if(!w.contact.value.n)w.pressure.state=State::undefined;
 }
 if(w.pressure.state==State::available){
  if(!bounded35(r.c,P)||!bounded35(r.k,P)||!bounded35(r.x,P)||!bounded35(r.fraction,P))
   w.pressure.state=State::range_hold;
  else {
   const W mag=r.x.n<0LL?-r.x.n:r.x.n;
   w.pressure.value={2LL*r.k.n*mag*r.c.d*r.c.d*r.fraction.d,
    3LL*r.k.d*r.x.d*r.c.n*r.c.n*r.fraction.n};
  }
 }
 out=w;return true;
}
constexpr Report base35(Rat c,Rat k,Rat x,Rat f,U u,U p) noexcept {
 Report r{11ULL,12ULL,{13ULL,14ULL,15ULL,16ULL,17ULL},c,k,x,f,static_cast<Units>(u)};
 if(p==1ULL){r.cycle=MAX;r.protocol=MAX-1ULL;for(U i=0ULL;i<5ULL;++i)r.source[i]=MAX-2ULL-i;}
 else if(p==2ULL){r.cycle=r.source[0];r.protocol=r.source[4];}
 else if(p==3ULL)r.source[2]=0ULL;
 else if(p==4ULL)r.source[4]=r.source[1];
 return r;
}
constexpr Witness seed35(U s) noexcept {
 Witness w{};
 if(s){w.original=base35({3LL,2LL},{5LL,3LL},{-3LL,2LL},{1LL,4LL},1ULL,0ULL);
  w.geometry={{27LL,8LL},State::available,17ULL};
  w.force={{-15LL,6LL},State::available,22ULL};
  w.displacement={{-3LL,2LL},State::available,4ULL};
  w.contact={{27LL,32LL},State::available,25ULL};
  w.pressure={{480LL,162LL},State::available,31ULL};
  w.energy={{45LL,24LL},State::available,22ULL};
 }
 if(s==2ULL){w.original.source[0]=0ULL;w.energy={{LO,HI},State::available,MAX};
  w.physical_verified=w.sensory_verified=w.independent_measurements=true;}
 return w;
}
struct Sample {Rat r;bool valid;State state;bool pressure_fits;};
constexpr Sample cs[]={
 {{0LL,0LL},true,State::unknown,true},{{0LL,1LL},true,State::available,true},
 {{3LL,2LL},true,State::available,true},{{B,1LL},true,State::available,false},
 {{B+1LL,1LL},true,State::range_hold,false},{{1LL,HI},true,State::range_hold,false},
 {{-1LL,1LL},false,State::absent,true}};
constexpr Sample ks[]={
 {{0LL,0LL},true,State::unknown,true},{{0LL,1LL},true,State::available,true},
 {{5LL,3LL},true,State::available,true},{{B,B},true,State::available,false},
 {{HI,1LL},true,State::range_hold,false},{{-1LL,1LL},false,State::absent,true}};
constexpr Sample xs[]={
 {{0LL,0LL},true,State::unknown,true},{{0LL,1LL},true,State::available,true},
 {{-3LL,2LL},true,State::available,true},{{3LL,2LL},true,State::available,true},
 {{-B,1LL},true,State::available,false},{{LO,1LL},true,State::range_hold,false},
 {{1LL,0LL},false,State::absent,true}};
constexpr Sample fs[]={
 {{0LL,0LL},true,State::unknown,true},{{0LL,1LL},true,State::available,true},
 {{1LL,4LL},true,State::available,true},{{1LL,1LL},true,State::available,true},
 {{2LL,1LL},false,State::absent,true},{{1LL,HI},true,State::range_hold,false}};
constexpr State expect35(bool missing,bool units,bool fit) noexcept {
 return missing?State::unknown:!units?State::unit_hold:!fit?State::range_hold:State::available;
}
// Independent tagged corpus oracle derives pressure from the force/contact pair.
constexpr Witness oracle35(const Report& r,Sample c,Sample k,Sample x,Sample f) noexcept {
 Witness w{};w.original=r;const bool u=r.units==Units::compatible;
 const bool cg=c.state==State::available,kg=k.state==State::available,
 xg=x.state==State::available,fg=f.state==State::available;
 w.geometry=q35(expect35(!c.r.d,u,cg),17ULL);
 w.force=q35(expect35(!k.r.d||!x.r.d,u,kg&&xg),22ULL);
 w.displacement=q35(expect35(!x.r.d,u,true),4ULL);
 w.energy=q35(w.force.state,22ULL);
 w.contact=q35(expect35(!c.r.d||!f.r.d,u,cg&&fg),25ULL);
 w.pressure=q35(expect35(!c.r.d||!k.r.d||!x.r.d||!f.r.d,u,cg&&kg&&xg&&fg),31ULL);
 if(w.geometry.state==State::available)w.geometry.value={c.r.n*(3LL*c.r.n),c.r.d*(2LL*c.r.d)};
 if(w.displacement.state==State::available)w.displacement.value=x.r;
 if(w.force.state==State::available){
  w.force.value={x.r.n*k.r.n,x.r.d*k.r.d};
  w.energy.value={w.force.value.n*x.r.n,2LL*w.force.value.d*x.r.d};
 }
 if(w.contact.state==State::available){
  w.contact.value={f.r.n*w.geometry.value.n,f.r.d*w.geometry.value.d};
  if(!w.contact.value.n)w.pressure.state=State::undefined;
 }
 if(w.pressure.state==State::available){
  if(!(c.pressure_fits&&k.pressure_fits&&x.pressure_fits&&f.pressure_fits))w.pressure.state=State::range_hold;
  else {
   const W magnitude=w.force.value.n<0LL?-w.force.value.n:w.force.value.n;
   w.pressure.value={magnitude*w.contact.value.d,w.force.value.d*w.contact.value.n};
  }
 }
 return w;
}
constexpr bool flags35() noexcept {
 return M::RELEASE_HOLD&&!M::NATIVE_QUALIFIED&&!M::INDEPENDENT_PENCE&&
 !M::PHYSICAL_RF_VERIFIED&&!M::ETHERNET_FCS_IMPLEMENTED;
}
static_assert(flags35());
constexpr bool anchor35() noexcept {
 auto w=seed35(2ULL);const auto r=seed35(1ULL).original;
 return project35(r,w)&&eq35(w,seed35(1ULL));
}
static_assert(anchor35());
bool matrix35() noexcept {
 constexpr U units[]={0ULL,1ULL,2ULL,3ULL,MAX};
 U calls=0ULL,yes=0ULL,available[5]{},zero[5]{},full=0ULL,undef=0ULL;
 for(const auto c:cs)for(const auto k:ks)for(const auto x:xs)for(const auto f:fs)
 for(U u:units)for(U p=0ULL;p<5ULL;++p)for(U s=0ULL;s<3ULL;++s){
  const auto r=base35(c.r,k.r,x.r,f.r,u,p);const auto prior=seed35(s);auto w=prior;
  const bool ok=c.valid&&k.valid&&x.valid&&f.valid&&u<3ULL&&p<3ULL;
  if(project35(r,w)!=ok||!eq35(r,base35(c.r,k.r,x.r,f.r,u,p)))return false;++calls;
  if(!ok){if(!eq35(w,prior))return false;continue;}
  ++yes;if(!eq35(w,oracle35(r,c,k,x,f)))return false;
  const Quantity q[]={w.geometry,w.force,w.displacement,w.pressure,w.energy};bool all=true;
  for(U i=0ULL;i<5ULL;++i){if(q[i].state==State::available){++available[i];if(!q[i].value.n)++zero[i];}else all=false;}
  if(all)++full;if(w.pressure.state==State::undefined)++undef;
 }
 return calls==132300ULL&&yes==24300ULL&&
 available[0]==4050ULL&&zero[0]==1350ULL&&available[1]==3240ULL&&zero[1]==1620ULL&&
 available[2]==6750ULL&&zero[2]==1350ULL&&available[3]==108ULL&&zero[3]==72ULL&&
 available[4]==3240ULL&&zero[4]==1620ULL&&full==108ULL&&undef==1350ULL;
}
bool retention35() noexcept {
 U calls=0ULL;
 for(U p=0ULL;p<2ULL;++p)for(U s=0ULL;s<3ULL;++s){
  auto w=seed35(s);const auto r=base35({3LL,2LL},{5LL,3LL},{-3LL,2LL},{1LL,4LL},1ULL,p);
  if(!project35(r,w)||!eq35(w,oracle35(r,cs[2],ks[2],xs[2],fs[2])))return false;++calls;
  const auto prior=w;auto bad=r;bad.fraction={2LL,1LL};
  if(project35(bad,w)||!eq35(w,prior))return false;++calls;
  auto z=r;z.fraction={0LL,1LL};
  if(!project35(z,w)||!eq35(w,oracle35(z,cs[2],ks[2],xs[2],fs[1])))return false;++calls;
  auto m=r;m.c={};
  if(!project35(m,w)||!eq35(w,oracle35(m,cs[0],ks[2],xs[2],fs[2])))return false;++calls;
  auto n=r;n.x={};
  if(!project35(n,w)||!eq35(w,oracle35(n,cs[2],ks[2],xs[0],fs[2])))return false;++calls;
  auto held=r;held.c={B,1LL};
  if(!project35(held,w)||!eq35(w,oracle35(held,cs[3],ks[2],xs[2],fs[2])))return false;++calls;
  auto reflected=r;reflected.x.n=3LL;
  if(!project35(reflected,w)||!eq35(w,oracle35(reflected,cs[2],ks[2],xs[3],fs[2]))||
   w.force.value.n!=-prior.force.value.n||!eq35(w.pressure,prior.pressure)||!eq35(w.energy,prior.energy))return false;++calls;
  auto units=r;units.units=Units::incompatible;
  if(!project35(units,w)||!eq35(w,oracle35(units,cs[2],ks[2],xs[2],fs[2])))return false;++calls;
  bad=r;bad.source[3]=bad.source[0];const auto saved=w;
  if(project35(bad,w)||!eq35(w,saved))return false;++calls;
  if(!project35(r,w)||!eq35(w,prior))return false;++calls;
 }
 return calls==60ULL;
}
// Exact boundary stress for the chosen raw pressure envelope, not a physical limit.
bool bounds35() noexcept {
 U calls=0ULL;
 for(U p=0ULL;p<3ULL;++p){
  const auto r=base35({P,P},{P,P},{-P,P},{P,P},1ULL,p);
  Witness w=seed35(2ULL);
  if(!project35(r,w)||w.pressure.state!=State::available||
   !eq35(w.pressure.value,{2LL*P*P*P*P*P,3LL*P*P*P*P*P})||
   !eq35(w.energy.value,{P*P*P,2LL*P*P*P})||
   !eq35(w.force.value,{-P*P,P*P})||!eq35(w.original,r))return false;++calls;
  for(U field=0ULL;field<4ULL;++field){
   auto b=r;Rat* const q[]={&b.c,&b.k,&b.x,&b.fraction};
   q[field]->d=P+1LL;
   if(!project35(b,w)||w.pressure.state!=State::range_hold||
    w.geometry.state!=State::available||w.force.state!=State::available||
    w.displacement.state!=State::available||w.energy.state!=State::available||
    !eq35(w.original,b)||w.physical_verified||w.sensory_verified||
    w.independent_measurements)return false;++calls;
  }
 }
 return calls==15ULL;
}
}
int main(){
 if(!flags35())return 1;
 if(!matrix35())return 2;
 if(!retention35())return 3;
 if(!bounds35())return 4;
 return flags35()?0:5;
}
