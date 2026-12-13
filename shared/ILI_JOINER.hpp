// SPDX-License-Identifier: 0BSD
#pragma once
namespace GLONASS::ILI_JOINER {
using U=unsigned long long;
// New uppercase protocol; never normalize to legacy lowercase SUNGMISTAR.
inline constexpr char32_t GLYPH[3]={U'I',U'\u0141',U'I'};
inline constexpr unsigned char UTF8[4]={0x49,0xc5,0x81,0x49};
inline constexpr U PROTOCOL=0x494c4a0000010141ULL;
enum class KIND:unsigned { PARENT=1,MARRIAGE,SIBLING,SUCCESSION };
enum class STATE:unsigned { HOLD=1,ATTESTED,TRADITIONAL,DISPUTED,INFERRED };
struct KEY {U catalog{},person{};};
constexpr bool equal(KEY a,KEY b) noexcept{return a.catalog==b.catalog&&a.person==b.person;}
struct EVENT {
 U id{},revision{},claim{},source{},review{};
 KEY left{},right{};
 KIND kind{};STATE state{};
 U office{};
};
constexpr bool symmetric(KIND k) noexcept{return k==KIND::MARRIAGE||k==KIND::SIBLING;}
constexpr bool valid(const EVENT& e) noexcept {
 return e.id&&e.revision&&e.claim&&e.source&&e.left.catalog&&e.left.person&&
 e.right.catalog&&e.right.person&&!equal(e.left,e.right)&&
 unsigned(e.kind)>=1&&unsigned(e.kind)<=4&&unsigned(e.state)>=1&&unsigned(e.state)<=5&&
 ((e.kind==KIND::SUCCESSION)==(e.office!=0));
}
constexpr bool same(const EVENT& a,const EVENT& b) noexcept {
 return a.id==b.id&&a.revision==b.revision&&a.claim==b.claim&&a.source==b.source&&
 a.review==b.review&&equal(a.left,b.left)&&equal(a.right,b.right)&&
 a.kind==b.kind&&a.state==b.state&&a.office==b.office;
}
constexpr bool relates(const EVENT& e,KEY a,KEY b) noexcept {
 return valid(e)&&((equal(e.left,a)&&equal(e.right,b))||
 (symmetric(e.kind)&&equal(e.left,b)&&equal(e.right,a)));
}
// Exact unsigned coordinate wire, not raw struct bytes. No inference or authentication.
inline constexpr unsigned WIDTH=13;
struct WIRE {U lane[WIDTH]{};};
constexpr bool encode(const EVENT& e,WIRE& out) noexcept {
 if(!valid(e))return false;
 out={{PROTOCOL,e.id,e.revision,e.claim,e.source,e.review,e.left.catalog,e.left.person,
 e.right.catalog,e.right.person,unsigned(e.kind),unsigned(e.state),e.office}};return true;
}
constexpr bool decode(const WIRE& w,EVENT& out) noexcept {
 const auto& x=w.lane;
 if(x[0]!=PROTOCOL||x[10]<1||x[10]>4||x[11]<1||x[11]>5)return false;
 EVENT e{x[1],x[2],x[3],x[4],x[5],{x[6],x[7]},{x[8],x[9]},KIND(x[10]),STATE(x[11]),x[12]};
 if(!valid(e))return false;out=e;return true;
}
inline constexpr bool RELEASE_HOLD=true;
}
