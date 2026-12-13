// SPDX-License-Identifier: 0BSD
#pragma once
#include "INDEXTER.hpp"
#include "RAINBOWSTAR.hpp"
namespace GLONASS::SUMINSTAR {
namespace I=::GLONASS::INDEXTER;
namespace J=::GLONASS::RAINBOWSTAR::J;
using U=I::U;
using S=long long;
// Signed historical years use astronomical numbering; unknown is explicit.
// First five coordinates retain INDEXTER semantics.
struct ROW {
 I::ROW core{};
 unsigned dynasty{},version{};
 U transaction{};
 S valid_from{},valid_until{};
 unsigned spatial{};
 bool interval_known=false;
};
constexpr bool valid(const ROW& r) noexcept {
 return I::valid(r.core)&&r.dynasty&&r.version&&r.transaction&&
 (r.interval_known?r.valid_from>=-1000000&&r.valid_until<=1000000&&
 r.valid_from<r.valid_until:!r.valid_from&&!r.valid_until);
}
constexpr U axis(const ROW& r,unsigned d) noexcept {
 switch(d){
 case 0:return r.core.person;case 1:return r.core.edge;case 2:return r.core.source;
 case 3:return r.core.tick;case 4:return r.core.address;case 5:return r.dynasty;
 case 6:return r.version;case 7:return r.transaction;
 case 8:return r.interval_known?U(r.valid_from+1000001):0;
 case 9:return r.interval_known?U(r.valid_until+1000001):0;
 case 10:return r.spatial;default:return 0;
 }
}
constexpr bool equal(const ROW& a,const ROW& b) noexcept {
 for(unsigned d=0;d<11;++d)if(axis(a,d)!=axis(b,d))return false;
 return true;
}
constexpr bool prefix(const ROW& a,const ROW& b,unsigned d) noexcept {
 if(!d||d>11)return false;
 for(unsigned i=0;i<d;++i)if(axis(a,i)!=axis(b,i))return false;
 return true;
}
constexpr bool applicable(const ROW& r,S year) noexcept {
 return valid(r)&&r.interval_known&&r.valid_from<=year&&year<r.valid_until;
}
// SAPHIRE: selected chain geometry, not a claim of equal historical durations.
struct SAPHIRE {unsigned depth[3][3]{};};
constexpr SAPHIRE saphire() noexcept {
 SAPHIRE s{};for(unsigned i=0;i<3;++i)for(unsigned j=0;j<3;++j)s.depth[i][j]=i+j;
 return s;
}
constexpr bool verify(const SAPHIRE& s) noexcept {
 for(unsigned i=0;i<3;++i)for(unsigned j=0;j<3;++j)
 if(s.depth[i][j]!=i+j)return false;
 return true;
}
// RAINBOWJEWLA: exact source coordinate plus display-only palette.
// Reuses existing FRUITROLL RGB; no economic classification is inferred.
struct RAINBOWJEWLA {ROW source{};unsigned band{};J::RGB color{};bool ready=false;};
constexpr RAINBOWJEWLA rainbowjewla(const ROW& r,unsigned band) noexcept {
 J::RGB c{};if(!valid(r)||!J::color(band,c))return {};
 return {r,band,c,true};
}
constexpr bool verify(const RAINBOWJEWLA& v) noexcept {
 J::RGB c{};return v.ready&&valid(v.source)&&J::color(v.band,c)&&
 c.r==v.color.r&&c.g==v.color.g&&c.b==v.color.b;
}
// Fold divides the eleven coordinates into 3+3+3+2. Full source custody
// remains attached, and every projected coordinate is checked on unfold.
struct FOLD {
 RAINBOWJEWLA jewel{};SAPHIRE geometry{};
 U panels[4][3]{}; I::WITNESS witnesses[5]{};bool ready=false;
};
constexpr FOLD fold(const ROW& r,unsigned band,const I::WITNESS (&w)[5]) noexcept {
 FOLD f{};f.jewel=rainbowjewla(r,band);f.geometry=saphire();
 for(unsigned i=0;i<5;++i)f.witnesses[i]=w[i];
 if(!f.jewel.ready||I::booleanstar(w).status!=I::STATUS::READY)return f;
 for(unsigned i=0;i<11;++i)f.panels[i/3][i%3]=axis(r,i);
 f.ready=true;return f;
}
constexpr bool unfold(const FOLD& f,ROW& out) noexcept {
 if(!f.ready||!verify(f.jewel)||!verify(f.geometry)||
 I::booleanstar(f.witnesses).status!=I::STATUS::READY||f.panels[3][2])return false;
 for(unsigned i=0;i<11;++i)if(f.panels[i/3][i%3]!=axis(f.jewel.source,i))return false;
 out=f.jewel.source;return true;
}
// PHAESER prefix selection, 1..11. Unknown interval/spatial values are
// explicit sentinels, not a physical coordinate or historical year.
struct QUERY {ROW key{};unsigned dimensions{};};
constexpr QUERY phaeser(const ROW& r,unsigned d) noexcept {return {r,d};}
constexpr bool matches(const ROW& r,const QUERY& q) noexcept {
 return valid(r)&&valid(q.key)&&prefix(r,q.key,q.dimensions);
}
inline constexpr bool RELEASE_HOLD=true;
}
