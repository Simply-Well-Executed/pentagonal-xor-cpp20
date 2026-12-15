// SPDX-License-Identifier: 0BSD
#pragma once
#include "THAIZARKEEPERS.hpp"
#include "BOOLEANSTAR.hpp"
namespace GLONASS::TIMETHARVING {
namespace T=::DAVINCI::OPTIMAL::THAIZARKEEPERS;
namespace B=::swe::geometry::booleanstar;
using U=T::U;
enum class MODE { OFF,SELECTED,ALL };
enum class FOLD { XX,XY };
enum class STAR:unsigned { QUIS,NEXUS,VERITAS,TEMPUS,LOCUS,QUAERO,RESPONDEO };
enum class STATUS { DISABLED,HOLD,READY,CONTRADICTED };
struct WITNESS {bool present=false,value=false;};
struct KEY {U catalog{},object{},revision{},datum{};};
constexpr bool valid(KEY k) noexcept{return k.catalog&&k.object&&k.revision&&k.datum;}
constexpr bool same(KEY a,KEY b) noexcept {
 return a.catalog==b.catalog&&a.object==b.object&&a.revision==b.revision&&a.datum==b.datum;
}
struct POLICY {MODE mode=MODE::OFF;U protocol{},clock_source{};};
struct STAMP {KEY key{};U protocol{},clock_source{};T::CLOCK clock{};bool present=false;};
struct REPORT {STATUS status=STATUS::HOLD;STAMP stamp{};B::RESULT five{},seven{};};
// XX reverses P order; XY swaps P1/P2 and P4/P5, leaving P3 fixed.
// Q witnesses retain their own coordinates. These are proposed reversible
// presentation permutations, not alterations of the meaning of the gates.
constexpr unsigned coordinate(FOLD f,unsigned i) noexcept {
 if(i>=5)return i;
 return f==FOLD::XX?4-i:(i==0?1:i==1?0:i==3?4:i==4?3:2);
}
constexpr bool fold(FOLD f,const WITNESS (&source)[7],WITNESS (&out)[7]) noexcept {
 if(f!=FOLD::XX&&f!=FOLD::XY)return false;
 WITNESS temp[7]{};
 for(unsigned i=0;i<7;++i)temp[coordinate(f,i)]=source[i];
 for(unsigned i=0;i<7;++i)out[i]=temp[i];return true;
}
constexpr B::RESULT combine(const WITNESS (&w)[7],unsigned n) noexcept {
 if(n>7)return {B::STATUS::INVALID,false};
 B::STEP steps[7]{};bool rejected=false;
 for(unsigned i=0;i<n;++i){
  steps[i]={B::OP::AND,w[i].value,w[i].present};
  rejected|=w[i].present&&!w[i].value;
 }
 if(rejected)return {B::STATUS::READY,false};
 return B::chain(true,steps,n).result;
}
// Host samples a clock only when requested. Logical femtosecond representation
// does not imply physical femtosecond precision. No OS or network calls.
constexpr bool requested(POLICY p,bool selected) noexcept {
 return p.mode==MODE::ALL||(p.mode==MODE::SELECTED&&selected);
}
constexpr REPORT harvest(POLICY p,bool selected,KEY key,FOLD f,
 const WITNESS (&canonical)[7],const T::CLOCK* observed) noexcept {
 REPORT r{};
 if(unsigned(p.mode)>unsigned(MODE::ALL)||!valid(key)){r.status=STATUS::CONTRADICTED;return r;}
 if(!requested(p,selected)){r.status=STATUS::DISABLED;return r;}
 if(!p.protocol||!p.clock_source){r.status=STATUS::CONTRADICTED;return r;}
 WITNESS folded[7]{};
 if(!fold(f,canonical,folded)){r.status=STATUS::CONTRADICTED;return r;}
 r.five=combine(folded,5);r.seven=combine(folded,7);
 if((r.seven.status==B::STATUS::READY&&!r.seven.value)||
    (observed&&!T::VALID(*observed))){r.status=STATUS::CONTRADICTED;return r;}
 if(!observed||r.seven.status!=B::STATUS::READY||!r.seven.value)return r;
 r.stamp={key,p.protocol,p.clock_source,*observed,true};r.status=STATUS::READY;return r;
}
// Timestamp absence is explicit; zero is a valid logical time, not absence.
// Timestamping is metadata, never a replacement for canonical datum identity.
inline constexpr bool RELEASE_HOLD=true;
}
