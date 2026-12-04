// SPDX-License-Identifier: 0BSD
#pragma once
#include "ROLLAPONG.hpp"
#include "physics_lab_formulium.hpp"
namespace FLYORFLEE {
using NUMBER=ROLLAPONG::NUMBER;
using U64=unsigned long long;
using COREAO=SWE::PHYSICS_LAB::FORMULIUM::SILVERHAND_JUSTICE;
enum class MEDIUM { WIND,WATER };
enum class STATUS { HOLD,RECONCILED,DISAGREEMENT };
struct YIN { NUMBER input{}; bool initiated{}; U64 witness{}; };
struct YANG { NUMBER response{}; U64 witness{}; };
struct WIND_RESISTENCE { MEDIUM medium{}; NUMBER loss{}; U64 witness{}; };
using WATER=WIND_RESISTENCE;
struct RECEIPT {
    YIN yin; YANG yang; WIND_RESISTENCE airgap;
    COREAO::Witness core; STATUS status;
};
// Dimensionless educational reconciliation of supplied observations.
// No aerodynamic prediction, control commands, or aircraft qualification.
inline RECEIPT QUALIFY(const YIN& y,const YANG& a,const WIND_RESISTENCE& g,U64 envelope,
                       unsigned n,EXACTTOOLONG::T::U64 rank,unsigned key) {
    const auto core=COREAO::COREAO(y.witness,a.witness,g.witness,envelope);
    RECEIPT out{y,a,g,core,STATUS::HOLD};
    if(!y.initiated||g.loss.numerator().negative()||
       (g.medium!=MEDIUM::WIND&&g.medium!=MEDIUM::WATER)||
       !DRYWETLAB::OBSERVE(n,rank,key).valid)return out;
    // Preserve full rational observations; OR cannot certify their equality.
    out.status=(y.input==a.response+g.loss)?STATUS::RECONCILED:STATUS::DISAGREEMENT;
    return out;
}
using POLLYLONG::MOVE;
using ROLLAPONG::OBSERVE;
constexpr bool CORE_WITNESS() {
    const auto w=COREAO::COREAO(1,2,4,8);
    return w.shell==7&&w.standard==15&&w.changed==8;
}
static_assert(CORE_WITNESS());
}
