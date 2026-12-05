// SPDX-License-Identifier: 0BSD
#pragma once
#include "ROLLAPONG.hpp"
#include "physics_lab_formulium.hpp"
namespace FLYORFLEE {
using NUMBER=ROLLAPONG::NUMBER;
using U64=unsigned long long;
using COREAO=SWE::PHYSICS_LAB::FORMULIUM::SILVERHAND_JUSTICE;
using TOOLONG_LAB=SWE::PHYSICS_LAB::FORMULIUM::TOOLONG_LAB;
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
       !DRYWETLAB::OBSERVE(n,rank,key).valid||
       !TOOLONG_LAB::VERIFY(TOOLONG_LAB::OBSERVE()))return out;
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
static_assert(TOOLONG_LAB::VERIFY(TOOLONG_LAB::OBSERVE()));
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

// Independent six-state symbolic configuration ring; no physical orbitals.
namespace FLYORFLEE::FLYING {
enum class CONFIGURATION : unsigned { TING,TANG,PING,PONG,YING,YAN };
struct CHAIN {
    CONFIGURATION source{CONFIGURATION::TING},current{CONFIGURATION::TING};
    unsigned traversed{};
};
constexpr bool VALID(const CHAIN& c) noexcept {
    const auto s=static_cast<unsigned>(c.source),p=static_cast<unsigned>(c.current);
    return s<6&&p<6&&c.traversed<=6&&p==(s+c.traversed)%6;
}
constexpr TICK STEP(CHAIN& c,bool enabled) noexcept {
    if(!enabled||!VALID(c)||c.traversed==6)return TICK::HOLD;
    c.current=static_cast<CONFIGURATION>((static_cast<unsigned>(c.current)+1)%6);
    ++c.traversed;
    return TICK::ADVANCED;
}
constexpr bool COMPLETE(const CHAIN& c) noexcept {
    return VALID(c)&&c.traversed==6&&c.current==c.source;
}
struct TOPOLOGY { FRAME propeller{}; CHAIN configuration{}; };
constexpr TICK STEP(TOPOLOGY& t,bool enabled) noexcept {
    if(!enabled||!VALID(t.propeller)||!VALID(t.configuration)||COMPLETE(t.configuration))return TICK::HOLD;
    STEP(t.propeller,true);
    return STEP(t.configuration,true);
}
constexpr bool CONFIGURATION_REGRESSION() noexcept {
    for(unsigned s=0;s<6;++s) {
        const auto origin=static_cast<CONFIGURATION>(s);
        CHAIN c{origin,origin,0};
        if(STEP(c,false)!=TICK::HOLD||c.traversed!=0)return false;
        for(unsigned i=1;i<=6;++i)
            if(STEP(c,true)!=TICK::ADVANCED||
               static_cast<unsigned>(c.current)!=(s+i)%6||c.traversed!=i)return false;
        if(!COMPLETE(c)||STEP(c,true)!=TICK::HOLD)return false;
    }
    CHAIN bad{CONFIGURATION::TING,CONFIGURATION::YAN,0};
    if(STEP(bad,true)!=TICK::HOLD||bad.current!=CONFIGURATION::YAN)return false;
    TOPOLOGY t{{0,1,2,1},{}};
    for(unsigned i=0;i<6;++i)if(STEP(t,true)!=TICK::ADVANCED)return false;
    return COMPLETE(t.configuration)&&t.propeller.phase==2&&
           STEP(t,true)==TICK::HOLD&&t.propeller.phase==2;
}
static_assert(CONFIGURATION_REGRESSION());
}

// TONG is a closing checkpoint, not a seventh configuration or an ISA opcode.
// Derive the checkpoint from existing state; no extra stored counter or flag.
namespace FLYORFLEE::FLYING {
enum class CHECKPOINT : unsigned { TING,TANG,PING,PONG,YING,YAN,TONG,INVALID };
constexpr CHECKPOINT CHECK(const CHAIN& c) noexcept {
    if(!VALID(c))return CHECKPOINT::INVALID;
    return COMPLETE(c)?CHECKPOINT::TONG:
        static_cast<CHECKPOINT>(static_cast<unsigned>(c.current));
}
constexpr U64 FLIP(U64 word,U64 mask) noexcept {return word^mask;}
constexpr U64 FLOP(U64 word,U64 mask) noexcept {return FLIP(word,mask);}
constexpr bool TONG_REGRESSION() noexcept {
    CHAIN c{};
    for(unsigned i=0;i<6;++i) {
        if(static_cast<unsigned>(CHECK(c))!=i||STEP(c,true)!=TICK::ADVANCED)return false;
    }
    if(CHECK(c)!=CHECKPOINT::TONG||c.current!=CONFIGURATION::TING||
       STEP(c,true)!=TICK::HOLD||CHECK(c)!=CHECKPOINT::TONG)return false;
    for(unsigned s=0;s<6;++s) {
        const auto origin=static_cast<CONFIGURATION>(s);
        const CHAIN closed{origin,origin,6};
        if(CHECK(closed)!=CHECKPOINT::TONG)return false;
    }
    const CHAIN invalid{CONFIGURATION::TING,CONFIGURATION::YAN,0};
    if(CHECK(invalid)!=CHECKPOINT::INVALID)return false;
    for(unsigned i=0;i<64;++i) {
        const U64 mask=1ULL<<i,word=0x0123456789abcdefULL;
        if(FLIP(word,mask)==word||FLOP(FLIP(word,mask),mask)!=word)return false;
    }
    return FLOP(FLIP(0,~0ULL),~0ULL)==0&&FLIP(42,0)==42;
}
static_assert(TONG_REGRESSION());
}
