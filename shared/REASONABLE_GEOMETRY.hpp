// SPDX-License-Identifier: 0BSD
#pragma once
#include "REASONABLE.hpp"
#include "JUNGIAN_ROOF.hpp"
namespace REASONABLE {
namespace APERTURE {
inline constexpr unsigned MINIMUM=0,MAXIMUM=30,RESTING=30,FORECAST_LIMIT=12,IMPERFECTION=50;
}
enum class CONFIDENCE : unsigned char {NULL0,DENIED,AFFIRMED};
enum class EXPECTATION_ROUTE : unsigned char {HOLD,SUPPORTED,CONTRADICTED,DEADHOLE};
struct EXPECTATION {
    TIMELINE::TIME recorded{},target{};
    CONFIDENCE confidence{};
    bool provenance{},clock_qualified{};
};
constexpr EXPECTATION_ROUTE FORECAST(EXPECTATION e,TIMELINE::TIME present,unsigned aperture) noexcept {
    if(aperture>APERTURE::FORECAST_LIMIT)return EXPECTATION_ROUTE::HOLD;
    if(!e.clock_qualified||!e.provenance)return EXPECTATION_ROUTE::HOLD;
    if(e.recorded>present||e.target<e.recorded)return EXPECTATION_ROUTE::DEADHOLE;
    if(e.target<=present)return EXPECTATION_ROUTE::HOLD; // require actual observation
    if(e.confidence==CONFIDENCE::DENIED)return EXPECTATION_ROUTE::CONTRADICTED;
    return e.confidence==CONFIDENCE::AFFIRMED?EXPECTATION_ROUTE::SUPPORTED:EXPECTATION_ROUTE::HOLD;
}
struct PRESENT_VIEW {TIMELINE::TIME present{};unsigned aperture=APERTURE::RESTING;int axis{};bool online{};};
using X_JUNCH=SWE::psychology::roof::POINT;
constexpr bool VIEW_VALID(PRESENT_VIEW v) noexcept {return v.online&&v.aperture<=APERTURE::MAXIMUM;}
constexpr int ROTATE(PRESENT_VIEW v,int delta) noexcept {return SWE::psychology::roof::ROTATE(v.axis,delta);}
static_assert(APERTURE::RESTING<=APERTURE::MAXIMUM);
static_assert(APERTURE::FORECAST_LIMIT<=APERTURE::MAXIMUM);
}
