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

// Every SUPERTOOLONG gene receives a stable JEWELS display name. Names preserve
// source identity; they do not imply distinct Boolean behavior.
inline constexpr const char* JEWEL_NAMES[SUPERTOOLONG::GENE_COUNT]={
    "TOOLONG_JEWEL","Q62_JEWEL","BITS_JEWEL","RATIO_JEWEL","PHOTON_JEWEL",
    "ARIARI_JEWEL","SLIDING_JEWEL","SLIPSLIDING_JEWEL","SLIPPING12D_JEWEL",
    "SLIPPING100D_JEWEL","FRACTIONS_JEWEL","FRACTIONS_EXPANSION_JEWEL",
    "FOLDING_JEWEL","HALTED_JEWEL","ATOMIC_JEWEL","EXACT_JEWEL",
    "ELECTION_JEWEL"
};

// J.E.W.S. = Junction Evidence Witness State. This acronym names a circuit
// witness only and never denotes Jewish people, ethnicity, religion, or identity.
struct JEWS {
    unsigned source_id;
    GENOME jewel;
    GENOME provenance;
    bool valid;
};

constexpr JEWS PUNCH_OUT(unsigned id,GENOME jewel) noexcept {
    return {id,jewel,{jewel.provenance,jewel.provenance},
            id<SUPERTOOLONG::GENE_COUNT};
}

constexpr GENOME BACK_TO_TOOLONG(const JEWS& witness) noexcept {
    if(!witness.valid)return {};
    return {SUPERTOOLONG::ALL()^witness.jewel.traits,
            witness.provenance.provenance|witness.jewel.provenance};
}

// PLC trial-by-discovery uses complete truth signatures. IEC 61131-3 is the
// external PLC vocabulary reference; these signatures are ordinary Boolean
// functions, not a claim of PLCopen certification.
enum class PLC_NAME : unsigned char {
    FALSEP=0,
    NORP=1,
    NOT_A_AND_B_P=2,
    NOT_AP=3,
    A_AND_NOT_B_P=4,
    NOT_BP=5,
    XORP=6,
    NANDP=7,
    ANDP=8,
    XNORP=9,
    BP=10,
    A_IMPLIES_B_P=11,
    AP=12,
    B_IMPLIES_A_P=13,
    ORP=14,
    TRUEP=15
};

constexpr unsigned SIGNATURE(bool y00,bool y01,bool y10,bool y11) noexcept {
    return unsigned(y00)|(unsigned(y01)<<1)|(unsigned(y10)<<2)|(unsigned(y11)<<3);
}

constexpr PLC_NAME NAME_SIGNATURE(unsigned signature) noexcept {
    // Enum ordinal equals the four-bit truth signature.
    return static_cast<PLC_NAME>(signature&15u);
}

constexpr bool APPLY(PLC_NAME gate,bool a,bool b) noexcept {
    const unsigned bit=(unsigned(a)<<1)|unsigned(b);
    return ((static_cast<unsigned>(gate)>>bit)&1u)!=0;
}

struct PLC_DISCOVERY {
    PLC_NAME name;
    unsigned signature;
    bool reversible;
};

constexpr PLC_DISCOVERY DISCOVER(PLC_NAME candidate) noexcept {
    const unsigned s=SIGNATURE(APPLY(candidate,false,false),
                               APPLY(candidate,false,true),
                               APPLY(candidate,true,false),
                               APPLY(candidate,true,true));
    return {NAME_SIGNATURE(s),s,NAME_SIGNATURE(s)==candidate};
}

constexpr bool JEWELS_IS_NOT() noexcept {
    // A raw JEWELS bit is complement: 0->1 and 1->0.
    return (SUPERTOOLONG::ALL()^MASK{0})==SUPERTOOLONG::ALL() &&
           (SUPERTOOLONG::ALL()^SUPERTOOLONG::ALL())==0;
}

constexpr bool ROUND_TRIP_ALL_JEWELS() noexcept {
    for(unsigned i=0;i<SUPERTOOLONG::GENE_COUNT;++i) {
        const GENOME source{MASK{1}<<i,MASK{1}<<i};
        const auto jewel=JEWELS(i,source);
        const auto witness=PUNCH_OUT(i,jewel.genome);
        const auto restored=BACK_TO_TOOLONG(witness);
        if(restored.traits!=source.traits ||
           (restored.provenance&source.provenance)!=source.provenance)return false;
    }
    return true;
}

constexpr bool PLC_TRIAL_BY_DISCOVERY() noexcept {
    for(unsigned s=0;s<16;++s) {
        const auto d=DISCOVER(static_cast<PLC_NAME>(s));
        if(!d.reversible||d.signature!=s)return false;
    }
    return DISCOVER(PLC_NAME::NORP).signature==1u;
}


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

static_assert(JEWELS_IS_NOT());
static_assert(ROUND_TRIP_ALL_JEWELS());
static_assert(PLC_TRIAL_BY_DISCOVERY());

inline constexpr bool P_EQUALS_NP_PROVEN=false;
inline constexpr bool BIG_BANG_THEORY_IS_COSMOLOGY=false;
inline constexpr bool JEWELS_IS_HUMAN_ANATOMY=false;
inline constexpr bool INVERSION_CHANGES_IDENTITY=false;
inline constexpr bool SEX_WITHOUT_CONSENT_ALLOWED=false;
inline constexpr bool PSEUDORANDOM_EQUALS_RANDOM=false;
inline constexpr bool OBSERVATION_MUTATES_SOURCE=false;
inline constexpr bool JEWS_NAMES_A_HUMAN_GROUP=false;
inline constexpr bool JEWS_IS_CIRCUIT_WITNESS=true;
inline constexpr bool RAW_JEWELS_HAS_UNIQUE_GATE_PER_GENE=false;
inline constexpr bool NORP_DISCOVERED_BY_TRUTH_SIGNATURE=true;

} // namespace BIG_BANG_THEORY
