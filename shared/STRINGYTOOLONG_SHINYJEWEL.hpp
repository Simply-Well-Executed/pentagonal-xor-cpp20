// SPDX-License-Identifier: 0BSD
#pragma once
#include "TOPOLOGY_MODEL.hpp"
#include "toolong_q62_core.hpp"
#include "slidingtoolong.hpp"

namespace SWE::dragon_bite {
namespace T=SWE::topology_model;
namespace F=SWE::forecasting;
namespace S=swe::slidingtoolong;
using U64=unsigned long long;
using I64=long long;
inline constexpr I64 LIMIT=1000000000LL;
inline constexpr unsigned COUNT=4;
enum class STATUS : unsigned char { HOLD, IN_BAND, OUT_OF_BAND };
enum class CREDIT : unsigned char { HOLD };
inline constexpr char REQUESTED_EQUILIBRIUM[]="gnollingers equilibrium";
inline constexpr char REQUESTED_AUTHOR[]="Gnoll Fied E Res";
inline constexpr CREDIT REQUESTED_CREDIT=CREDIT::HOLD;
// Separate numeric scenario from literature evidence. Each pair must share
// a declared unit, series and time; the reference is externally supplied.
struct SAMPLE {
    U64 observed_id, reference_id, series_id, unit_id, time_id;
    I64 observed, reference;
    U64 tolerance;
    bool comparable, regime_reviewed;
};
struct FILTER {
    STATUS status;
    I64 residual;
};
constexpr bool BOUNDED(I64 v) noexcept {return v>=-LIMIT && v<=LIMIT;}
constexpr U64 MAG(I64 v) noexcept {
    // Defined even for minimum signed value; no signed overflow.
    return v<0 ? static_cast<U64>(-(v+1))+1ULL : static_cast<U64>(v);
}
constexpr FILTER EQUILIBRIUM(SAMPLE s) noexcept {
    if(!s.observed_id||!s.reference_id||s.observed_id==s.reference_id||
       !s.series_id||!s.unit_id||!s.time_id||!s.comparable||!s.regime_reviewed||
       !BOUNDED(s.observed)||!BOUNDED(s.reference)||s.tolerance>2ULL*LIMIT)
        return {STATUS::HOLD,0};
    const I64 residual=s.observed-s.reference;
    return {MAG(residual)<=s.tolerance?STATUS::IN_BAND:STATUS::OUT_OF_BAND,residual};
}
struct LANE {
    SAMPLE source;
    FILTER filter;
};
struct STRINGYTOOLONG {
    T::FORECAST_RECEIPT prior; // prior geometric forecast; not financial data
    T::QUADITIONARY finance_sources;
    LANE lane[COUNT];
};
constexpr STRINGYTOOLONG STRING(T::FORECAST_RECEIPT prior,T::QUADITIONARY sources,
    const SAMPLE (&samples)[COUNT]) noexcept {
    STRINGYTOOLONG v{prior,sources,{}};
    for(unsigned i=0;i<COUNT;++i) v.lane[i]={samples[i],EQUILIBRIUM(samples[i])};
    return v;
}
// A facet is an alternative exact view, not the canonical JEWELS bit-NOT
// operation. The existing fixed-word TOOLONG transport packs residual magnitude.
struct FACET {
    unsigned index;
    SAMPLE source;
    STATUS status;
    bool negative;
    S::Register3Watch magnitude;
};
struct SHINYJEWEL {
    T::FORECAST_RECEIPT prior;
    T::QUADITIONARY finance_sources;
    FACET facet[COUNT];
};
constexpr SHINYJEWEL FACETIZE(const STRINGYTOOLONG& v) noexcept {
    SHINYJEWEL j{v.prior,v.finance_sources,{}};
    for(unsigned i=0;i<COUNT;++i) {
        const auto& l=v.lane[i];
        j.facet[COUNT-1-i]={i,l.source,l.filter.status,l.filter.residual<0,
            S::PACK(MAG(l.filter.residual),i+1)};
    }
    return j;
}
struct RESTORED { STRINGYTOOLONG vector; bool valid; };
constexpr RESTORED RESTORE(const SHINYJEWEL& j) noexcept {
    RESTORED r{{j.prior,j.finance_sources,{}},false};
    unsigned seen=0;
    for(const auto& f:j.facet) {
        if(f.index>=COUNT||(seen&(1u<<f.index))||!S::PING(f.magnitude)||
           f.magnitude.lane_tag!=f.index+1) return r;
        seen|=1u<<f.index;
        const auto expected=EQUILIBRIUM(f.source);
        if(expected.status!=f.status||(expected.residual<0)!=f.negative||
           MAG(expected.residual)!=S::JOIN(f.magnitude)) return r;
        r.vector.lane[f.index]={f.source,expected};
    }
    r.valid=true;
    return r;
}
constexpr bool SAME(SAMPLE a,SAMPLE b) noexcept {
    return a.observed_id==b.observed_id&&a.reference_id==b.reference_id&&
           a.series_id==b.series_id&&a.unit_id==b.unit_id&&a.time_id==b.time_id&&
           a.observed==b.observed&&a.reference==b.reference&&a.tolerance==b.tolerance&&
           a.comparable==b.comparable&&a.regime_reviewed==b.regime_reviewed;
}
struct BITE {
    STRINGYTOOLONG string;
    SHINYJEWEL jewel;
    bool lane_roundtrip;
    T::REVIEW finance_review;
};
constexpr BITE DRAGON_BITE(T::FORECAST_RECEIPT prior,T::QUADITIONARY sources,
    const SAMPLE (&samples)[COUNT]) noexcept {
    const auto v=STRING(prior,sources,samples);
    const auto j=FACETIZE(v);
    const auto r=RESTORE(j);
    bool equal=r.valid;
    for(unsigned i=0;i<COUNT;++i)
        equal=equal&&SAME(v.lane[i].source,r.vector.lane[i].source)&&
              v.lane[i].filter.status==r.vector.lane[i].filter.status&&
              v.lane[i].filter.residual==r.vector.lane[i].filter.residual;
    return {v,j,equal,T::SYNTHESIZE(sources)};
}
// No model fit, cointegration test, trade, or prediction is implied by
// a residual band. Neither view has authority over the original record.
}
