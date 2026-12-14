// SPDX-License-Identifier: 0BSD
#pragma once
namespace GLONASS::PARTITION {
using U=unsigned long long;
// Explicit interpretation of the requested small/large cross pair:
// multiplication sign U+00D7; n-ary times U+2A09. Neither implies identity.
inline constexpr char32_t SMALL=U'\u00D7', GLYPH=U'\u2A09';
inline constexpr unsigned char UTF8[3]={0xE2,0xA8,0x89};
struct RANGE {U begin{},length{};};
struct MODEL {U extent{},cut{};};
constexpr bool valid(MODEL p) noexcept{return p.cut<=p.extent;}
constexpr bool split(MODEL p,RANGE& left,RANGE& right) noexcept {
 if(!valid(p)||&left==&right)return false;
 left={0,p.cut};right={p.cut,p.extent-p.cut};return true;
}
constexpr bool join(RANGE left,RANGE right,MODEL& out) noexcept {
 if(left.begin||right.begin!=left.length||right.length>~U(0)-left.length)return false;
 out={left.length+right.length,left.length};return true;
}
struct ADDRESS {unsigned part{};U local{};};
constexpr bool route(MODEL p,U index,ADDRESS& out) noexcept {
 if(!valid(p)||index>=p.extent)return false;
 out=index<p.cut?ADDRESS{0,index}:ADDRESS{1,index-p.cut};return true;
}
constexpr bool restore(MODEL p,ADDRESS a,U& out) noexcept {
 if(!valid(p)||a.part>1||a.local>=(a.part?p.extent-p.cut:p.cut))return false;
 out=a.part?p.cut+a.local:a.local;return true;
}
constexpr bool fixture() noexcept {
 for(U n=0;n<17;++n)for(U c=0;c<=n;++c){
  MODEL p{n,c},q{};RANGE a{},b{};
  if(!split(p,a,b)||!join(a,b,q)||q.extent!=n||q.cut!=c)return false;
  for(U i=0;i<n;++i){ADDRESS r{};U j=0;if(!route(p,i,r)||!restore(p,r,j)||j!=i)return false;}
  ADDRESS r{};if(route(p,n,r))return false;
 }
 MODEL q{};return !join({0,~U(0)},{~U(0),1},q)&&SMALL!=GLYPH;
}
static_assert(fixture());
inline constexpr bool RELEASE_HOLD=true;
}
