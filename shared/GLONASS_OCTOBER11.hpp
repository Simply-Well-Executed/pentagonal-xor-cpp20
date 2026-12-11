// SPDX-License-Identifier: 0BSD
#pragma once
namespace GLONASS::OCTOBER11 {
using U=unsigned long long;
using BYTE=unsigned char;
static_assert(sizeof(BYTE)==1&&static_cast<unsigned>(static_cast<BYTE>(~0u))==255u);
inline constexpr BYTE BOOKMARK=0b10111110;
inline constexpr unsigned REGION=2,FIRST_SLOT=4,LAST_SLOT=6,REVISION=1;
inline constexpr bool RELEASE_HOLD=true;
enum class STATUS { HOLD,EXACT,CONTRADICTED,INVALID };
struct OBSERVATION { U subject{},revision{},route{};unsigned value{};bool present=false; };
constexpr STATUS verify(OBSERVATION o,U subject,U revision,U route) noexcept {
 if(!subject||!revision||!route)return STATUS::INVALID;
 if(!o.present)return STATUS::HOLD;
 if(o.value>255||!o.subject||!o.revision||!o.route)return STATUS::INVALID;
 return o.subject==subject&&o.revision==revision&&o.route==route&&o.value==BOOKMARK
 ?STATUS::EXACT:STATUS::CONTRADICTED;
}
struct LAYER { unsigned ordinal{}; OBSERVATION observation{}; };
struct PATH { LAYER layer[7]{}; };
constexpr STATUS reconcile(const PATH& path,U subject,U revision,const U (&routes)[7]) noexcept {
 bool missing=false;
 for(unsigned i=0;i<7;++i){
  if(path.layer[i].ordinal!=i+1)return STATUS::INVALID;
  auto s=verify(path.layer[i].observation,subject,revision,routes[i]);
  if(s==STATUS::INVALID||s==STATUS::CONTRADICTED)return s;
  if(s==STATUS::HOLD)missing=true;
 }
 return missing?STATUS::HOLD:STATUS::EXACT;
}
constexpr unsigned weight(unsigned v) noexcept {
 unsigned n=0;for(unsigned i=0;i<8;++i)n+=(v>>i)&1u;return n;
}
constexpr bool fixtures() noexcept {
 if(BOOKMARK!=0xBE||BOOKMARK!=190||weight(BOOKMARK)!=6)return false;
 for(unsigned v=0;v<256;++v)
  if((verify({1,1,1,v,true},1,1,1)==STATUS::EXACT)!=(v==BOOKMARK))return false;
 PATH p{};U routes[7]{1,2,3,4,5,6,7};
 for(unsigned i=0;i<7;++i)p.layer[i]={i+1,{1,1,routes[i],BOOKMARK,true}};
 if(reconcile(p,1,1,routes)!=STATUS::EXACT)return false;
 p.layer[3].observation.present=false;
 if(reconcile(p,1,1,routes)!=STATUS::HOLD)return false;
 p.layer[3].observation.present=true;p.layer[3].observation.value=0x41;
 return reconcile(p,1,1,routes)==STATUS::CONTRADICTED;
}
static_assert(fixtures());
}
