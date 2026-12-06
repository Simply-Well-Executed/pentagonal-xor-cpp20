// SPDX-License-Identifier: 0BSD
#pragma once

// INTERPHASE C++20
// EXPLORATORY / LAB
//
// Academic boundary:
// In textbook eukaryotic cell-cycle biology, interphase contains G1, S, and G2.
// DNA replication occurs during S phase. This header preserves that fact.
//
// Project-local adapter:
// GENOTYPIXS / GENETICS and PROTEIN_SHELL are symbolic endpoint/loadout names.
// They do NOT redefine textbook interphase, genome, genotype, or protein biology.

namespace SWE::INTERPHASE {

enum class Phase : unsigned char {
    G1,
    S,
    G2
};

constexpr bool IS_INTERPHASE(Phase p) noexcept {
    return p==Phase::G1 || p==Phase::S || p==Phase::G2;
}

constexpr bool DNA_REPLICATION(Phase p) noexcept {
    return p==Phase::S;
}

template<class GenomeState, class ProteinShell>
struct CELL {
    GenomeState genome;
    ProteinShell protein_shell;
};

template<class GenomeState>
struct GENOTYPIXS {
    GenomeState value;
};

template<class ProteinState>
struct PROTEIN_SHELL {
    ProteinState value;
};

// A deliberately separate template boundary between a genome/genotype-side
// representation and a protein-shell-side representation. No biochemical
// causality is inferred merely from crossing this boundary.
template<class GenotypixState, class ProteinShellState>
struct INTERPHASE {
    GenotypixState genotypixs;
    ProteinShellState protein_shell;
    Phase phase;

    constexpr bool replicating_dna() const noexcept {
        return DNA_REPLICATION(phase);
    }
};

template<class G, class P>
constexpr INTERPHASE<GENOTYPIXS<G>,PROTEIN_SHELL<P>>
BETWEEN(G genome_state, P protein_state, Phase phase) noexcept {
    return {{genome_state},{protein_state},phase};
}

static_assert(IS_INTERPHASE(Phase::G1));
static_assert(IS_INTERPHASE(Phase::S));
static_assert(IS_INTERPHASE(Phase::G2));
static_assert(!DNA_REPLICATION(Phase::G1));
static_assert(DNA_REPLICATION(Phase::S));
static_assert(!DNA_REPLICATION(Phase::G2));

inline constexpr bool GENOTYPIXS_IS_ESTABLISHED_TEXTBOOK_TERM=false;
inline constexpr bool PROTEIN_SHELL_EQUALS_CELL_MEMBRANE=false;
inline constexpr bool TEMPLATE_REDEFINES_TEXTBOOK_INTERPHASE=false;

} // namespace SWE::INTERPHASE
