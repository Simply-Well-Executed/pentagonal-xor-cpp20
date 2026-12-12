// SPDX-License-Identifier: 0BSD
#pragma once
#include "RULIEJEWELIE.hpp"
#include "QAEASER.hpp"
// CHRISTINEDLONGA: exact quarter measurement, not statistical quartiles.
// XX/XY are mathematical fold labels, not biological claims.
namespace GLONASS::CHRISTINEDLONGA {
namespace J=::GLONASS::RULIEJEWELIE;
namespace R=J::R;
using I=J::I;
// Compile-time symbolic aliases reuse the canonical implementation.
// No filesystem symlinks, copied arithmetic or runtime dispatch.
using JEWLA=J::JEWLA;
using LONGA=R::LONGA;
enum class STATUS { INVALID, DEGENERATE, OFF_GRID, QUARTILED };
struct MEASURE {
    STATUS status=STATUS::INVALID;
    I residual_low{},residual_high{}; // numerator units, denominator = scale
    I scale{};
};
constexpr MEASURE measure(I a,I b,unsigned depth,unsigned index,const J::CELL& observed) noexcept {
    if(!observed.valid||!R::BOUNDED(a)||!R::BOUNDED(b)||a>b||depth>J::MAX_DEPTH)return {};
    const I scale=1LL<<(2*depth);
    if(index>=static_cast<unsigned>(scale)||observed.denominator!=scale)return {};
    // Bounds before subtraction; |numerator| <= 1e9*4^14.
    const I limit=R::LIMIT*scale;
    if(observed.low < -limit||observed.low>limit||observed.high < -limit||
       observed.high>limit||observed.low>observed.high)return {};
    // Independent closed-form oracle; constant work, no recursive traversal.
    const I width=b-a;
    const I low=a*scale+width*index, high=low+width;
    const I dl=observed.low-low,dh=observed.high-high;
    return {dl||dh?STATUS::OFF_GRID:a==b?STATUS::DEGENERATE:STATUS::QUARTILED,dl,dh,scale};
}
// Four-child conservation and exact ordering in one denominator.
constexpr STATUS measure_four(I a,I b,const J::CELL (&cells)[4]) noexcept {
    if(!R::BOUNDED(a)||!R::BOUNDED(b)||a>b)return STATUS::INVALID;
    bool mismatch=false;
    for(unsigned i=0;i<4;++i) {
        const auto m=measure(a,b,1,i,cells[i]);
        if(m.status==STATUS::INVALID)return m.status;
        mismatch|=m.status==STATUS::OFF_GRID;
    }
    return mismatch?STATUS::OFF_GRID:a==b?STATUS::DEGENERATE:STATUS::QUARTILED;
}
// Convert the existing JEWLA into its exact recovered LONGA, preserving IDs.
// Fold routing is a separate symbolic descriptor; do not apply modulo-32
// phase arithmetic to geographic or rational coordinates.
struct CONVERSION {
    LONGA longa{};
    R::U source_id{};
    qaeaser::fold differential{};
    bool valid=false;
};
constexpr CONVERSION convert(const JEWLA& j) noexcept {
    R::HALVES h{};
    if(!J::recover(j,h))return {};
    qaeaser::fold xx{},xy{},route{};
    if(!qaeaser::XX(2,0,xx)||!qaeaser::XY(2,0,1,xy)||
       !qaeaser::compose(xx,xy,route))return {};
    return {h.longa,j.orb.longa_id,route,true};
}
inline constexpr bool RELEASE_HOLD=true;
}
