// SPDX-License-Identifier: 0BSD
#pragma once
#include "CONCERTO.hpp"
#include "TIMETHARVING.hpp"
namespace GLONASS::CONCERTO::TEMPORAL {
namespace K=::GLONASS::TIMETHARVING;
// Logical elapsed time only. No implied UTC, civil epoch or hardware precision.
enum class SCALE:U { LOGICAL_ELAPSED=1 };
enum class ROLE:U { EVENT=1,OBSERVATION=2,TRANSACTION=3,PUBLICATION=4 };
enum class STATUS { HOLD,REJECTED,EXACT,INCOMPARABLE };
struct BASIS {
 U origin{},clock_source{},protocol{};
 SCALE scale{};
};
struct IDENTITY {K::KEY key{};U source{},revision{};ROLE role{};};
struct RECORD {
 IDENTITY identity{};
 BASIS basis{};
 T::CLOCK elapsed{};
 bool present=false;
};
constexpr bool valid(BASIS b) noexcept {
 return b.origin&&b.clock_source&&b.protocol&&b.scale==SCALE::LOGICAL_ELAPSED;
}
constexpr bool same(BASIS a,BASIS b) noexcept {
 return a.origin==b.origin&&a.clock_source==b.clock_source&&
 a.protocol==b.protocol&&a.scale==b.scale;
}
constexpr bool valid(IDENTITY i) noexcept {
 return K::valid(i.key)&&i.source&&i.revision&&
 U(i.role)>=U(ROLE::EVENT)&&U(i.role)<=U(ROLE::PUBLICATION);
}
constexpr bool same(IDENTITY a,IDENTITY b) noexcept {
 return K::same(a.key,b.key)&&a.source==b.source&&a.revision==b.revision&&a.role==b.role;
}
constexpr bool same(T::CLOCK a,T::CLOCK b) noexcept {
 return a.seconds==b.seconds&&a.femtoseconds==b.femtoseconds;
}
constexpr STATUS assess(const RECORD& r) noexcept {
 if(!valid(r.identity)||!valid(r.basis)||!T::VALID(r.elapsed))return STATUS::REJECTED;
 if(!r.present)return r.elapsed.seconds||r.elapsed.femtoseconds?STATUS::REJECTED:STATUS::HOLD;
 return STATUS::EXACT;
}
// Source stamp lacks an origin; caller explicitly supplies the basis.
constexpr STATUS bind(const K::STAMP& stamp,IDENTITY identity,BASIS basis,RECORD& out) noexcept {
 if(!valid(identity)||!valid(basis)||!K::same(stamp.key,identity.key)||
 stamp.protocol!=basis.protocol||stamp.clock_source!=basis.clock_source)
 return STATUS::REJECTED;
 RECORD r{identity,basis,stamp.clock,stamp.present};
 const auto s=assess(r);
 if(s==STATUS::EXACT)out=r;
 return s;
}
constexpr STATUS stamp(const RECORD& r,K::STAMP& out) noexcept {
 const auto s=assess(r);if(s!=STATUS::EXACT)return s;
 out={r.identity.key,r.basis.protocol,r.basis.clock_source,r.elapsed,true};
 return STATUS::EXACT;
}
// Chronological comparison is scoped to identical basis and timestamp role.
// Never use this as a transaction sequence or object-identity comparator.
constexpr STATUS compare(const RECORD& a,const RECORD& b,int& out) noexcept {
 const auto x=assess(a),y=assess(b);
 if(x==STATUS::REJECTED||y==STATUS::REJECTED)return STATUS::REJECTED;
 if(x!=STATUS::EXACT||y!=STATUS::EXACT)return STATUS::HOLD;
 if(!same(a.basis,b.basis)||a.identity.role!=b.identity.role)return STATUS::INCOMPARABLE;
 out=T::LESS(a.elapsed,b.elapsed)?-1:T::LESS(b.elapsed,a.elapsed)?1:0;
 return STATUS::EXACT;
}
struct MODEL_VIEW {
 IDENTITY identity{};BASIS basis{};
 MODEL_COORD coordinate{};
};
constexpr STATUS project(const RECORD& r,U span,MODEL_VIEW& out) noexcept {
 const auto s=assess(r);if(s!=STATUS::EXACT)return s;
 if(!span)return STATUS::REJECTED;
 MODEL_VIEW v{r.identity,r.basis,{}};
 if(!CONCERTO::model(r.elapsed,span,v.coordinate))return STATUS::REJECTED;
 out=v;return STATUS::EXACT;
}
constexpr STATUS recover(const MODEL_VIEW& v,RECORD& out) noexcept {
 if(!valid(v.identity)||!valid(v.basis))return STATUS::REJECTED;
 T::CLOCK elapsed{};
 if(!CONCERTO::recover(v.coordinate,elapsed))return STATUS::REJECTED;
 out={v.identity,v.basis,elapsed,true};return STATUS::EXACT;
}
constexpr STATUS verify(const RECORD& expected,const MODEL_VIEW& view) noexcept {
 const auto s=assess(expected);if(s!=STATUS::EXACT)return s;
 RECORD r{};const auto v=recover(view,r);if(v!=STATUS::EXACT)return v;
 return same(expected.identity,r.identity)&&same(expected.basis,r.basis)&&
 same(expected.elapsed,r.elapsed)?STATUS::EXACT:STATUS::REJECTED;
}
inline constexpr bool RELEASE_HOLD=true;
}
