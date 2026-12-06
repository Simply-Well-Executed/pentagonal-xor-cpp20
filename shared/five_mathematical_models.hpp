/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "PRINTEXAS_DREAM_WINKLE.hpp"
#include "../diaery/folimid.hpp"
#include "dektana_custody.hpp"
#include "SCAFFOLD.hpp"
#include "INTEGRITY.hpp"

namespace swe::mathematical_models {
using U=unsigned long long;
using I=long long;
constexpr U LIMIT=1000000;
struct RATIO { U numerator,denominator; bool valid; };

// 01 WINKLE: beta-Bernoulli posterior mean, one fixed mechanism.
// Positive prior pseudocounts; bounded exact arithmetic, no retry authority.
namespace WINKLE {
namespace W=::PRINTEXAS::DREAM_WINKLE;
struct PRIOR { U alpha,beta,mechanism; };
struct HISTORY { U successes,failures,mechanism; };
constexpr RATIO posterior(PRIOR p,HISTORY h) noexcept {
    if(!p.alpha||!p.beta||p.alpha>LIMIT||p.beta>LIMIT||
       h.successes>LIMIT||h.failures>LIMIT||!p.mechanism||
       p.mechanism!=h.mechanism) return {};
    return {p.alpha+h.successes,p.alpha+p.beta+h.successes+h.failures,true};
}
struct REPORT { W::STATE custody; RATIO estimate; bool retry_authorized; };
constexpr REPORT inspect(const W::LANDING& w,PRIOR p,HISTORY h) noexcept {
    return {w.state,posterior(p,h),false};
}
static_assert(posterior({4,1,1},{0,5,1}).numerator==4);
static_assert(posterior({4,1,1},{0,5,1}).denominator==10);
static_assert(!posterior({4,1,1},{0,5,2}).valid);
static_assert(!posterior({4,0,1},{0,0,1}).valid);
static_assert(!inspect({}, {4,1,1},{0,0,1}).retry_authorized);
}

// 02 FOLIMID: conservative interval arithmetic, no material inference.
namespace FOLIMID {
namespace F=::swe::diaery::glonass_073::FOLIMID;
namespace E=::swe::diaery::glonass_073::elastic;
constexpr F::INTERVAL duration(const F::HISTORY& h,F::LEVEL level) noexcept {
    if(!F::history_valid(h,level)) return {};
    return {h.duration_seconds-h.bound_seconds,h.duration_seconds+h.bound_seconds,1,true};
}
struct REPORT { F::WITNESS observations; F::INTERVAL histories_a[5], histories_b[5]; };
constexpr REPORT inspect(const F::PYRAMID& a,const F::PYRAMID& b) noexcept {
    REPORT r{};r.observations=F::compare(a,b);
    for(unsigned i=0;i<5;++i){
        r.histories_a[i]=duration(a.history[i],static_cast<F::LEVEL>(i));
        r.histories_b[i]=duration(b.history[i],static_cast<F::LEVEL>(i));
    }
    return r;
}
static_assert(duration(F::loading,F::LEVEL::GEOMETRY).lower==8);
static_assert(duration(F::recovery,F::LEVEL::GEOMETRY).upper==23);
static_assert(!duration(F::loading,F::LEVEL::FORCE).valid);
static_assert(inspect({},{}).observations.modulus==E::EVIDENCE::UNKNOWN);
}

// 03 DEKTANA: finite-domain set partition, not a weighted pass score.
namespace DEKTANA {
namespace D=::swe::dektana_custody;
struct REPORT { D::SUMMARY original; bool partition_valid; bool complete; };
constexpr REPORT inspect(const D::CYCLE& c) noexcept {
    const auto s=D::INSPECT(c);
    constexpr unsigned all=(1u<<D::COUNT)-1;
    const bool partition=(s.pass_mask|s.fail_mask|s.hold_mask)==all &&
        !(s.pass_mask&s.fail_mask)&&!(s.pass_mask&s.hold_mask)&&
        !(s.fail_mask&s.hold_mask)&&!(s.conflict_mask&~s.hold_mask);
    return {s,partition,partition&&s.pass_mask==all&&
        s.state==D::O::STATE::PASS};
}
static_assert(inspect(D::BEGIN({1,2,3,4,true})).partition_valid);
static_assert(!inspect(D::BEGIN({1,2,3,4,true})).complete);
}

// 04 LANDAU: symbolic spectrum coefficients, signed field orientation.
// qB sign is supplied, not derived. Only nonzero field and positive axial confinement.
namespace LANDAU {
struct STATE { I radial,angular,axial; int field_sign; bool confined; };
struct SPECTRUM { I n1,n2; RATIO cyclotron,axial; bool valid; };
constexpr SPECTRUM fold(STATE s) noexcept {
    if(s.radial<0||s.radial>static_cast<I>(LIMIT)||s.axial<0||
       s.axial>static_cast<I>(LIMIT)||s.angular< -static_cast<I>(LIMIT)||
       s.angular>static_cast<I>(LIMIT)||(s.field_sign!=1&&s.field_sign!=-1)||!s.confined) return {};
    const I a=s.angular*s.field_sign;
    const I n=s.radial+(a<0?-a:0);
    return {n,s.axial,{static_cast<U>(2*n+1),2,true},
        {static_cast<U>(2*s.axial+1),2,true},true};
}
static_assert(fold({0,-3,0,1,true}).n1==3);
static_assert(fold({0,3,0,-1,true}).n1==3);
static_assert(!fold({0,0,0,0,true}).valid);
static_assert(!fold({0,0,0,1,false}).valid);
}

// 05 SCAFFOLD: directed graph prerequisite closure and independent readiness.
// Readiness is caller-supplied evidence; graph reachability is not proof of mastery.
namespace SCAFFOLD {
namespace S=::SWE::scaffold;
struct REPORT { S::U required,missing; bool valid,ready; };
constexpr REPORT inspect(S::TOPIC t,S::U demonstrated) noexcept {
    if(!S::BIT(t)||demonstrated>>S::COUNT||!S::ACYCLIC())return {};
    const auto required=S::CLOSURE(t);
    const auto missing=required&~demonstrated;
    return {required,missing,true,missing==0};
}
static_assert(inspect(S::TOPIC::PURPOSE,0).ready);
static_assert(!inspect(S::TOPIC::BASICS,0).ready);
static_assert(inspect(S::TOPIC::BASICS,S::BIT(S::TOPIC::PURPOSE)).ready);
static_assert(!inspect(S::TOPIC::COUNT,0).valid);
}

inline constexpr bool NATIVE_QUALIFIED=false, RELEASE_AUTHORIZED=false;
}
