// SPDX-License-Identifier: 0BSD
#pragma once

// ACCESSIBLE_PUNNET C++20
// Mendelian teaching primitive with explicit provenance and accessibility
// invariants. This does not identify biological parents.

namespace SWE::ACCESSIBLE_PUNNET {

enum class Allele : unsigned char { A, a };
enum class Provenance : unsigned char { known, candidate, unknown };

struct Gamete {
    Allele allele;
    Provenance provenance;
    unsigned source_witness;
};

struct Assortment {
    Gamete left;
    Gamete right;

    constexpr bool homozygous() const noexcept {
        return left.allele==right.allele;
    }
};

struct Four {
    Assortment cell[4];
};

constexpr Four CROSS(
    Gamete a1, Gamete a2,
    Gamete b1, Gamete b2) noexcept {
    return {{
        {a1,b1}, {a1,b2},
        {a2,b1}, {a2,b2}
    }};
}

struct AccessibilityContract {
    bool text_equivalent;
    bool keyboard_route;
    bool no_color_only_meaning;
    bool no_audio_dependency;
    bool no_pointer_only_operation;
    bool no_timed_selection;
    bool no_gaze_as_consent;

    constexpr bool source_requirements_present() const noexcept {
        return text_equivalent &&
               keyboard_route &&
               no_color_only_meaning &&
               no_audio_dependency &&
               no_pointer_only_operation &&
               no_timed_selection &&
               no_gaze_as_consent;
    }
};

constexpr AccessibilityContract ACCESS{
    true,true,true,true,true,true,true
};
static_assert(ACCESS.source_requirements_present());

constexpr Gamete OVUM_A{Allele::A,Provenance::known,1u};
constexpr Gamete OVUM_a{Allele::a,Provenance::known,1u};
constexpr Gamete SPERM_A{Allele::A,Provenance::candidate,2u};
constexpr Gamete SPERM_a{Allele::a,Provenance::candidate,2u};
constexpr Four EXAMPLE=CROSS(OVUM_A,OVUM_a,SPERM_A,SPERM_a);

static_assert(EXAMPLE.cell[0].homozygous());
static_assert(!EXAMPLE.cell[1].homozygous());
static_assert(!EXAMPLE.cell[2].homozygous());
static_assert(EXAMPLE.cell[3].homozygous());

// Candidate-source scenarios stay separate. The teaching model never
// synthesizes several candidate sperm sources into one genetic contributor.
constexpr bool PUNNET_PROBABILITY_PROVES_PARENTAGE=false;
constexpr bool CANDIDATE_EQUALS_KNOWN=false;
constexpr bool UNKNOWN_MAY_BE_GUESSED=false;
constexpr bool MULTIPLE_SPERM_SOURCES_BLEND_GENOMES=false;
constexpr bool ASSORTMENT_ERASES_PROVENANCE=false;
constexpr bool ACCESSIBILITY_IS_COSMETIC=false;
constexpr bool SOURCE_INSPECTION_EQUALS_CONFORMANCE_CERTIFICATION=false;

} // namespace SWE::ACCESSIBLE_PUNNET
