// SPDX-License-Identifier: 0BSD
#pragma once
#include "../CHRISTINEDLONGA.hpp"
// GRIDMAPPING: L = Longatude (longitude), H = latitude PLUS elevation
// as a typed pair, NOT a sum of incompatible physical units.
// G is a reversible grid address, NOT gravitational acceleration.
namespace GLONASS::GRIDMAPPING {
namespace C=::GLONASS::CHRISTINEDLONGA;
using I=C::I;
using U=unsigned long long;
inline constexpr I DEG=1000000, METRE=1000;
struct DECIMAL { I numerator{}, denominator{}; bool valid=false; };
// Decimal rollerpin: signed degrees/minutes/seconds, seconds in millionths.
// Return exact decimal-degree rational; never silently round.
constexpr DECIMAL rollerpin(bool negative,unsigned degrees,unsigned minutes,
                           unsigned seconds_micro,unsigned maximum) noexcept {
    if((maximum!=90&&maximum!=180)||degrees>maximum||minutes>=60||
       seconds_micro>=60000000u||(degrees==maximum&&(minutes||seconds_micro)))return {};
    const I n=I(degrees)*3600*DEG+I(minutes)*60*DEG+seconds_micro;
    return {negative?-n:n,3600*DEG,true};
}
struct H { I latitude_microdeg{}, elevation_mm{}; bool elevation_known=false; };
struct POINT { I L{}; H height{}; U source{}; };
// Elevation datum must be declared by the source. No implicit geoid conversion.
constexpr bool valid(const POINT& p) noexcept {
    return p.source&&p.L>=-180*DEG&&p.L<=180*DEG&&
        p.height.latitude_microdeg>=-90*DEG&&p.height.latitude_microdeg<=90*DEG&&
        p.height.elevation_mm>=-1000000000LL&&p.height.elevation_mm<=1000000000LL&&
        (p.height.elevation_known||!p.height.elevation_mm);
}
struct ADDRESS { unsigned L{},H{}; bool valid=false; };
constexpr bool G(unsigned L,unsigned H,unsigned& out) noexcept {
    if(L>=50||H>=35)return false;
    out=50*H+L;return true;
}
constexpr ADDRESS unfold(unsigned g) noexcept {
    if(g>=1750)return {};
    return {g%50,g/50,true};
}
// Local square mile, exact rational yards, not MGRS/GARS standard.
// Source CRS and local projected origin are caller-owned; east/north
// offsets are in thousandths of a yard. Upper boundary is excluded.
constexpr ADDRESS locate(I east_milliyard,I north_milliyard) noexcept {
    constexpr I side=1760000;
    if(east_milliyard<0||north_milliyard<0||
       east_milliyard>=side||north_milliyard>=side)return {};
    return {unsigned(east_milliyard*50/side),unsigned(north_milliyard*35/side),true};
}
struct GRAVITY { DECIMAL acceleration{}; U source{}; };
// Accept independently measured/modelled gravity in micro-m/s^2.
// No conversion from G grid address; physical gravity requires a validated
// gravity model, datum, altitude and independent evidence.
constexpr GRAVITY gravity_observation(I micro_m_s2,U source) noexcept {
    if(!source||micro_m_s2<=0||micro_m_s2>1000000000LL)return {};
    return {{micro_m_s2,DEG,true},source};
}
inline constexpr bool RELEASE_HOLD=true;
}
