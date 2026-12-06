// SPDX-License-Identifier: 0BSD
#pragma once

// HUMAN C++20
// EXPLORATORY / LAB
//
// Project-local 14D LIFE topology. It is a representation, not a claim that
// human biology literally has fourteen spatial or biological dimensions.
//
// Canonical visual:
//                         LIFE
//                          ^
//                       .-' '-.
//                     .'       '.
//                    /           \
//                   /             \
//                  |   IDENTITY    |
//                   \             /
//                    '.         .'
//                      '-.___.-'
//                          |
//                         LIFE
//
// LIFE is one continuous label. There is no OLD_LIFE / NEW_LIFE partition.
// The loop may be rendered as a kite/stem, but rendering does not create
// categories, chronology, biological sex, gender, anatomy, or human worth.
//
// Labels are optional metadata. They may describe a view but never decide
// whether a represented person is HUMAN.
//
// Reasoning guard:
// Fallacy names are diagnostic prompts, not automatic verdicts. A suspected
// fallacy must be justified from the actual premises, inference and context.
// Sources consulted for this guard include Wikipedia's List of fallacies,
// Stanford Encyclopedia of Philosophy, Internet Encyclopedia of Philosophy,
// Purdue OWL, Texas State Philosophy, UNR Writing & Speaking Center,
// Texas A&M Writing Center, OpenStax, Lumen Learning, and University of
// Minnesota open texts.
//
// Chosen, never assumed.

namespace SWE::HUMAN {

enum class ChromosomeModel : unsigned char {
    XX,
    XY,
    OTHER_OR_UNSPECIFIED
};

enum class AnatomyLabel : unsigned char {
    VAGINA,
    PENIS,
    OTHER_OR_UNSPECIFIED
};

enum class Fallacy : unsigned char {
    FALSE_DICHOTOMY,
    HASTY_GENERALIZATION,
    EQUIVOCATION,
    LOADED_LABEL,
    COMPOSITION,
    DIVISION,
    FALSE_CAUSE,
    NECESSARY_SUFFICIENT_CONFUSION,
    STRAW_PERSON,
    APPEAL_TO_POPULARITY,
    APPEAL_TO_AUTHORITY,
    APPEAL_TO_IGNORANCE,
    CIRCULAR_REASONING,
    FAULTY_ANALOGY,
    RED_HERRING,
    SLIPPERY_SLOPE,
    SPECIAL_PLEADING
};

struct IDENTITY {
    unsigned witness;
};

struct OPTIONAL_LABELS {
    ChromosomeModel chromosomes{ChromosomeModel::OTHER_OR_UNSPECIFIED};
    AnatomyLabel anatomy{AnatomyLabel::OTHER_OR_UNSPECIFIED};
};

struct FALLACY_GUARD {
    // A label may be metadata. It is never sufficient evidence for identity,
    // anatomy, humanity, causation, chronology, worth, or a binary partition.
    constexpr bool label_is_conclusion() const noexcept { return false; }
    constexpr bool binary_is_exhaustive_without_evidence() const noexcept { return false; }
    constexpr bool sequence_proves_cause() const noexcept { return false; }
    constexpr bool similarity_proves_identity() const noexcept { return false; }
    constexpr bool popularity_proves_truth() const noexcept { return false; }
    constexpr bool authority_alone_proves_claim() const noexcept { return false; }
    constexpr bool missing_evidence_proves_opposite() const noexcept { return false; }
    constexpr bool part_property_proves_whole() const noexcept { return false; }
    constexpr bool whole_property_proves_every_part() const noexcept { return false; }
    constexpr bool necessary_means_sufficient() const noexcept { return false; }

    // Finding a bad argument does not by itself prove its conclusion false.
    constexpr bool fallacy_proves_opposite_conclusion() const noexcept { return false; }
};

struct HUMAN14D {
    // D01: persistent identity coordinate.
    IDENTITY identity;

    // D02-D05: LIFE / TORXIC coordinates.
    bool hope;
    bool change;
    bool trial;
    bool error;

    // D06: four-way TORXIC projection witness.
    bool torxic_projected;

    // D07-D09: cellular coordinates.
    bool cell;
    bool mitochondrion;
    bool mitochondrial_dna;

    // D10-D14: reproductive/cell-cycle coordinates.
    bool meiosis;
    bool gamete;
    bool fertilization;
    bool zygote;
    bool mitosis;

    constexpr bool life_projection() const noexcept {
        return (hope && change) || (trial && error);
    }

    constexpr bool is_life() const noexcept {
        return true;
    }
};

struct HUMAN_VIEW {
    HUMAN14D life;
    OPTIONAL_LABELS labels{};
    FALLACY_GUARD reasoning{};

    constexpr bool is_human() const noexcept {
        // Humanity is invariant under optional labels.
        return true;
    }
};

constexpr HUMAN14D EXAMPLE_LIFE{
    {1u},
    true, true, true, true,
    true,
    true, true, true,
    true, true, true, true, true
};

constexpr HUMAN_VIEW UNLABELED_VIEW{EXAMPLE_LIFE};
constexpr HUMAN_VIEW XX_VIEW{
    EXAMPLE_LIFE,
    {ChromosomeModel::XX, AnatomyLabel::OTHER_OR_UNSPECIFIED}
};
constexpr HUMAN_VIEW XY_VIEW{
    EXAMPLE_LIFE,
    {ChromosomeModel::XY, AnatomyLabel::OTHER_OR_UNSPECIFIED}
};
constexpr HUMAN_VIEW VAGINA_VIEW{
    EXAMPLE_LIFE,
    {ChromosomeModel::OTHER_OR_UNSPECIFIED, AnatomyLabel::VAGINA}
};
constexpr HUMAN_VIEW PENIS_VIEW{
    EXAMPLE_LIFE,
    {ChromosomeModel::OTHER_OR_UNSPECIFIED, AnatomyLabel::PENIS}
};

static_assert(EXAMPLE_LIFE.is_life());
static_assert(EXAMPLE_LIFE.life_projection());
static_assert(UNLABELED_VIEW.is_human());
static_assert(XX_VIEW.is_human());
static_assert(XY_VIEW.is_human());
static_assert(VAGINA_VIEW.is_human());
static_assert(PENIS_VIEW.is_human());

constexpr FALLACY_GUARD REASONING{};
static_assert(!REASONING.label_is_conclusion());
static_assert(!REASONING.binary_is_exhaustive_without_evidence());
static_assert(!REASONING.sequence_proves_cause());
static_assert(!REASONING.similarity_proves_identity());
static_assert(!REASONING.popularity_proves_truth());
static_assert(!REASONING.authority_alone_proves_claim());
static_assert(!REASONING.missing_evidence_proves_opposite());
static_assert(!REASONING.part_property_proves_whole());
static_assert(!REASONING.whole_property_proves_every_part());
static_assert(!REASONING.necessary_means_sufficient());
static_assert(!REASONING.fallacy_proves_opposite_conclusion());

inline constexpr bool LIFE_HAS_OLD_NEW_PARTITION = false;
inline constexpr bool LABEL_REQUIRED_FOR_HUMAN = false;
inline constexpr bool XX_EQUALS_VAGINA = false;
inline constexpr bool XY_EQUALS_PENIS = false;
inline constexpr bool CHROMOSOMES_DEFINE_IDENTITY = false;
inline constexpr bool ANATOMY_DEFINES_HUMAN_WORTH = false;
inline constexpr bool HUMAN_VARIATION_ALLOWED = true;
inline constexpr bool ERROR_IS_POLICY = false;

} // namespace SWE::HUMAN
