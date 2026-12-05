// SPDX-License-Identifier: 0BSD
#pragma once

// SUPERTOOLONG C++20
// Project-local mutation, recombination, and splicing model for TOOLONG traits.
// Genetics words are analogy only. No claim about sperm, heredity, organisms,
// biological fitness, or mutation mechanisms is made by this header.
namespace SUPERTOOLONG {

enum class GENE : unsigned char {
    TOOLONG,
    TOOLONG_Q62,
    TOOLONG_BITS,
    TOOLONG_RATIO,
    TOOLONG_PHOTON,
    ARIARI_TOOLONG,
    SLIDINGTOOLONG,
    SLIPSLIDINGTOOLONG,
    FUDGELESS_SLIPPING_12D,
    FUDGELESS_SLIPPING_100D,
    TOOLONGFRACTIONS,
    TOOLONGFRACTIONS_EXPANSION,
    FOLDINGTOOLONG,
    HALTEDTOOLONG,
    ATOMICTOOLONG,
    EXACTTOOLONG,
    ELECTIONTOOLONG,
    COUNT
};

inline constexpr unsigned GENE_COUNT=static_cast<unsigned>(GENE::COUNT);
using MASK=unsigned long long;
static_assert(GENE_COUNT<=sizeof(MASK)*8u);

constexpr MASK BIT(GENE g) noexcept {
    return MASK{1}<<static_cast<unsigned>(g);
}

constexpr MASK ALL() noexcept {
    MASK m=0;
    for(unsigned i=0;i<GENE_COUNT;++i)m|=MASK{1}<<i;
    return m;
}

struct GENOME {
    MASK traits;
    MASK provenance;
};

struct MUTATION {
    GENOME source;
    MASK add;
    MASK retire;

    constexpr GENOME apply() const noexcept {
        return {(source.traits|add)&~retire,
                source.provenance|source.traits|add|retire};
    }
};

constexpr GENOME SPLICE(GENOME left,GENOME right) noexcept {
    return {left.traits|right.traits,
            left.provenance|right.provenance|left.traits|right.traits};
}

// SUPERSPERM is project-local metaphor for a candidate trait donor.
// It is not a model of real sperm and carries no biological fitness meaning.
struct SUPERSPERM {
    GENOME candidate;
};

constexpr GENOME FERTILIZE(SUPERSPERM donor,GENOME recipient) noexcept {
    return SPLICE(donor.candidate,recipient);
}

inline constexpr GENOME SUPERTOOLONG{ALL(),ALL()};

enum class PHENOTYPE : unsigned char {
    RESTINGTOOLONG,
    SLEEPINGTOOLONG,
    JUMPINGTOOLONG,
    SWIMMINGTOOLONG
};

struct DESCENDANT {
    PHENOTYPE name;
    GENOME genome;
    MASK expressed;
};

constexpr MASK RESTING_EXPRESSION=
    BIT(GENE::TOOLONG)|BIT(GENE::HALTEDTOOLONG)|BIT(GENE::EXACTTOOLONG);

constexpr MASK SLEEPING_EXPRESSION=
    BIT(GENE::TOOLONG)|BIT(GENE::HALTEDTOOLONG)|
    BIT(GENE::TOOLONGFRACTIONS)|BIT(GENE::TOOLONGFRACTIONS_EXPANSION);

constexpr MASK JUMPING_EXPRESSION=
    BIT(GENE::TOOLONG)|BIT(GENE::SLIDINGTOOLONG)|
    BIT(GENE::SLIPSLIDINGTOOLONG)|BIT(GENE::ELECTIONTOOLONG);

constexpr MASK SWIMMING_EXPRESSION=
    BIT(GENE::TOOLONG)|BIT(GENE::SLIPSLIDINGTOOLONG)|
    BIT(GENE::FOLDINGTOOLONG)|BIT(GENE::EXACTTOOLONG);

constexpr DESCENDANT BREED(PHENOTYPE p,GENOME individual) noexcept {
    const GENOME child=FERTILIZE({SUPERTOOLONG},individual);
    MASK expression=0;
    switch(p) {
        case PHENOTYPE::RESTINGTOOLONG: expression=RESTING_EXPRESSION;break;
        case PHENOTYPE::SLEEPINGTOOLONG: expression=SLEEPING_EXPRESSION;break;
        case PHENOTYPE::JUMPINGTOOLONG: expression=JUMPING_EXPRESSION;break;
        case PHENOTYPE::SWIMMINGTOOLONG: expression=SWIMMING_EXPRESSION;break;
    }
    return {p,child,child.traits&expression};
}

constexpr bool CONTAINS(GENOME g,GENE x) noexcept {
    return (g.traits&BIT(x))!=0;
}

constexpr bool PROVENANCE_CONTAINS(GENOME g,GENE x) noexcept {
    return (g.provenance&BIT(x))!=0;
}

inline constexpr GENOME SLIDING_INDIVIDUAL{
    BIT(GENE::TOOLONG)|BIT(GENE::SLIDINGTOOLONG),
    BIT(GENE::TOOLONG)|BIT(GENE::SLIDINGTOOLONG)
};

inline constexpr auto RESTING=BREED(PHENOTYPE::RESTINGTOOLONG,SLIDING_INDIVIDUAL);
inline constexpr auto SLEEPING=BREED(PHENOTYPE::SLEEPINGTOOLONG,SLIDING_INDIVIDUAL);
inline constexpr auto JUMPING=BREED(PHENOTYPE::JUMPINGTOOLONG,SLIDING_INDIVIDUAL);
inline constexpr auto SWIMMING=BREED(PHENOTYPE::SWIMMINGTOOLONG,SLIDING_INDIVIDUAL);

static_assert(ALL()!=0);
static_assert(CONTAINS(SUPERTOOLONG,GENE::SLIDINGTOOLONG));
static_assert(CONTAINS(SUPERTOOLONG,GENE::FOLDINGTOOLONG));
static_assert(CONTAINS(SUPERTOOLONG,GENE::EXACTTOOLONG));
static_assert((RESTING.expressed&RESTING_EXPRESSION)==RESTING_EXPRESSION);
static_assert((SLEEPING.expressed&SLEEPING_EXPRESSION)==SLEEPING_EXPRESSION);
static_assert((JUMPING.expressed&JUMPING_EXPRESSION)==JUMPING_EXPRESSION);
static_assert((SWIMMING.expressed&SWIMMING_EXPRESSION)==SWIMMING_EXPRESSION);
static_assert(PROVENANCE_CONTAINS(JUMPING.genome,GENE::SLIDINGTOOLONG));

inline constexpr bool MUTATION_ERASES_PROVENANCE=false;
inline constexpr bool SPLICE_MERGES_IDENTITY=false;
inline constexpr bool SUPERSPERM_IS_BIOLOGICAL_MODEL=false;
inline constexpr bool SUPERTOOLONG_IS_SINGLE_IMPLEMENTATION=false;
inline constexpr bool PHENOTYPE_NAMES_PROVE_EXISTING_BEHAVIOR=false;
inline constexpr bool BREEDING_IMPLIES_BIOLOGICAL_FITNESS=false;

} // namespace SUPERTOOLONG
