// SPDX-License-Identifier: 0BSD
#pragma once
#include "SUPERTOOLONG.hpp"

// BIG_BANG_THEORY C++20
// Project-local observation laboratory for complementary TOOLONG trait views.
// PENIS, JEWELS, and SEX are metaphor labels for consenting computational
// participants and recombination. They are not anatomy or biological models.
// This experiment does not prove or assume P=NP.
namespace BIG_BANG_THEORY {

using MASK=SUPERTOOLONG::MASK;
using GENOME=SUPERTOOLONG::GENOME;

enum class FORM : unsigned char { PENIS, JEWELS };

struct PARTICIPANT {
    unsigned id;
    FORM form;
    GENOME genome;
    bool consents;
};

constexpr PARTICIPANT PENIS(unsigned id,GENOME g,bool consent=true) noexcept {
    return {id,FORM::PENIS,g,consent};
}

// Inversion is a complementary display/selection view over the same source
// ledger. It does not erase ancestry, change identity, or model human sex.
constexpr PARTICIPANT JEWELS(unsigned id,GENOME source,bool consent=true) noexcept {
    return {id,FORM::JEWELS,
            {SUPERTOOLONG::ALL()^source.traits,
             source.provenance|source.traits},
            consent};
}

struct RECEIPT {
    unsigned left_id,right_id;
    FORM left_form,right_form;
    GENOME child;
    bool consented;
    bool observed;
};

constexpr RECEIPT SEX(const PARTICIPANT& a,const PARTICIPANT& b) noexcept {
    const bool consent=a.consents&&b.consents&&a.id!=b.id;
    return {a.id,b.id,a.form,b.form,
            consent?SUPERTOOLONG::SPLICE(a.genome,b.genome):GENOME{},
            consent,consent};
}

// Reproducible permutation, deliberately not true randomness. A fixed seed
// makes observations auditable and replayable.
constexpr unsigned SHUFFLE(unsigned x,unsigned seed,unsigned n) noexcept {
    return n?static_cast<unsigned>((static_cast<unsigned long long>(x)*5u+seed)%n):0u;
}

template<unsigned N>
struct LABORATORY {
    PARTICIPANT population[N]{};
    RECEIPT observations[N]{};
    unsigned seed{};
    bool complete{};

    constexpr bool RUN() noexcept {
        if(N<2)return false;
        for(unsigned i=0;i<N;++i) {
            unsigned j=SHUFFLE(i,seed,N);
            if(j==i)j=(j+1u)%N;
            observations[i]=SEX(population[i],population[j]);
        }
        complete=true;
        return true;
    }
};

inline constexpr GENOME JUMPING_GENOME=SUPERTOOLONG::JUMPING.genome;
inline constexpr GENOME SWIMMING_GENOME=SUPERTOOLONG::SWIMMING.genome;
inline constexpr GENOME FLYING_GENOME=SUPERTOOLONG::FLYING.genome;

constexpr bool REGRESSION() noexcept {
    LABORATORY<6> lab{{
        PENIS(0,JUMPING_GENOME),
        JEWELS(1,JUMPING_GENOME),
        PENIS(2,SWIMMING_GENOME),
        JEWELS(3,SWIMMING_GENOME),
        PENIS(4,FLYING_GENOME),
        JEWELS(5,FLYING_GENOME)
    },{},3u,false};
    if(!lab.RUN()||!lab.complete)return false;
    for(unsigned i=0;i<6;++i)
        if(!lab.observations[i].observed||!lab.observations[i].consented||
           lab.observations[i].left_id==lab.observations[i].right_id)return false;
    return true;
}
static_assert(REGRESSION());

inline constexpr bool P_EQUALS_NP_PROVEN=false;
inline constexpr bool BIG_BANG_THEORY_IS_COSMOLOGY=false;
inline constexpr bool JEWELS_IS_HUMAN_ANATOMY=false;
inline constexpr bool INVERSION_CHANGES_IDENTITY=false;
inline constexpr bool SEX_WITHOUT_CONSENT_ALLOWED=false;
inline constexpr bool PSEUDORANDOM_EQUALS_RANDOM=false;
inline constexpr bool OBSERVATION_MUTATES_SOURCE=false;

} // namespace BIG_BANG_THEORY
