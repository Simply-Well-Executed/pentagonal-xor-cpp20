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
constexpr W HI=9223372036854775807LL,LO=-HI-1LL;
constexpr U MAX=~0ULL;
static_assert(sizeof(W)==8&&sizeof(U)==8&&W(-1LL)<W(0LL));
enum class State:U { absent=0ULL,unassigned=1ULL,available=2ULL,range_hold=3ULL };
struct Rat {W n{},d{};};
struct Report {U cycle{},protocol{},radius_source{},pitch_source{};Rat radius{},pitch{};U radius_label{},pitch_label{};};
struct Scaled {Rat value{};W factor{};State state{};};
struct Witness {Report original{};Scaled radius{},pitch{};bool physical_verified{};};
constexpr bool eq29(Rat a,Rat b) noexcept {return a.n==b.n&&a.d==b.d;}
constexpr bool eq29(const Scaled& a,const Scaled& b) noexcept {
 return eq29(a.value,b.value)&&a.factor==b.factor&&a.state==b.state;
}
constexpr bool eq29(const Report& a,const Report& b) noexcept {
 return a.cycle==b.cycle&&a.protocol==b.protocol&&a.radius_source==b.radius_source&&
 a.pitch_source==b.pitch_source&&eq29(a.radius,b.radius)&&eq29(a.pitch,b.pitch)&&
 a.radius_label==b.radius_label&&a.pitch_label==b.pitch_label;
}
constexpr bool eq29(const Witness& a,const Witness& b) noexcept {
 return eq29(a.original,b.original)&&eq29(a.radius,b.radius)&&eq29(a.pitch,b.pitch)&&
 a.physical_verified==b.physical_verified;
}
constexpr bool label29(U l) noexcept {return !l||l==16ULL||l==32ULL||l==64ULL;}
// Author-only scale selector; label does not identify a physical dimension.
constexpr Scaled scale29(Rat r,U l) noexcept {
 if(!l)return {{},0LL,State::unassigned};
 const W f=l==16ULL?1LL:l==32ULL?2LL:4LL;
 if(r.n>HI/f||r.n<LO/f)return {{},f,State::range_hold};
 return {{r.n*f,r.d},f,State::available};
}
constexpr bool project29(const Report& r,Witness& out) noexcept {
 if(!r.cycle||!r.protocol||!r.radius_source||!r.pitch_source||r.radius_source==r.pitch_source||
 r.radius.n<0LL||r.radius.d<1LL||r.pitch.d<1LL||
 !label29(r.radius_label)||!label29(r.pitch_label))return false;
 Witness w{};w.original=r;
 w.radius=scale29(r.radius,r.radius_label);w.pitch=scale29(r.pitch,r.pitch_label);
 out=w;return true;
}
constexpr bool inverse29(const Scaled& s,Rat& out) noexcept {
 if(s.state!=State::available||s.value.d<1LL||
 (s.factor!=1LL&&s.factor!=2LL&&s.factor!=4LL)||s.value.n%s.factor)return false;
 out={s.value.n/s.factor,s.value.d};return true;
}
struct Case {W raw;U label;W factor,scaled;State state;};
// Independent arbitrary-precision literal oracle generated outside native source.
constexpr Case radii[]={
 {0LL,0ULL,0LL,0LL,State::unassigned},
 {0LL,16ULL,1LL,0LL,State::available},
 {0LL,32ULL,2LL,0LL,State::available},
 {0LL,64ULL,4LL,0LL,State::available},
 {1LL,0ULL,0LL,0LL,State::unassigned},
 {1LL,16ULL,1LL,1LL,State::available},
 {1LL,32ULL,2LL,2LL,State::available},
 {1LL,64ULL,4LL,4LL,State::available},
 {3LL,0ULL,0LL,0LL,State::unassigned},
 {3LL,16ULL,1LL,3LL,State::available},
 {3LL,32ULL,2LL,6LL,State::available},
 {3LL,64ULL,4LL,12LL,State::available},
 {2305843009213693951LL,0ULL,0LL,0LL,State::unassigned},
 {2305843009213693951LL,16ULL,1LL,2305843009213693951LL,State::available},
 {2305843009213693951LL,32ULL,2LL,4611686018427387902LL,State::available},
 {2305843009213693951LL,64ULL,4LL,9223372036854775804LL,State::available},
 {2305843009213693952LL,0ULL,0LL,0LL,State::unassigned},
 {2305843009213693952LL,16ULL,1LL,2305843009213693952LL,State::available},
 {2305843009213693952LL,32ULL,2LL,4611686018427387904LL,State::available},
 {2305843009213693952LL,64ULL,4LL,0LL,State::range_hold},
 {4611686018427387903LL,0ULL,0LL,0LL,State::unassigned},
 {4611686018427387903LL,16ULL,1LL,4611686018427387903LL,State::available},
 {4611686018427387903LL,32ULL,2LL,9223372036854775806LL,State::available},
 {4611686018427387903LL,64ULL,4LL,0LL,State::range_hold},
 {4611686018427387904LL,0ULL,0LL,0LL,State::unassigned},
 {4611686018427387904LL,16ULL,1LL,4611686018427387904LL,State::available},
 {4611686018427387904LL,32ULL,2LL,0LL,State::range_hold},
 {4611686018427387904LL,64ULL,4LL,0LL,State::range_hold},
 {9223372036854775806LL,0ULL,0LL,0LL,State::unassigned},
 {9223372036854775806LL,16ULL,1LL,9223372036854775806LL,State::available},
 {9223372036854775806LL,32ULL,2LL,0LL,State::range_hold},
 {9223372036854775806LL,64ULL,4LL,0LL,State::range_hold},
 {HI,0ULL,0LL,0LL,State::unassigned},
 {HI,16ULL,1LL,HI,State::available},
 {HI,32ULL,2LL,0LL,State::range_hold},
 {HI,64ULL,4LL,0LL,State::range_hold},
};
constexpr Case pitches[]={
 {LO,0ULL,0LL,0LL,State::unassigned},
 {LO,16ULL,1LL,LO,State::available},
 {LO,32ULL,2LL,0LL,State::range_hold},
 {LO,64ULL,4LL,0LL,State::range_hold},
 {-4611686018427387905LL,0ULL,0LL,0LL,State::unassigned},
 {-4611686018427387905LL,16ULL,1LL,-4611686018427387905LL,State::available},
 {-4611686018427387905LL,32ULL,2LL,0LL,State::range_hold},
 {-4611686018427387905LL,64ULL,4LL,0LL,State::range_hold},
 {-4611686018427387904LL,0ULL,0LL,0LL,State::unassigned},
 {-4611686018427387904LL,16ULL,1LL,-4611686018427387904LL,State::available},
 {-4611686018427387904LL,32ULL,2LL,LO,State::available},
 {-4611686018427387904LL,64ULL,4LL,0LL,State::range_hold},
 {-2305843009213693953LL,0ULL,0LL,0LL,State::unassigned},
 {-2305843009213693953LL,16ULL,1LL,-2305843009213693953LL,State::available},
 {-2305843009213693953LL,32ULL,2LL,-4611686018427387906LL,State::available},
 {-2305843009213693953LL,64ULL,4LL,0LL,State::range_hold},
 {-2305843009213693952LL,0ULL,0LL,0LL,State::unassigned},
 {-2305843009213693952LL,16ULL,1LL,-2305843009213693952LL,State::available},
 {-2305843009213693952LL,32ULL,2LL,-4611686018427387904LL,State::available},
 {-2305843009213693952LL,64ULL,4LL,LO,State::available},
 {-3LL,0ULL,0LL,0LL,State::unassigned},
 {-3LL,16ULL,1LL,-3LL,State::available},
 {-3LL,32ULL,2LL,-6LL,State::available},
 {-3LL,64ULL,4LL,-12LL,State::available},
 {-1LL,0ULL,0LL,0LL,State::unassigned},
 {-1LL,16ULL,1LL,-1LL,State::available},
 {-1LL,32ULL,2LL,-2LL,State::available},
 {-1LL,64ULL,4LL,-4LL,State::available},
 {0LL,0ULL,0LL,0LL,State::unassigned},
 {0LL,16ULL,1LL,0LL,State::available},
 {0LL,32ULL,2LL,0LL,State::available},
 {0LL,64ULL,4LL,0LL,State::available},
 {1LL,0ULL,0LL,0LL,State::unassigned},
 {1LL,16ULL,1LL,1LL,State::available},
 {1LL,32ULL,2LL,2LL,State::available},
 {1LL,64ULL,4LL,4LL,State::available},
 {3LL,0ULL,0LL,0LL,State::unassigned},
 {3LL,16ULL,1LL,3LL,State::available},
 {3LL,32ULL,2LL,6LL,State::available},
 {3LL,64ULL,4LL,12LL,State::available},
 {2305843009213693951LL,0ULL,0LL,0LL,State::unassigned},
 {2305843009213693951LL,16ULL,1LL,2305843009213693951LL,State::available},
 {2305843009213693951LL,32ULL,2LL,4611686018427387902LL,State::available},
 {2305843009213693951LL,64ULL,4LL,9223372036854775804LL,State::available},
 {2305843009213693952LL,0ULL,0LL,0LL,State::unassigned},
 {2305843009213693952LL,16ULL,1LL,2305843009213693952LL,State::available},
 {2305843009213693952LL,32ULL,2LL,4611686018427387904LL,State::available},
 {2305843009213693952LL,64ULL,4LL,0LL,State::range_hold},
 {4611686018427387903LL,0ULL,0LL,0LL,State::unassigned},
 {4611686018427387903LL,16ULL,1LL,4611686018427387903LL,State::available},
 {4611686018427387903LL,32ULL,2LL,9223372036854775806LL,State::available},
 {4611686018427387903LL,64ULL,4LL,0LL,State::range_hold},
 {4611686018427387904LL,0ULL,0LL,0LL,State::unassigned},
 {4611686018427387904LL,16ULL,1LL,4611686018427387904LL,State::available},
 {4611686018427387904LL,32ULL,2LL,0LL,State::range_hold},
 {4611686018427387904LL,64ULL,4LL,0LL,State::range_hold},
 {HI,0ULL,0LL,0LL,State::unassigned},
 {HI,16ULL,1LL,HI,State::available},
 {HI,32ULL,2LL,0LL,State::range_hold},
 {HI,64ULL,4LL,0LL,State::range_hold},
};
constexpr Scaled want29(const Case& c,W d) noexcept {
 return {c.state==State::available?Rat{c.scaled,d}:Rat{},c.factor,c.state};
}
constexpr Report base29(Rat r,Rat p,U rl,U pl,U k) noexcept {
 Report v{11ULL,12ULL,13ULL,14ULL,r,p,rl,pl};
 if(k==1ULL){v.cycle=MAX;v.protocol=MAX-1ULL;v.radius_source=MAX-2ULL;v.pitch_source=MAX-3ULL;}
 else if(k==2ULL){v.cycle=v.radius_source;v.protocol=v.pitch_source;}
 return v;
}
constexpr Witness seed29(U k) noexcept {
 if(!k)return {};
 if(k==1ULL)return {base29({3LL,2LL},{-5LL,3LL},32ULL,64ULL,0ULL),
 {{6LL,2LL},2LL,State::available},{{-20LL,3LL},4LL,State::available},false};
 return {base29({LO,0LL},{HI,LO},MAX,MAX,1ULL),
 {{LO,HI},LO,State::available},{{HI,LO},HI,State::available},true};
}
constexpr bool restored29(const Scaled& s,Rat raw) noexcept {
 const Rat sentinel{LO,HI};auto r=sentinel;
 const bool ok=s.state==State::available;
 return inverse29(s,r)==ok&&eq29(r,ok?raw:sentinel);
}
constexpr bool challenge29(const Report& r,const Witness& expected,U k,bool ok) noexcept {
 const auto original=r;const auto prior=seed29(k);auto w=prior;
 if(project29(r,w)!=ok||!eq29(original,r))return false;
 return ok?(eq29(w,expected)&&restored29(w.radius,r.radius)&&restored29(w.pitch,r.pitch)):
 eq29(w,prior);
}
constexpr bool flags29() noexcept {
 return M::RELEASE_HOLD&&!M::NATIVE_QUALIFIED&&!M::INDEPENDENT_PENCE&&
 !M::PHYSICAL_RF_VERIFIED&&!M::ETHERNET_FCS_IMPLEMENTED;
}
static_assert(flags29());
static_assert(scale29({LO,1LL},64ULL).state==State::range_hold);
static_assert(eq29(scale29({LO/4LL,HI},64ULL).value,{LO,HI}));
static_assert(scale29({0LL,HI},0ULL).state==State::unassigned);
static_assert(eq29(scale29({0LL,HI},64ULL).value,{0LL,HI}));
bool matrix29() noexcept {
 constexpr Rat dens[]={{1LL,1LL},{2LL,3LL},{HI,HI},{3LL,2LL}};
 U calls=0ULL,states[9]{};
 for(const auto& r:radii)for(const auto& p:pitches)for(const auto d:dens)
 for(U k=0ULL;k<3ULL;++k)for(U seed=0ULL;seed<3ULL;++seed){
  const auto in=base29({r.raw,d.n},{p.raw,d.d},r.label,p.label,k);
  const Witness expected{in,want29(r,d.n),want29(p,d.d),false};
  if(!challenge29(in,expected,seed,true))return false;++calls;
  ++states[(static_cast<U>(r.state)-1ULL)*3ULL+static_cast<U>(p.state)-1ULL];
 }
 return calls==77760ULL&&states[0]==4860ULL&&
 states[1]==10692ULL&&
 states[2]==3888ULL&&
 states[3]==10260ULL&&
 states[4]==22572ULL&&
 states[5]==8208ULL&&
 states[6]==4320ULL&&
 states[7]==9504ULL&&
 states[8]==3456ULL;
}
bool malformed29() noexcept {
 constexpr W vals[]={LO,-1LL,0LL,1LL,HI};
 constexpr U labels[]={0ULL,16ULL,32ULL,64ULL,1ULL,17ULL,MAX};
 U calls=0ULL,yes=0ULL;
 for(U k=0ULL;k<3ULL;++k)for(U seed=0ULL;seed<3ULL;++seed){
  const auto base=base29({3LL,2LL},{-5LL,3LL},16ULL,16ULL,k);
  for(U f=0ULL;f<4ULL;++f)for(W v:vals){
   auto r=base;W* const ptr[]={&r.radius.n,&r.pitch.n,&r.radius.d,&r.pitch.d};*ptr[f]=v;
   const bool ok=f==0ULL?v>=0LL:f==1ULL?true:v>0LL;
   const Witness expected{r,{r.radius,1LL,State::available},{r.pitch,1LL,State::available},false};
   if(!challenge29(r,expected,seed,ok))return false;++calls;if(ok)++yes;
  }
  for(U f=0ULL;f<2ULL;++f)for(U l:labels){
   auto r=base;if(!f)r.radius_label=l;else r.pitch_label=l;
   const bool ok=l==0ULL||l==16ULL||l==32ULL||l==64ULL;
   Witness expected{r,{r.radius,1LL,State::available},{r.pitch,1LL,State::available},false};
   if(ok){const W factor=l==0ULL?0LL:l==16ULL?1LL:l==32ULL?2LL:4LL;
    Scaled v{};v.factor=factor;v.state=factor?State::available:State::unassigned;
    if(factor)v.value=f?Rat{-5LL*factor,3LL}:Rat{3LL*factor,2LL};
    if(f)expected.pitch=v;else expected.radius=v;
   }
   if(!challenge29(r,expected,seed,ok))return false;++calls;if(ok)++yes;
  }
  for(U f=0ULL;f<5ULL;++f){
   auto r=base;U* const ids[]={&r.cycle,&r.protocol,&r.radius_source,&r.pitch_source};
   if(f<4ULL)*ids[f]=0ULL;else r.pitch_source=r.radius_source;
   if(!challenge29(r,{},seed,false))return false;++calls;
  }
 }
 return calls==351ULL&&yes==180ULL;
}
// Explicit scale comparison, keeping the other coordinate independent.
// Use small witnesses only; the extrema corpus separately challenges guards.
bool symmetry29() noexcept {
 constexpr W av[]={0LL,1LL,3LL,7LL},pv[]={-7LL,-1LL,0LL,5LL};
 constexpr U labels[]={0ULL,16ULL,32ULL,64ULL};
 constexpr W f[]={0LL,1LL,2LL,4LL};
 U calls=0ULL;
 for(W a:av)for(W p:pv)for(U i=0ULL;i<4ULL;++i)for(U k=0ULL;k<3ULL;++k){
  const auto r=base29({a,2LL},{p,3LL},labels[i],16ULL,k);
  const auto v=base29({a,2LL},{p,3LL},16ULL,labels[i],k);
  Witness x{},y{};
  if(!project29(r,x)||!project29(v,y))return false;calls+=2ULL;
  if(!eq29(x.pitch.value,r.pitch)||!eq29(y.radius.value,v.radius))return false;
  if(i){
   if(x.radius.state!=State::available||y.pitch.state!=State::available||
    x.radius.value.n!=a*f[i]||y.pitch.value.n!=p*f[i]||
    x.radius.value.d!=2LL||y.pitch.value.d!=3LL)return false;
  }else if(x.radius.state!=State::unassigned||y.pitch.state!=State::unassigned)return false;
  if(!restored29(x.radius,r.radius)||!restored29(y.pitch,v.pitch))return false;
 }
 return calls==384ULL;
}
bool transitions29() noexcept {
 U calls=0ULL;
 for(U k=0ULL;k<3ULL;++k)for(U seed=0ULL;seed<3ULL;++seed){
  auto w=seed29(seed);const auto r=base29({3LL,2LL},{-5LL,3LL},32ULL,64ULL,k);
  if(!project29(r,w)||!eq29(w.radius.value,{6LL,2LL})||!eq29(w.pitch.value,{-20LL,3LL}))return false;++calls;
  const auto prior=w;auto bad=r;bad.pitch.d=0LL;
  if(project29(bad,w)||!eq29(w,prior))return false;++calls;
  auto unknown=r;unknown.radius_label=0ULL;
  if(!project29(unknown,w)||w.radius.state!=State::unassigned||!eq29(w.pitch,prior.pitch))return false;++calls;
  auto held=r;held.radius={HI,HI};
  if(!project29(held,w)||w.radius.state!=State::range_hold||!eq29(w.pitch,prior.pitch))return false;++calls;
  auto zero=r;zero.radius.n=0LL;
  if(!project29(zero,w)||w.radius.state!=State::available||!eq29(w.radius.value,{0LL,2LL}))return false;++calls;
  if(!project29(r,w)||!eq29(w,prior))return false;++calls;
 }
 return calls==54ULL;
}
}
int main(){
 if(!flags29())return 1;
 if(!matrix29())return 2;
 if(!malformed29())return 3;
 if(!symmetry29())return 4;
 if(!transitions29())return 5;
 return flags29()?0:6;
}
