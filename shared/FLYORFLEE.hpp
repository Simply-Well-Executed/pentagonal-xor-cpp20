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

// BARREL_ROLL: reversible symbolic register traversal only.
// TAKEOFF and LANDING name inverse data operations, not flight maneuvers.
namespace FLYORFLEE::BARREL_ROLL {
namespace S=EXACTTOOLONG::S;
struct TRAVERSAL {
    S::Register3Watch source{}, forward{}, reverse{};
    unsigned width{};
    bool valid{};
};
constexpr TRAVERSAL TAKEOFF(S::Register3Watch source,unsigned width) noexcept {
    if(!S::PING(source)||(width!=8&&width!=16&&width!=24))
        return {source,{},{},width,false};
    const auto forward=S::SLIDE(source,width);
    return {source,forward,{},width,S::PING(forward)};
}
constexpr TRAVERSAL LANDING(TRAVERSAL t) noexcept {
    if(!t.valid||!S::PING(t.source)||!S::PING(t.forward)||
       (t.width!=8&&t.width!=16&&t.width!=24)){t.valid=false;return t;}
    t.reverse=S::UNSLIDE(t.forward,t.width);
    t.valid=S::PING(t.reverse)&&S::JOIN(t.reverse)==S::JOIN(t.source)&&
        t.reverse.lane_tag==t.source.lane_tag&&t.reverse.watchdog==t.source.watchdog;
    return t;
}
constexpr bool RECONCILE(const TRAVERSAL& t,unsigned n,EXACTTOOLONG::T::U64 rank,unsigned key) noexcept {
    const auto expected=LANDING(t);
    return expected.valid&&S::PING(t.reverse)&&
        S::JOIN(t.reverse)==S::JOIN(expected.reverse)&&
        t.reverse.lane_tag==expected.reverse.lane_tag&&
        t.reverse.watchdog==expected.reverse.watchdog&&
        DRYWETLAB::OBSERVE(n,rank,key).valid;
}
constexpr bool REGRESSION() noexcept {
    const auto p=S::PACK(0x0123456789abcdefULL,0xa501u);
    constexpr auto key=EXACTTOOLONG::A::H::E::NORTH_KEY;
    for(unsigned width=8;width<=24;width+=8){
        const auto t=TAKEOFF(p,width);
        if(RECONCILE(t,3,0,key))return false;
        const auto r=LANDING(t);
        if(!RECONCILE(r,3,0,key)||RECONCILE(r,13,0,key))return false;
        auto bad=r;bad.forward.lane_lo^=1u;
        if(RECONCILE(bad,3,0,key))return false;
    }
    return !TAKEOFF(p,0).valid&&!TAKEOFF(p,32).valid;
}
static_assert(REGRESSION());
}

// FLYING: bounded display-only propeller and stick metaphor.
// YIN/YANG below are display labels, not the outer physical observations.
// No aircraft dynamics, control law, physical units, or real-time guarantee.
namespace FLYORFLEE::FLYING {
struct FRAME { unsigned phase{}, yin{}, yang{}, acceleration{}; };
constexpr bool VALID(const FRAME& f) noexcept {
    return f.phase<4&&f.yin<4&&f.yang<4&&f.acceleration<4;
}
enum class TICK { HOLD, ADVANCED };
constexpr TICK STEP(FRAME& f,bool enabled) noexcept {
    if(!enabled||!VALID(f))return TICK::HOLD;
    // Four display positions. Stick selects an animation increment only.
    f.phase=(f.phase+f.acceleration)%4;
    return TICK::ADVANCED;
}
constexpr bool REGRESSION() noexcept {
    FRAME f{0,1,2,1};
    if(STEP(f,false)!=TICK::HOLD||f.phase!=0)return false;
    for(unsigned i=0;i<4;++i)if(STEP(f,true)!=TICK::ADVANCED)return false;
    if(f.phase!=0||f.yin!=1||f.yang!=2)return false;
    f.acceleration=4;
    return STEP(f,true)==TICK::HOLD&&f.phase==0;
}
static_assert(REGRESSION());
}
