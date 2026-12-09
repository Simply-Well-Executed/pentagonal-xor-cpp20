// SPDX-License-Identifier: 0BSD
#pragma once
// GIS/STATION/001: offline qualification only; no acquisition.
namespace GLONASS::GIS::STATION {
using U32=unsigned int;
using U64=unsigned long long;
enum class Dimension:U32 {zip9,sabl,gama,hydro,civic,hazard,route,biomeasure,chronos};
enum class State:U32 {hold,verified,contradicted,not_applicable};
enum class Right:U32 {unknown,permitted,restricted};
enum class Use:U32 {view,query,store,modulate,publish,commercial};
enum class Relation:U32 {unknown,original,mirror,modulated,independent};
struct Postal {char digits[10]{};};
constexpr bool postal(const char* a,U32 na,const char* b,U32 nb,Postal& out) noexcept {
 if(!a||!b||na!=5||nb!=4)return false;
 Postal p{};
 for(U32 i=0;i<9;++i){char c=i<5?a[i]:b[i-5];if(c<'0'||c>'9')return false;p.digits[i]=c;}
 out=p;return true;
}
struct Rights {Right permission[6]{};U64 terms_revision{};bool enabled=true;};
constexpr bool admit(const Rights& r,Use u,bool commercial) noexcept {
 U32 i=static_cast<U32>(u);
 return r.enabled&&r.terms_revision!=0&&i<6&&r.permission[i]==Right::permitted&&
 (!commercial||r.permission[5]==Right::permitted);
}
struct Witness {
 U64 producer{},observation{},publication{},revision{};
 Relation relation{};
 bool lineage_verified=false;
};
constexpr bool same_observation(const Witness& a,const Witness& b) noexcept {
 return a.lineage_verified&&b.lineage_verified&&a.producer&&a.observation&&
 a.producer==b.producer&&a.observation==b.observation;
}
constexpr bool same_revision(const Witness& a,const Witness& b) noexcept {
 return same_observation(a,b)&&a.revision&&a.revision==b.revision;
}
struct Layer {Dimension dimension{};U64 authority{},dataset{},revision{};U32 srid{};Rights rights{};};
struct Receipt {
 U64 station{},lot{},source{},record{},revision{},receipt{};
 State state=State::hold;
 bool preserve_source=true;
 bool geometry_verified=false,hydraulic_verified=false;
};
constexpr bool valid_key(const Receipt& r) noexcept {
 return r.station&&r.source&&r.record&&r.revision&&r.receipt;
}
constexpr bool same_key(const Receipt& a,const Receipt& b) noexcept {
 return a.station==b.station&&a.lot==b.lot&&a.source==b.source&&a.record==b.record&&a.revision==b.revision;
}
struct Batch {
 Receipt rows[64]{};U32 count{};
 constexpr bool append(Receipt r) noexcept {
  if(count>=64||!valid_key(r)||!r.preserve_source)return false;
  for(U32 i=0;i<count;++i)if(same_key(rows[i],r)||rows[i].receipt==r.receipt)return false;
  rows[count++]=r;return true;
 }
};
static_assert(static_cast<U32>(Dimension::chronos)+1==9);
}
