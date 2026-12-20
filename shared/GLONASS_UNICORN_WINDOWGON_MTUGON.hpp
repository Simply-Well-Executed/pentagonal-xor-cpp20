// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_MEMORYGON_ORIGIN.hpp"
#include "GLONASS_UNICORN_OC7.hpp"
namespace GLONASS::UNICORN::WINDOWGON_MTUGON {
namespace O=::GLONASS::MEMORYGON_ORIGIN;
using U=O::U;
inline constexpr U NS=1000000000ULL,DEN=8*NS;
// Exact quotient/remainder multiplication, without a 128-bit compiler
// extension. Reject only unrepresentable rounded results; no truncation.
constexpr bool bdp(U bits_sec,U rtt_ns,U& bytes) noexcept {
 if(!bits_sec||!rtt_ns)return false;
 U q=0,r=0,whole=bits_sec/DEN,part=bits_sec%DEN;
 for(unsigned i=64;i>0;--i){
  U bit=(rtt_ns>>(i-1))&1ULL;
  U rem=2*r+bit*part,carry=rem/DEN;
  if(q>(~U{0})/2)return false;
  q*=2;
  if(bit&&whole>~U{0}-q)return false;
  q+=bit*whole;
  if(carry>~U{0}-q)return false;
  q+=carry;r=rem%DEN;
 }
 if(r&&q==~U{0})return false;
 bytes=q+U(r!=0);return true;
}
struct WINDOW {U required{},admitted{},remaining{};bool limited{};};
// Caller supplies disjoint already-accounted process costs and actual
// transport/peer window limit. Existing 4 GiB gate remains authoritative.
constexpr bool window(U rate,U rtt,O::BUDGET occupied,U peer_limit,WINDOW& out) noexcept {
 U used{},need{};
 if(!peer_limit||!O::accounted(1,occupied,used)||!bdp(rate,rtt,need))return false;
 U free=O::BANK-used,allowed=free<peer_limit?free:peer_limit;
 U admitted=need<allowed?need:allowed;
 out={need,admitted,free-admitted,admitted<need};return true;
}
// Path MTU is an IP packet limit, not a TCP receive window. Header bytes
// include all IP/transport/options/tunnel overhead within that limit.
// Outer overhead is separately charged per packet; no IP fragmentation.
// Caller supplies observed path MTU and protocol-specific header sizes.
struct PATH {U mtu{},headers{},outer{};};
struct PLAN {U payload{},per_packet{},packets{},last{},wire{};};
constexpr bool segment(U payload,PATH p,PLAN& out) noexcept {
 if(!payload||p.mtu>65535||!p.headers||p.headers>=p.mtu||
    p.outer>~U{0}-p.headers)return false;
 U unit=p.mtu-p.headers,count=payload/unit+U(payload%unit!=0);
 U overhead=p.headers+p.outer;
 if(count>(~U{0}-payload)/overhead)return false;
 out={payload,unit,count,payload%unit?payload%unit:unit,payload+count*overhead};return true;
}
constexpr bool admit(U payload,PATH path,const WINDOW& w,OC7::CREDIT& credit,PLAN& out) noexcept {
 PLAN p{};
 // Window is outstanding payload capacity; this function is a one-shot
 // admission against a supplied remaining window, not a TCP state machine.
 if(payload>w.admitted||!segment(payload,path,p)||!credit.spend(payload,p.wire-payload))return false;
 out=p;return true;
}
constexpr bool regression() noexcept {
 U n=9;
 if(!bdp(1000000000000ULL,10000000,n)||n!=1250000000ULL||
    bdp(~U{0},~U{0},n)||n!=1250000000ULL||!bdp(1,1,n)||n!=1)return false;
 WINDOW w{};
 if(!window(1000000000000ULL,100000000,{},O::BANK,w)||
    w.required!=12500000000ULL||w.admitted!=O::BANK||!w.limited)return false;
 if(!window(1000000000ULL,100000000,{},1000000,w)||
    w.required!=12500000||w.admitted!=1000000||!w.limited)return false;
 PLAN p{};
 if(!segment(4096,{1500,40,38},p)||p.per_packet!=1460||
    p.packets!=3||p.last!=1176||p.wire!=4330||
    segment(4096,{40,40,0},p)||p.wire!=4330)return false;
 if(!segment(1132,{1280,80,38},p)||p.packets!=1||p.wire!=1250)return false;
 OC7::CREDIT c;
 if(admit(4096,{1500,40,38},w,c,p)||!c.advance(1))return false;
 U before=c.available();
 return !admit(1000001,{1500,40,38},w,c,p)&&c.available()==before&&
  admit(4096,{1500,40,38},w,c,p)&&c.available()==before-4330;
}
static_assert(regression());
inline constexpr bool NATIVE_QUALIFIED=false,PHYSICAL_TRANSPORT=false,RELEASE_HOLD=true;
}
