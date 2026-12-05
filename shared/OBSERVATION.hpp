// SPDX-License-Identifier: 0BSD
#pragma once

// OBSERVATION C++20
// Evolving validation contract:
// SOURCE -> observe -> BiDi-to-SOURCE -> Pi -> Pi -> next SOURCE.
// No frozen replay. The model owns BiDi, Pi, observation and equality semantics.
namespace OBSERVATION {

inline constexpr unsigned VALIDATION_REPLAYS=99999u;

enum class STATUS : unsigned char {
    TEST_OBSERVATION,
    VALID_OBSERVATION,
    INVALID_OBSERVATION
};

struct RECEIPT {
    unsigned requested;
    unsigned completed;
    bool stable;
    bool bidi_restored_source;
    bool pipi_restored_source;
    STATUS status;
};

template<unsigned N,class SOURCE,class OBSERVER,class BIDI,class PI,class EQUAL>
constexpr RECEIPT EVOLVE(
    SOURCE source,OBSERVER observe,BIDI bidi,PI pi,EQUAL equal) noexcept {
    const auto test=observe(source); // TEST_OBSERVATION
    unsigned completed=0;
    bool bidi_ok=true;
    bool pipi_ok=true;

    for(unsigned i=0;i<N;++i) {
        const SOURCE bidi_source=bidi(source);
        bidi_ok=bidi_ok&&equal(source,bidi_source);
        if(!bidi_ok)
            return {N,completed,false,false,pipi_ok,STATUS::INVALID_OBSERVATION};

        const SOURCE pi_once=pi(bidi_source);
        const SOURCE pi_twice=pi(pi_once); // PiPi
        pipi_ok=pipi_ok&&equal(bidi_source,pi_twice);
        if(!pipi_ok)
            return {N,completed,false,bidi_ok,false,STATUS::INVALID_OBSERVATION};

        source=pi_twice; // next SOURCE is derived, never reset to a frozen copy.
        const auto current=observe(source);
        if(!equal(test,current))
            return {N,completed,false,bidi_ok,pipi_ok,STATUS::INVALID_OBSERVATION};
        ++completed;
    }

    const auto status=(N==VALIDATION_REPLAYS)
        ? STATUS::VALID_OBSERVATION : STATUS::TEST_OBSERVATION;
    return {N,completed,true,bidi_ok,pipi_ok,status};
}

template<unsigned N,class SOURCE,class OBSERVER,class BIDI,class PI,class EQUAL>
constexpr bool VERIFY(
    SOURCE source,OBSERVER observe,BIDI bidi,PI pi,EQUAL equal) noexcept {
    const auto r=EVOLVE<N>(source,observe,bidi,pi,equal);
    return r.stable&&r.completed==N&&
           r.bidi_restored_source&&r.pipi_restored_source;
}

template<class SOURCE,class OBSERVER,class BIDI,class PI,class EQUAL>
constexpr RECEIPT VALIDATE(
    SOURCE source,OBSERVER observe,BIDI bidi,PI pi,EQUAL equal) noexcept {
    return EVOLVE<VALIDATION_REPLAYS>(source,observe,bidi,pi,equal);
}

inline constexpr bool INPUT_IS_FROZEN=false;
inline constexpr bool BIDI_MUST_RETURN_TO_SOURCE=true;
inline constexpr bool PIPI_MUST_RETURN_TO_SOURCE=true;
inline constexpr bool NEXT_SOURCE_IS_DERIVED=true;
inline constexpr bool REPLAY_IS_INDEPENDENT_EXPERIMENT=false;
inline constexpr bool REPEATABILITY_IS_CAUSATION=false;
inline constexpr bool REPEATABILITY_PROVES_THEOREM=false;
inline constexpr bool MODEL_OWNS_TRANSFORMS_AND_EQUALITY=true;

} // namespace OBSERVATION
