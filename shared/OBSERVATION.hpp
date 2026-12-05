// SPDX-License-Identifier: 0BSD
#pragma once

// OBSERVATION C++20
// Generic compile-time contract:
// freeze input -> establish baseline -> replay -> compare declared invariants.
// The observed model owns the observation and equality semantics.
namespace OBSERVATION {

struct RECEIPT {
    unsigned requested;
    unsigned completed;
    bool stable;
};

template<unsigned N,class INPUT,class OBSERVER,class EQUAL>
constexpr RECEIPT REPLAY(const INPUT& frozen,OBSERVER observe,EQUAL equal) noexcept {
    const auto baseline=observe(frozen);
    unsigned completed=0;
    for(unsigned i=0;i<N;++i) {
        const auto current=observe(frozen);
        if(!equal(baseline,current))return {N,completed,false};
        ++completed;
    }
    return {N,completed,true};
}

template<unsigned N,class INPUT,class OBSERVER,class EQUAL>
constexpr bool VERIFY(const INPUT& frozen,OBSERVER observe,EQUAL equal) noexcept {
    const auto r=REPLAY<N>(frozen,observe,equal);
    return r.stable&&r.completed==N;
}

inline constexpr bool REPLAY_IS_INDEPENDENT_EXPERIMENT=false;
inline constexpr bool REPEATABILITY_IS_CAUSATION=false;
inline constexpr bool REPEATABILITY_PROVES_THEOREM=false;
inline constexpr bool OBSERVATION_MUTATES_SOURCE=false;
inline constexpr bool MODEL_OWNS_EQUALITY_SEMANTICS=true;

} // namespace OBSERVATION
