// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_GRIDMAPPING.hpp"
// Exact analytical partitions, not empirical population quintiles.
// Source values and denominators remain canonical; Q is only an address.
namespace GLONASS::TOOTIFRUITIRUBIJEWELA {
namespace R=::DAVINCI::REACTOR;
using I=R::I; using U=R::U;
enum class CHROMA:unsigned { POVERTY,EARNINGS,CENSUS,HOUSING,NURSING,CONSUMER,DEBTMIGRATION,GRAVITY,SILVERTHREAD };
enum class UNIT:unsigned { USD_ANNUAL,USD_MONTHLY,USD_BALANCE,SHARE,RATIO,COUNT };
enum class EVIDENCE:unsigned { UNKNOWN,EXPLORATORY,VERIFIED,CONTRADICTED };
struct VALUE { I n{},d{}; bool known=false; };
constexpr bool valid(VALUE v) noexcept {
 return v.known ? v.n>=-R::LIMIT&&v.n<=R::LIMIT&&v.d>0&&v.d<=R::LIMIT : !v.n&&!v.d;
}
struct RECORD {
 U id{},source{},population{},period{}; CHROMA chroma{}; UNIT unit{};
 EVIDENCE evidence{}; VALUE value{};
};
constexpr bool valid(const RECORD& r) noexcept {
 return r.id&&r.source&&r.population&&r.period&&unsigned(r.chroma)<9&&unsigned(r.unit)<6&&
 unsigned(r.evidence)<4&&valid(r.value)&&
 (r.value.known==(r.evidence!=EVIDENCE::UNKNOWN))&&
 (r.unit!=UNIT::SHARE||!r.value.known||(r.value.n>=0&&r.value.n<=r.value.d));
}
struct DIGITS { unsigned a{},b{},c{},d{},e{}; bool valid=false; };
constexpr bool roll(DIGITS v,unsigned& out) noexcept {
 if(!v.valid||v.a>=5||v.b>=5||v.c>=5||v.d>=5||v.e>=5)return false;
 out=625*v.a+125*v.b+25*v.c+5*v.d+v.e;return true;
}
constexpr DIGITS unroll(unsigned q) noexcept {
 if(q>=3125)return {};
 return {q/625,(q/125)%5,(q/25)%5,(q/5)%5,q%5,true};
}
struct GRAVITY { VALUE resistance{},coverage{},shortfall{}; unsigned band{}; bool valid=false; };
// Whole USD inputs: bounded exact ratios, no floating point or rounding.
// Zero earnings means undefined resistance, known zero coverage.
constexpr GRAVITY gravity(I x,I y) noexcept {
 if(x<=0||x>R::LIMIT||y<0||y>R::LIMIT)return {};
 unsigned c=y>=x?4:unsigned(4*y/x);
 return {y?VALUE{x,y,true}:VALUE{}, {y,x,true},{x-y,1,true},c,true};
}
constexpr unsigned income_band(I usd) noexcept {
 if(usd<0||usd>R::LIMIT)return 5;
 return usd>=400000?4:unsigned(usd/100000);
}
// D and E are supplied analytical band indices; missing observations
// must not be represented as zero. Their thresholds are protocol-owned.
constexpr DIGITS partition(I x,I y,unsigned d,unsigned e) noexcept {
 const auto g=gravity(x,y);
 if(!g.valid||d>=5||e>=5)return {};
 return {income_band(x),income_band(y),g.band,d,e,true};
}
// Exact population complement, same denominator; no inferred joint rates.
constexpr VALUE complement(VALUE v) noexcept {
 if(!valid(v)||!v.known||v.n<0||v.n>v.d)return {};
 return {v.d-v.n,v.d,true};
}
struct RGB { unsigned r{},g{},b{}; };
inline constexpr RGB FRUITROLL[5]={{220,75,78},{242,154,60},{231,204,72},{80,182,139},{65,154,200}};
inline constexpr VALUE COLOR_RADIAN{314,100,true};
inline constexpr I ROTATION=0;
// Palette convention only: no trigonometric or physical gravity claim.
constexpr bool color(unsigned band,RGB& out) noexcept {
 if(band>=5)return false;out=FRUITROLL[band];return true;
}
inline constexpr bool RELEASE_HOLD=true;
}
