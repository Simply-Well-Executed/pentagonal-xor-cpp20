// SPDX-License-Identifier: 0BSD
#pragma once
#include "PHASINGSTAR.hpp"
#include "GLONASS_OCTOBER11.hpp"
#include "GLONASS_V_DAY_D_DAY.hpp"
#include "GLONASS_SYMBOL_DISPLAY_R02.hpp"
#include "GLONASS_SYMBOL_DISPLAY_R03.hpp"
#include "SUPERPLEX.hpp"
namespace swe::geometry::phasingstar::precision12 {
namespace OCTOBER11 = ::GLONASS::OCTOBER11;
namespace V_DAY_D_DAY = ::GLONASS::V_DAY_D_DAY;
namespace X=::GLONASS::SYMBOL_SEQUENCE;
namespace S=X::S;
namespace F=X::F;
namespace G=X::G;
namespace N=::GLONASS::SYMBOL_DISPLAY;
namespace CURRENT_DISPLAY=::GLONASS::SYMBOL_DISPLAY_R03;
namespace P=::SWE::PHYSICS_LAB::GEOMTRY::SUPERPLEX;
using U=X::U;using XS=X::STATUS;
inline constexpr unsigned GROUPS=4,POSITIONS=X::POSITIONS;
static_assert(X::SLOTS[OCTOBER11::FIRST_SLOT-1].region==X::REGION::OCTOBER11_II);
static_assert(X::SLOTS[OCTOBER11::LAST_SLOT-1].region==X::REGION::OCTOBER11_II);
inline constexpr bool RELEASE_HOLD=true;
enum class RESULT { HOLD,EXACT,INVALID,CONTRADICTED };
struct ROUTE {
 unsigned reference[POSITIONS]{};
 X::ORDER display{};
 U revision{};
};
constexpr bool valid(const ROUTE& r) noexcept {
 if(!r.revision||!X::valid(r.display))return false;
 for(auto q:r.reference)if(q>=4)return false;
 return true;
}
constexpr bool same(const ROUTE& a,const ROUTE& b) noexcept {
 if(!valid(a)||!valid(b)||a.revision!=b.revision)return false;
 for(unsigned i=0;i<POSITIONS;++i)if(a.reference[i]!=b.reference[i])return false;
 for(unsigned i=0;i<3;++i)if(a.display.turn[i]!=b.display.turn[i])return false;
 return true;
}
constexpr RESULT translate(XS s) noexcept {
 return s==XS::EXACT?RESULT::EXACT:s==XS::INVALID?RESULT::INVALID:
 s==XS::CONTRADICTED?RESULT::CONTRADICTED:RESULT::HOLD;
}
// One bit, twelve redundant phase witnesses; exact child identities retained.
// Reference phases are explicitly supplied, never inferred from K,k,y,z.
struct LANE {
 X::BINDING binding{};
 unsigned reference{};
 SYMBOL signal{};
};
struct RECORD {
 X::RECORD source{};
 X::DISPLAY display{};
 ROUTE route{};
 LANE lane[POSITIONS]{};
 unsigned naming_revision{};
 RESULT state=RESULT::HOLD;
};
template<class Star=PHASINGSTAR<>>
struct MODEL {
 static constexpr RESULT BUILD(BIT bit,unsigned edge,G::CUSTODY custody,
 const S::PLAN& partition,U binding_revision,const ROUTE& route,RECORD& out) noexcept {
  if(!valid(route))return RESULT::INVALID;
  if(!bit.present)return RESULT::HOLD;
  RECORD r{};
  auto s=X::bind(X::CANONICAL,edge,custody,partition,binding_revision,r.source);
  if(s!=XS::EXACT)return translate(s);
  s=X::pull_up(r.source,edge,custody,partition,binding_revision,route.display,r.display);
  if(s!=XS::EXACT)return translate(s);
  r.route=route;r.naming_revision=N::NAMING_REVISION;
  for(unsigned i=0;i<POSITIONS;++i){
   auto row=r.display.row[i];
   unsigned q=route.reference[row.slot.id-1];
   auto v=Star::PROJECT(bit,q);
   if(!v.valid)return RESULT::INVALID;
   r.lane[i]={row,q,v.signal};
  }
  r.state=RESULT::EXACT;out=r;return RESULT::EXACT;
 }
 static constexpr RESULT RECOVER(const RECORD& r,unsigned edge,G::CUSTODY custody,
 const S::PLAN& partition,U binding_revision,const ROUTE& expected,
 BIT& bit,F::SEGMENT& parent) noexcept {
  if(!valid(expected))return RESULT::INVALID;
  if(r.state!=RESULT::EXACT||!same(r.route,expected)||r.naming_revision!=N::NAMING_REVISION)
   return RESULT::CONTRADICTED;
  F::SEGMENT restored{};
  auto s=X::unzip(r.display,r.source,edge,custody,partition,binding_revision,expected.display,restored);
  if(s!=XS::EXACT)return translate(s);
  BIT recovered{true,false};
  for(unsigned i=0;i<POSITIONS;++i){
   const auto& lane=r.lane[i];const auto& row=r.display.row[i];
   if(!X::same(lane.binding.slot,row.slot)||!S::same(lane.binding.child,row.child)||
    lane.reference!=expected.reference[row.slot.id-1])return RESULT::CONTRADICTED;
   auto d=DECODE(lane.signal,lane.reference);
   if(d.status==STATUS::HOLD)return RESULT::HOLD;
   if(d.status!=STATUS::READY)return RESULT::CONTRADICTED;
   if(recovered.present&&recovered.value!=d.bit.value)return RESULT::CONTRADICTED;
   recovered=d.bit;
  }
  bit=recovered;parent=restored;return RESULT::EXACT;
 }
 // Optional spatial view, independent of bit and exact SEGMOID geometry.
 static constexpr P::MODEL SPATIAL() noexcept {return P::BUILD();}
};
constexpr ROUTE CARDINAL_FIXTURE() noexcept {
 ROUTE r{};r.revision=1;
 for(unsigned i=0;i<POSITIONS;++i)r.reference[i]=i/3;
 r.display={{1,2,0}};return r;
}
constexpr bool FIXTURES() noexcept {
 using M=MODEL<>;
 constexpr G::CUSTODY custody{23,9,1,1};
 S::PLAN plan{};if(S::uniform(12,1,plan)!=XS::EXACT)return false;
 auto route=CARDINAL_FIXTURE();RECORD r{};BIT bit{true,false};F::SEGMENT parent{};
 for(unsigned v=0;v<2;++v){
  if(M::BUILD({bool(v),true},0,custody,plan,1,route,r)!=RESULT::EXACT||
   M::RECOVER(r,0,custody,plan,1,route,bit,parent)!=RESULT::EXACT||
   bit.value!=bool(v)||!F::same(parent,F::source(0))||r.lane[11].binding.slot.id!=12)return false;
 }
 auto bad=r;bad.lane[0].signal=TURN(bad.lane[0].signal,2);
 if(M::RECOVER(bad,0,custody,plan,1,route,bit,parent)!=RESULT::CONTRADICTED)return false;
 bad=r;bad.lane[0].signal.present=false;
 if(M::RECOVER(bad,0,custody,plan,1,route,bit,parent)!=RESULT::HOLD)return false;
 bad=r;bad.lane[0].binding.child=bad.lane[1].binding.child;
 if(M::RECOVER(bad,0,custody,plan,1,route,bit,parent)!=RESULT::CONTRADICTED)return false;
 auto wrong=route;++wrong.revision;
 if(M::RECOVER(r,0,custody,plan,1,wrong,bit,parent)!=RESULT::CONTRADICTED)return false;
 return P::VERIFY(M::SPATIAL())&&N::LINKING_CODE_POINT==0x0142;
}
// Callable fixtures only: native MSVC qualification pending.
}
