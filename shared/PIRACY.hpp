// SPDX-License-Identifier: 0BSD
#pragma once

// PIRACY C++20 branch-archeology model.
//
// PIRACY here is project-local terminology for recovering useful work from
// divergent version-control branches. It does not authorize taking property,
// bypassing licenses, erasing provenance, or deleting source history.
//
// Core rule:
//   inspect -> classify -> preserve provenance -> copy chosen treasure ->
//   validate compatibility -> only then nominate a source branch for pruning.
//
// MOVE != EDIT. COPY != OWNERSHIP. PRUNE_READY != DELETED.
// Failure, incompatibility, or uncertainty produces HOLD/REVIEW, never policy.

namespace PIRACY {

enum class Relation {
    behind_only,
    ahead_only,
    diverged,
    identical
};

enum class Cargo {
    duplicate,
    superseded,
    treasure,
    incompatible,
    evidence,
    unresolved
};

enum class Decision {
    review,
    hold,
    preserve,
    transplant,
    prune_ready
};

struct BranchRecord {
    const char* branch;
    unsigned long long ahead;
    unsigned long long behind;
    Relation relation;
    bool unique_content;
    bool provenance_recorded;
    bool compatible_with_current_policy;
    bool treasure_transplanted;
    bool human_delete_authorized;
};

constexpr bool has_unique_history(const BranchRecord& b) noexcept {
    return b.ahead != 0 || b.unique_content;
}

constexpr Decision classify(const BranchRecord& b, Cargo cargo) noexcept {
    // Deletion is never inferred from absence, age, divergence, or a model.
    if (!b.branch || !b.branch[0] || !b.provenance_recorded)
        return Decision::review;

    const Relation counted_relation = b.ahead != 0
        ? (b.behind != 0 ? Relation::diverged : Relation::ahead_only)
        : (b.behind != 0 ? Relation::behind_only : Relation::identical);
    if (b.relation != counted_relation)
        return Decision::review;

    if (cargo == Cargo::evidence)
        return Decision::preserve;

    if (cargo == Cargo::incompatible)
        return Decision::hold;

    if (cargo == Cargo::treasure) {
        if (!b.compatible_with_current_policy)
            return Decision::hold;
        return b.treasure_transplanted
            ? Decision::preserve
            : Decision::transplant;
    }

    if (cargo == Cargo::unresolved)
        return Decision::review;

    // A branch is only nominated for pruning when its useful cargo is already
    // accounted for and no unique work remains. Actual deletion remains a
    // separate human action.
    if ((cargo == Cargo::duplicate || cargo == Cargo::superseded) &&
        !has_unique_history(b))
        return Decision::prune_ready;

    return Decision::review;
}

// A conservative witness from the 2026-12-04 branch audit.
// feat/editor-minza-cpp20 was observed 0 ahead / 313 behind main.
inline constexpr BranchRecord editor_minza_witness{
    "feat/editor-minza-cpp20",
    0,
    313,
    Relation::behind_only,
    false,
    true,
    true,
    true,
    false
};

// Native Euler was found as unique historical cargo, but its own implementation
// requires __uint128_t and explicitly rejects unsupported compilers including
// MSVC. Under the repository's current MSVC-oriented policy it is HOLD cargo,
// not something to smuggle into the active PR unchanged.
inline constexpr BranchRecord native_euler_witness{
    "feature/native-euler-factorial-20261121",
    47,
    1578,
    Relation::diverged,
    true,
    true,
    false,
    false,
    false
};

static_assert(classify(editor_minza_witness, Cargo::superseded) ==
              Decision::prune_ready);
static_assert(classify(native_euler_witness, Cargo::incompatible) ==
              Decision::hold);

// PIRACY never performs deletion. A prune_ready result is merely an auditable
// recommendation for a later explicit human choice.
constexpr bool may_delete_automatically(Decision) noexcept {
    return false;
}
static_assert(!may_delete_automatically(Decision::prune_ready));

} // namespace PIRACY
