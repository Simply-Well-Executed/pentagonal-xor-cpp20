// SPDX-License-Identifier: 0BSD
#pragma once

// ARCHEAOLOGY C++20
// Repository evidence excavation without semantic flattening.
//
// This model was derived from the repository-wide second/third-pass review.
// It does not claim that similarly named project concepts are identical.
// CURRENT source outranks this derived index. Archive/Retired material is
// historical evidence and is never silently promoted back into CURRENT.

namespace ARCHEAOLOGY {

enum class Layer : unsigned {
    CURRENT,
    HISTORICAL,
    EXPLORATORY,
    NEEDS_REVIEW
};

enum class Relation : unsigned {
    DISTINCT,
    PRECEDES,
    FOLLOWS,
    REFERENCES,
    RECONCILES,
    PRESERVES
};

struct Leaf {
    const char* path;
    const char* symbol;
    Layer layer;
};

struct Edge {
    unsigned left;
    unsigned right;
    Relation relation;
};

// Active leaves located during repository excavation.
inline constexpr Leaf LEAVES[] = {
    {"shared/coreao.hpp", "swe::coreao::inspect", Layer::CURRENT},
    {"shared/physics_lab_formulium.hpp",
     "SILVERHAND_JUSTICE::COREAO", Layer::CURRENT},
    {"docs/COREAO_STANDARDIZER.md", "COREAO STANDARDIZER/1", Layer::EXPLORATORY},
    {"docs/COREAO_365_CROSS_MERGE_SORT.md", "COREAO-365", Layer::EXPLORATORY},
    {"ci/OPENBSD_SERIAL_COREAO.tsv", "YIN->YANG->COREAO", Layer::CURRENT},
    {"shared/FLYORFLEE.hpp", "TING/TANG/PING/PONG/YING/YAN", Layer::CURRENT},
    {"shared/FLYORFLEE.hpp", "TONG closure checkpoint", Layer::CURRENT},
    {"shared/FLYORFLEE.hpp", "FLIP/FLOP reversible XOR", Layer::CURRENT},
    {"shared/alonz_acorn_tree.hpp", "ALONZ ACORN->TREE", Layer::CURRENT},
    {".wiki/ALONZ-and-METALOGRI.md", "ARIARI bounded alphabet",
     Layer::EXPLORATORY},
    {"docs/ALONZ_ENVELOPE_STAGE06_V1.md", "ALONZ stage-06 evidence",
     Layer::CURRENT},
    {"docs/MINZA_NINZA_PING_TOPOLOGY_DESIGN.md",
     "MINZA->NINZA->PING topology", Layer::CURRENT},
    {"docs/TOOLONG_FAMILY_PING.md", "TALON-separated PING",
     Layer::EXPLORATORY}
};

inline constexpr unsigned LEAF_COUNT =
    static_cast<unsigned>(sizeof(LEAVES) / sizeof(LEAVES[0]));

// Relations encode provenance/order only. They do not make the endpoints equal.
inline constexpr Edge EDGES[] = {
    {0, 1, Relation::DISTINCT},
    {1, 2, Relation::REFERENCES},
    {3, 4, Relation::REFERENCES},
    {5, 6, Relation::PRECEDES},
    {5, 7, Relation::DISTINCT},
    {8, 9, Relation::DISTINCT},
    {9, 10, Relation::DISTINCT},
    {11, 12, Relation::REFERENCES},
    {4, 3, Relation::PRESERVES}
};

inline constexpr unsigned EDGE_COUNT =
    static_cast<unsigned>(sizeof(EDGES) / sizeof(EDGES[0]));

constexpr bool valid_leaf(unsigned i) noexcept {
    return i < LEAF_COUNT && LEAVES[i].path != nullptr &&
           LEAVES[i].symbol != nullptr;
}

constexpr bool valid_edge(const Edge& e) noexcept {
    return valid_leaf(e.left) && valid_leaf(e.right) && e.left != e.right;
}

constexpr bool audit() noexcept {
    if (LEAF_COUNT == 0 || EDGE_COUNT == 0) return false;
    for (unsigned i = 0; i < LEAF_COUNT; ++i)
        if (!valid_leaf(i)) return false;
    for (unsigned i = 0; i < EDGE_COUNT; ++i)
        if (!valid_edge(EDGES[i])) return false;
    return true;
}

static_assert(audit());

// ARCHEAOLOGY invariants:
// 1. Similar spelling never establishes semantic identity.
// 2. A path/symbol record is a pointer to source, not replacement authority.
// 3. TING..YAN are six configurations; TONG is closure, not configuration #7.
// 4. YIN and YANG remain independently inspectable before COREAO reconciliation.
// 5. ALONZ contracts remain separate unless an explicit adapter proves a bridge.
// 6. PING is context-specific: topology, byte permutation, transport qualification,
//    and FLYORFLEE configuration labels must not be silently conflated.
// 7. Missing evidence produces NEEDS_REVIEW/HOLD, never invented behavior.
// 8. Archive/history may explain lineage but does not overwrite CURRENT source.

}
