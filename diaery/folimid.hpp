/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#ifndef SWE_DIAERY_FOLIMID_HPP
#define SWE_DIAERY_FOLIMID_HPP
#include "ovulationmaxis_channels.hpp"

namespace swe::diaery::glonass_073::FOLIMID {
namespace E = elastic;
namespace O = ovulationmaxis;
namespace L = longitudinal;
enum class LEVEL : unsigned char { ACTIVATION, FORCE, GEOMETRY, STIFFNESS, MODULUS, COUNT };
enum class DOMAIN : unsigned char { UNKNOWN, HUMAN, ANIMAL };
enum class STAGE : unsigned char { UNKNOWN, LOADING, UNLOADING, RELAXATION, RECOVERY };
struct REFERENCE { unsigned id; const char* locator; DOMAIN domain; };
constexpr REFERENCE F[9]{
    {1,"PMID:19900822",DOMAIN::HUMAN},
    {2,"PMID:22245302",DOMAIN::HUMAN},
    {3,"PMID:19418081",DOMAIN::HUMAN},
    {4,"PMID:20146131",DOMAIN::HUMAN},
    {5,"PMID:21316615",DOMAIN::HUMAN},
    {6,"PMCID:PMC8324884",DOMAIN::HUMAN},
    {7,"PMID:35842828",DOMAIN::HUMAN},
    {8,"PMCID:PMC12297525",DOMAIN::HUMAN},
    {9,"PMID:34537501",DOMAIN::ANIMAL}
};
struct INTERVAL { long long lower, upper; unsigned long long denominator; bool valid; };
struct XYZ { INTERVAL x,y,z; };
struct AXES { O::TIMED_OBSERVATION x,y,z; };
struct HISTORY {
    unsigned publication, source, subject, protocol, acquisition, layer;
    STAGE stage;
    long long duration_seconds, bound_seconds;
    bool bounds_known, reviewed;
};
struct PYRAMID {
    E::GEOMETRY channels;
    AXES coordinates;
    HISTORY history[5];
};
struct WITNESS {
    E::WITNESS channels;
    XYZ displacement;
    E::EVIDENCE stiffness, modulus;
};
constexpr bool interval_valid(const INTERVAL& a) noexcept {
    return a.valid && a.denominator && a.denominator <= static_cast<unsigned long long>(L::LIMIT) &&
        a.lower >= -6*L::LIMIT && a.upper <= 6*L::LIMIT && a.lower <= a.upper;
}
constexpr INTERVAL difference(const O::TIMED_OBSERVATION& a,const O::TIMED_OBSERVATION& b) noexcept {
    if (a.measurement.unit != L::UNIT::MM || b.measurement.unit != L::UNIT::MM ||
        O::compare(a,b).measurement == L::RESULT::HOLD) return {};
    const auto& x=a.measurement; const auto& y=b.measurement;
    const auto d=y.value-x.value;
    const auto e=x.measurement_bound+x.registration_bound+y.measurement_bound+y.registration_bound;
    return {d-e,d+e,x.denominator,true};
}
// All three components must belong to the same acquisition and frame.
// Axis ordering and physical registration are external protocol obligations.
constexpr bool coherent(const AXES& a) noexcept {
    const auto& x=a.x.measurement; const auto& y=a.y.measurement; const auto& z=a.z.measurement;
    return x.subject==y.subject && x.subject==z.subject &&
        x.acquisition==y.acquisition && x.acquisition==z.acquisition &&
        x.protocol==y.protocol && x.protocol==z.protocol &&
        x.frame==y.frame && x.frame==z.frame &&
        x.landmark!=y.landmark && x.landmark!=z.landmark && y.landmark!=z.landmark &&
        a.x.cycle.cycle==a.y.cycle.cycle && a.x.cycle.cycle==a.z.cycle.cycle &&
        a.x.acquisition_seconds==a.y.acquisition_seconds && a.x.acquisition_seconds==a.z.acquisition_seconds;
}
constexpr XYZ displacement(const AXES& a,const AXES& b) noexcept {
    if (!coherent(a)||!coherent(b)) return {};
    const XYZ d{difference(a.x,b.x),difference(a.y,b.y),difference(a.z,b.z)};
    return interval_valid(d.x)&&interval_valid(d.y)&&interval_valid(d.z)?d:XYZ{};
}
constexpr bool history_valid(const HISTORY& h, LEVEL level) noexcept {
    return level<LEVEL::COUNT && h.layer==static_cast<unsigned>(level) &&
        h.publication>=1 && h.publication<=9 && F[h.publication-1].domain==DOMAIN::HUMAN &&
        h.source && h.subject && h.protocol && h.acquisition &&
        h.stage>STAGE::UNKNOWN && h.stage<=STAGE::RECOVERY &&
        h.bounds_known && h.reviewed && O::bound(h.duration_seconds) &&
        O::bound(h.bound_seconds) && h.duration_seconds>=h.bound_seconds;
}
constexpr WITNESS compare(const PYRAMID& a,const PYRAMID& b) noexcept {
    return {E::compare(a.channels,b.channels),displacement(a.coordinates,b.coordinates),
        E::EVIDENCE::UNKNOWN,E::EVIDENCE::UNKNOWN};
}
constexpr O::TIMED_OBSERVATION fixture(unsigned axis) noexcept {
    return {{100,2,1,10,1,1,axis,1,1,1,L::UNIT::MM,true,true},
        {1,1,1,1,1000,10,O::ORIGIN::OBSERVED,true,true},990,2,1,true};
}
constexpr AXES first{fixture(1),fixture(2),fixture(3)};
constexpr AXES second_fixture() noexcept {
    auto b=first;
    b.x.measurement.acquisition=b.y.measurement.acquisition=b.z.measurement.acquisition=2;
    b.x.acquisition_seconds=b.y.acquisition_seconds=b.z.acquisition_seconds=1010;
    b.x.measurement.value=107; return b;
}
constexpr auto second=second_fixture();
// Nine named synthetic regression fixtures; compilation NOT_TESTED.
static_assert(static_cast<unsigned>(LEVEL::COUNT)==5); // 01
static_assert(!interval_valid({0,1,0,true})); // 02
static_assert(!interval_valid({2,1,1,true})); // 03
static_assert(E::synthetic_regression()); // 04 electrical isolation
constexpr bool force_isolation() noexcept { return E::synthetic_regression(); }
static_assert(force_isolation()); // 05 force isolation (shared underlying fixture)
static_assert(displacement(first,second).x.lower==1 &&
    displacement(first,second).x.upper==13 &&
    displacement(second,first).x.lower==-13 &&
    displacement(second,first).x.upper==-1); // 06
constexpr HISTORY loading{3,1,1,1,1,2,STAGE::LOADING,10,2,true,true};
constexpr HISTORY recovery{3,2,1,1,2,2,STAGE::RECOVERY,20,3,true,true};
static_assert(history_valid(loading,LEVEL::GEOMETRY)&&history_valid(recovery,LEVEL::GEOMETRY)&&
    !history_valid(loading,LEVEL::FORCE)); // 07
static_assert(compare(PYRAMID{},PYRAMID{}).modulus==E::EVIDENCE::UNKNOWN &&
    compare(PYRAMID{},PYRAMID{}).stiffness==E::EVIDENCE::UNKNOWN); // 08
constexpr bool registry_valid() noexcept {
    for(unsigned i=0;i<9;++i) if(F[i].id!=i+1||!F[i].locator)return false;
    auto h=loading; h.publication=9;
    return F[8].domain==DOMAIN::ANIMAL && !history_valid(h,LEVEL::GEOMETRY);
}
static_assert(registry_valid()); // 09
}
#endif
