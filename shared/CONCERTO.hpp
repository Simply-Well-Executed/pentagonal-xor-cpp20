// SPDX-License-Identifier: 0BSD
#pragma once
#include "YURGUL.hpp"
#include "INFINITI_RATIONAL.hpp"
#include "THAIZARKEEPERS.hpp"
#include "SUMMERDINGTINGSTAR.hpp"
namespace GLONASS::CONCERTO {
namespace R=::SWE::economics::INFINITI_RATIONAL;
namespace T=::DAVINCI::OPTIMAL::THAIZARKEEPERS;
namespace S=::GLONASS::SUMSTAR;
using U=R::U;
inline constexpr bool RELEASE_HOLD=true;
enum class DOMAIN { MODEL_LUNAR32, MODEL_YEAR384, SYNODIC_REFERENCE, TROPICAL_REFERENCE };
enum class STATUS { HOLD,REJECTED,EXACT };
struct PERIOD {DOMAIN domain{};U numerator_seconds{},denominator{},source{},protocol{};bool approximate{};};
// Reference approximations, not measured ephemerides or universal periods.
// 29.53059 and 365.2422 conventional 86400-second days.
constexpr PERIOD period(DOMAIN d,U source,U protocol)noexcept{
 switch(d){
 case DOMAIN::MODEL_LUNAR32:return {d,2764800,1,source,protocol,false};
 case DOMAIN::MODEL_YEAR384:return {d,33177600,1,source,protocol,false};
 case DOMAIN::SYNODIC_REFERENCE:return {d,2953059ULL*86400,100000,source,protocol,true};
 case DOMAIN::TROPICAL_REFERENCE:return {d,3652422ULL*86400,10000,source,protocol,true};
 }return {};
}
constexpr bool valid(PERIOD p)noexcept{
 auto q=period(p.domain,p.source,p.protocol);
 return p.source&&p.protocol&&p.numerator_seconds&&p.denominator&&p.numerator_seconds==q.numerator_seconds&&p.denominator==q.denominator&&p.approximate==q.approximate;
}
template<unsigned N> struct PHASE {
 DOMAIN domain{};R::NAT<N> cycle{};R::RATIONAL<N> fraction{};
 U source{},protocol{};bool approximate{};
};
template<unsigned N> constexpr STATUS project(T::CLOCK elapsed,PERIOD p,PHASE<N>&out)noexcept{
 if(!T::VALID(elapsed)||!valid(p))return STATUS::REJECTED;
 R::RATIONAL<N> sec{},fs{},time{},duration{},cycles{};
 if(R::make(false,elapsed.seconds,1,sec)!=R::STATE::EXACT||
 R::make(false,elapsed.femtoseconds,T::FS_PER_SECOND,fs)!=R::STATE::EXACT||
 R::sum(sec,fs,time)!=R::STATE::EXACT||
 R::make(false,p.numerator_seconds,p.denominator,duration)!=R::STATE::EXACT||
 R::quotient(time,duration,cycles)!=R::STATE::EXACT)return STATUS::HOLD;
 PHASE<N> r{};r.domain=p.domain;r.source=p.source;r.protocol=p.protocol;r.approximate=p.approximate;
 R::NAT<N> rem{};
 if(!R::divmod(cycles.numerator,cycles.denominator,r.cycle,rem))return STATUS::HOLD;
 r.fraction.numerator=rem;r.fraction.denominator=cycles.denominator;
 if(R::normalize(r.fraction)!=R::STATE::EXACT)return STATUS::HOLD;
 out=r;return STATUS::EXACT;
}
struct MODEL_COORD {QUARTERPHASE::COORD phase{};YEARICLE::COORD year{};YURGUL::COORD group{};};
constexpr bool model(T::CLOCK elapsed,U span,MODEL_COORD&out)noexcept{
 if(!T::VALID(elapsed))return false;
 MODEL_COORD r{};r.phase=QUARTERPHASE::split(elapsed.seconds,elapsed.femtoseconds);
 r.year=YEARICLE::split(r.phase.month);
 if(!YURGUL::split(r.year.year,span,r.group))return false;
 out=r;return true;
}
constexpr bool recover(const MODEL_COORD&c,T::CLOCK&out)noexcept{
 U year=0,month=0,seconds=0,fs=0;
 if(!YURGUL::join(c.group,year)||year!=c.year.year||!YEARICLE::join(c.year,month)||
 month!=c.phase.month||!QUARTERPHASE::join(c.phase,seconds,fs))return false;
 T::CLOCK r{seconds,fs};if(!T::VALID(r))return false;out=r;return true;
}
// Same logical origin, not forced synchronization or wall-clock measurement.
struct TIMED_WITNESS {S::WITNESS witness{};T::CLOCK elapsed{};U origin{};};
constexpr bool ordered(const TIMED_WITNESS(&w)[5])noexcept{
 S::WITNESS receipts[5]{};
 for(unsigned i=0;i<5;++i){
 if(!w[i].origin||w[i].origin!=w[0].origin||!T::VALID(w[i].elapsed)||
 !S::valid(w[i].witness)||!S::same(w[0].witness.context,w[i].witness.context)||
 (i&&T::LESS(w[i].elapsed,w[i-1].elapsed)))return false;
 receipts[i]=w[i].witness;
 }
 return SUMMERDINGTINGSTAR::ordered(receipts,5);
}
}
