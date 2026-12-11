// SPDX-License-Identifier: 0BSD
#pragma once
#include "PENTASTAR.hpp"
#include "GLONASS_LINKING_TWIST.hpp"
namespace GLONASS::PENTAGONAL_BRIDGE {
namespace L=::GLONASS::LINKING_TWIST;
namespace G=::swe::geometry::pentastar;
using U=unsigned long long;
inline constexpr char32_t GLYPH[4]={U'I',U'\u0142',U'I',0};
inline constexpr unsigned BRIDGES=5,ENDPOINTS=10;
enum class NODE : unsigned { CPU,NORTHBRIDGE,MEMORY,SOUTHBRIDGE,PERIPHERALS };
enum class DOMAIN_KIND : unsigned { NETWORK,DEVICE,DREAM,GAME };
enum class STATUS { HOLD,EXACT,INVALID,CONTRADICTED };
struct ROUTE {U subject{},revision{};DOMAIN_KIND domain{};U link[BRIDGES]{};unsigned turns[BRIDGES]{};};
struct BRIDGE {NODE from{},to{};unsigned vertex_a{},vertex_b{};L::WITNESS twist{};};
struct RECEIPT {ROUTE route{};BRIDGE bridge[BRIDGES]{};STATUS state=STATUS::HOLD;};
inline constexpr auto STAR=G::build();
constexpr bool valid(const ROUTE& r) noexcept {
 if(!r.subject||!r.revision||static_cast<unsigned>(r.domain)>3)return false;
 for(unsigned i=0;i<BRIDGES;++i){
  if(!r.link[i])return false;
  for(unsigned j=0;j<i;++j)if(r.link[i]==r.link[j])return false;
 }
 return true;
}
constexpr bool same(const ROUTE& a,const ROUTE& b) noexcept {
 if(a.subject!=b.subject||a.revision!=b.revision||a.domain!=b.domain)return false;
 for(unsigned i=0;i<BRIDGES;++i)if(a.link[i]!=b.link[i]||a.turns[i]!=b.turns[i])return false;
 return true;
}
constexpr STATUS build(const ROUTE& r,RECEIPT& out) noexcept {
 if(!valid(r))return STATUS::INVALID;
 RECEIPT q{};q.route=r;
 for(unsigned i=0;i<BRIDGES;++i){
  auto& b=q.bridge[i];b.from=static_cast<NODE>(i);b.to=static_cast<NODE>((i+1)%BRIDGES);
  auto edge=STAR.boundary[2*i];b.vertex_a=edge.a;b.vertex_b=edge.b;
  if(L::build({edge.a,edge.b},{r.link[i],r.revision,0,r.turns[i],true},b.twist)!=L::STATUS::EXACT)return STATUS::INVALID;
 }
 q.state=STATUS::EXACT;out=q;return STATUS::EXACT;
}
constexpr STATUS verify(const RECEIPT& q,const ROUTE& r,DOMAIN_KIND domain,U subject,U revision) noexcept {
 if(!valid(r)||r.domain!=domain||r.subject!=subject||r.revision!=revision)return STATUS::INVALID;
 if(q.state==STATUS::HOLD)return STATUS::HOLD;
 if(q.state!=STATUS::EXACT||!same(q.route,r))return STATUS::CONTRADICTED;
 for(unsigned i=0;i<BRIDGES;++i){
  auto edge=STAR.boundary[2*i];const auto& b=q.bridge[i];L::PAIR recovered{};
  if(b.from!=static_cast<NODE>(i)||b.to!=static_cast<NODE>((i+1)%BRIDGES)||b.vertex_a!=edge.a||b.vertex_b!=edge.b||
   L::recover(b.twist,{edge.a,edge.b},{r.link[i],r.revision,0,r.turns[i],true},recovered)!=L::STATUS::EXACT)return STATUS::CONTRADICTED;
 }
 return STATUS::EXACT;
}
constexpr bool fixtures() noexcept {
 ROUTE r{7,2,DOMAIN_KIND::GAME,{11,12,13,14,15},{0,1,2,3,4}};RECEIPT q{};
 if(build(r,q)!=STATUS::EXACT||verify(q,r,DOMAIN_KIND::GAME,7,2)!=STATUS::EXACT)return false;
 unsigned mask=0;
 for(const auto& b:q.bridge){mask|=1u<<(b.vertex_a-1);mask|=1u<<(b.vertex_b-1);}
 if(mask!=1023||verify(q,r,DOMAIN_KIND::DEVICE,7,2)!=STATUS::INVALID)return false;
 for(unsigned i=0;i<BRIDGES;++i){auto bad=q;bad.bridge[i].twist.endpoint.positive++;if(verify(bad,r,DOMAIN_KIND::GAME,7,2)!=STATUS::CONTRADICTED)return false;}
 auto dup=r;dup.link[4]=dup.link[0];return build(dup,q)==STATUS::INVALID&&verify(q,r,DOMAIN_KIND::GAME,7,2)==STATUS::EXACT;
}
static_assert(G::incidence(STAR)&&GLYPH[1]==L::SYMBOL&&fixtures());
}
