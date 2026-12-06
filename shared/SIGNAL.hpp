// SPDX-License-Identifier: 0BSD
#pragma once
// Independent exact evidence audit; does not replace swe::coreao scalar audit.
namespace SWE::JSTAR::SIGNAL {
using U = unsigned long long;
enum class STATE : unsigned char { UNKNOWN, INVALID, HOLD, CONFLICT, REVIEWABLE };
struct EVIDENCE {
    U source_id, protocol_id;
    bool source_preserved, field_present, syntax_valid, version_known;
    bool independent_review, alternatives_considered, contradiction;
};
constexpr STATE COREAO(const EVIDENCE& e) noexcept {
    if (!e.source_id || !e.protocol_id || !e.source_preserved) return STATE::HOLD;
    if (e.contradiction) return STATE::CONFLICT;
    if (!e.field_present) return STATE::UNKNOWN;
    if (!e.syntax_valid) return STATE::INVALID;
    if (!e.version_known || !e.independent_review || !e.alternatives_considered)
        return STATE::UNKNOWN;
    return STATE::REVIEWABLE;
}
namespace TRUE_DETECTIVE {
inline constexpr unsigned WIDTH=9, DIMENSIONS=9, CAPACITY=387420489;
struct COORDINATE { unsigned axis[DIMENSIONS]; };
constexpr unsigned ID(const COORDINATE& c) noexcept {
    unsigned v=0;
    for(unsigned i=0;i<DIMENSIONS;++i) {
        if(c.axis[i]>=WIDTH) return 0;
        v=v*WIDTH+c.axis[i];
    }
    return v+1;
}
constexpr COORDINATE LOCATE(unsigned id) noexcept {
    COORDINATE c{};
    if(!id || id>CAPACITY) { for(auto& a:c.axis) a=WIDTH; return c; }
    --id;
    for(unsigned i=DIMENSIONS;i>0;--i) { c.axis[i-1]=id%WIDTH; id/=WIDTH; }
    return c;
}
inline constexpr const char* AXIS[9]={"ACQUISITION","REPRESENTATION","DOUBT","INTERPRETATION","COUNTEREVIDENCE","SELF_CORRECTION","COREAO","CHAOS","RESOLUTION"};
static_assert(ID(LOCATE(1))==1 && ID(LOCATE(CAPACITY))==CAPACITY);
static_assert(ID(LOCATE(0))==0 && ID(LOCATE(CAPACITY+1))==0);
}
static_assert(COREAO({1,2,true,true,true,true,true,true,false})==STATE::REVIEWABLE);
static_assert(COREAO({1,2,true,false,false,true,true,true,false})==STATE::UNKNOWN);
static_assert(COREAO({1,2,true,false,false,true,true,true,true})==STATE::CONFLICT);
static_assert(COREAO({1,2,true,true,false,true,true,true,false})==STATE::INVALID);
static_assert(COREAO({0,2,true,true,true,true,true,true,false})==STATE::HOLD);
inline constexpr bool SOURCE_MUTATION=false;
inline constexpr bool METADATA_PROVES_PRESENCE=false;
inline constexpr bool AUTOMATIC_ADJUDICATION=false;
inline constexpr bool RELEASE_AUTHORIZED=false;
}
