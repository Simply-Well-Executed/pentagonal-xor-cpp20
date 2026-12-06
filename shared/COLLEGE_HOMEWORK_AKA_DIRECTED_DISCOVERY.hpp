// SPDX-License-Identifier: 0BSD
#pragma once
#include "coreao.hpp"
#include "redux.hpp"
#include "eulers_jig_canonical.hpp"
#include "STRINGYTOOLONG_SHINYJEWEL.hpp"

namespace SWE::directed_discovery {
using U=REDUX::U;
using I=long long;
using Ratio=REDUX::Ratio;
constexpr U MAX=~U{0};
enum class STATUS { HOLD, PASS, CONFLICT };
constexpr Ratio INVALID() noexcept {return {REDUX::Status::invalid_input,false,0,0};}
// YANG: reversible sign/magnitude normalization, not an electrical circuit.
struct RECTIFIER { I source; bool negative; U magnitude; };
constexpr RECTIFIER YANG(I x) noexcept {
    return {x,x<0,x<0?static_cast<U>(-(x+1))+1:static_cast<U>(x)};
}
// YIN: receipt ordering, after decode; no wire-format parser.
struct OPERAND { unsigned index; U source_id,value,arrival; };
struct ORDER { OPERAND source[4], canonical[4]; U wait[4]; STATUS status; };
constexpr ORDER YIN(const OPERAND (&a)[4]) noexcept {
    ORDER r{{},{},{},STATUS::HOLD}; unsigned seen=0;
    for(unsigned i=0;i<4;++i) r.source[i]=a[i];
    for(unsigned i=0;i<4;++i) {
        const auto v=a[i];
        if(v.index>=4||!v.source_id||(seen&(1u<<v.index)))return r;
        seen|=1u<<v.index; r.canonical[v.index]=v;
    }
    U commit=0;
    for(unsigned i=0;i<4;++i) {
        const U t=r.canonical[i].arrival;
        if(t>commit)commit=t;
        r.wait[i]=commit-t;
    }
    r.status=STATUS::PASS;return r;
}
// POLITICS: evidence arbitration, not political persuasion or human ranking.
constexpr STATUS POLITICS(STATUS yang,STATUS yin,bool dissent_resolved) noexcept {
    if(yang==STATUS::CONFLICT||yin==STATUS::CONFLICT)return STATUS::CONFLICT;
    return yang==STATUS::PASS&&yin==STATUS::PASS&&dissent_resolved?STATUS::PASS:STATUS::HOLD;
}
// CLOCK records are independent supplied monotonic-counter observations.
struct CLOCK { U run, domain, frequency, ticks; };
struct TICK { CLOCK source; };
struct TOCK { CLOCK source; };
struct AIRGAP { TICK begin; TOCK end; }; // record separation, not network isolation
struct BENCHMARK {
    AIRGAP clock;
    U YING_upstream_id;
    swe::coreao::Result core;
    Ratio elapsed_seconds;
    STATUS status;
};
constexpr BENCHMARK MEASURE(AIRGAP a,U ying,const swe::deca_sigma::Trace& yin,
                            bool outputs_equal) noexcept {
    const auto core=swe::coreao::inspect(yin);
    BENCHMARK b{a,ying,core,INVALID(),STATUS::HOLD};
    const auto x=a.begin.source,y=a.end.source;
    if(!ying||!x.run||x.run!=y.run||!x.domain||x.domain!=y.domain||
       !x.frequency||x.frequency!=y.frequency||y.ticks<=x.ticks)return b;
    b.elapsed_seconds=REDUX::fraction(y.ticks-x.ticks,x.frequency);
    if(core.passed()&&outputs_equal)b.status=STATUS::PASS;
    return b;
}
// Exact fixed-work model: T(n)=serial+parallel/n+startup+slope*(n-1)
// overhead applies only to n>1; checked integer products, no silent rounding.
struct NCORE { U n,serial,parallel,startup,slope; };
struct EFFICACY { Ratio time,speedup,efficiency; STATUS status; };
constexpr bool ADD(U a,U b,U& out) noexcept {if(b>MAX-a)return false;out=a+b;return true;}
constexpr bool MUL(U a,U b,U& out) noexcept {if(a&&b>MAX/a)return false;out=a*b;return true;}
constexpr EFFICACY FORECAST(NCORE q) noexcept {
    const EFFICACY bad{INVALID(),INVALID(),INVALID(),STATUS::HOLD};
    U w=0,h=0,f=0,d=0,num=0;
    if(!q.n||!ADD(q.serial,q.parallel,w)||!w)return bad;
    if(q.n>1&&(!MUL(q.slope,q.n-1,h)||!ADD(h,q.startup,h)))return bad;
    if(!ADD(q.serial,h,f)||!MUL(f,q.n,d)||!ADD(d,q.parallel,d)||
       !d||!MUL(w,q.n,num))return bad;
    return {REDUX::fraction(d,q.n),REDUX::fraction(num,d),REDUX::fraction(w,d),STATUS::PASS};
}
struct GUARDS { U ports,bits,guards; };
inline constexpr GUARDS LARGE{48,64,24}, SMALL{24,32,8};
constexpr Ratio GUARD_SHARE(GUARDS g) noexcept {
    return g.ports&&g.guards<=g.ports?REDUX::fraction(g.guards,g.ports):INVALID();
}
constexpr Ratio WORD_RATIO(GUARDS g) noexcept {
    return g.bits&&g.guards<=g.bits?REDUX::fraction(g.guards,g.bits):INVALID();
}
// TDM: equal reserved slots with explicit payload and total slot capacity.
// Abstract accounting only; no actual switch timing or line-rate assertion.
constexpr Ratio TDM(U payload,U total) noexcept {
    return total&&payload<=total?REDUX::fraction(payload,total):INVALID();
}
struct POINT { I x,y; };
struct PERFECT_SQUARE {
    POINT left,top,right,bottom;
    I common_axis_x;
    U area;
    U jig_source_x1e17;
    bool valid;
};
// Diamond of half-diagonal a, mirror across x=0; no gap between halves.
// Euler jig value remains an independent source witness, not a side length.
constexpr PERFECT_SQUARE SQUARE(I a) noexcept {
    if(a<=0||a>1000000000LL)return {};
    return {{-a,0},{0,a},{a,0},{0,-a},0,
            2ULL*static_cast<U>(a)*static_cast<U>(a),
            swe::eulers_jig::ONE_TRIANGLE_X1E17,true};
}
enum class MATTER { SOLID, LIQUID, GAS, PLASMA, CONDENSATE, SUPERCRITICAL, UNKNOWN };
// No mapping from worker count to physical phase.
inline constexpr bool CORE_COUNT_DETERMINES_PHASE=false;
inline constexpr U HOMEWORK_GRID_END=4096;
inline constexpr bool HARDWARE_LIMIT_INFERRED=false;
}
