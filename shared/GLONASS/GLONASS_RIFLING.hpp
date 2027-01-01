// Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824
// SPDX-License-Identifier: 0BSD
#pragma once

// GLONASS RIFLING R01
// Experimental abstract spatial calculator.
// Not qualified for physical device actuation.
// No standard-library dependencies.

namespace GLONASS::RIFLING {

using I = long long;
using U = unsigned long long;

inline constexpr I LIMIT = 1000000000LL;
inline constexpr bool RELEASE_HOLD = true;

enum class STATUS {
    PASS,
    INVALID,
    CAPACITY,
    CUSTODY_MISMATCH
};

// ============================================================
// 01. PRECISION
// ============================================================

constexpr bool BOUNDED(I value) noexcept {
    return value >= -LIMIT
        && value <= LIMIT;
}

// ============================================================
// 02. RATIONAL PHASE
// ============================================================

struct RATIONAL_PHASE {
    I numerator{};
    I denominator{1};
};

constexpr bool VALID(
    RATIONAL_PHASE phase
) noexcept {
    return BOUNDED(phase.numerator)
        && phase.denominator > 0
        && phase.denominator <= LIMIT;
}

struct PHASE_RESULT {
    unsigned quarter_turns{};
    STATUS status{STATUS::INVALID};
};

constexpr PHASE_RESULT QUARTER_PHASE(
    RATIONAL_PHASE phase
) noexcept {
    if (!VALID(phase))
        return {};

    const I scaled = 4 * phase.numerator;

    // No silent rounding of unsupported angles.
    if (scaled % phase.denominator != 0)
        return {};

    const I quarters =
        scaled / phase.denominator;

    const unsigned normalized =
        static_cast<unsigned>(
            (quarters % 4 + 4) % 4
        );

    return {
        normalized,
        STATUS::PASS
    };
}

// ============================================================
// 03. THREE-DIMENSIONAL COORDINATES
// ============================================================

struct POINT {
    I x{};
    I y{};
    I z{};
};

constexpr bool VALID(POINT point) noexcept {
    return BOUNDED(point.x)
        && BOUNDED(point.y)
        && BOUNDED(point.z);
}

constexpr bool SAME(
    POINT a,
    POINT b
) noexcept {
    return a.x == b.x
        && a.y == b.y
        && a.z == b.z;
}

struct PROJECTION {
    POINT point{};
    STATUS status{STATUS::INVALID};
};

// ============================================================
// 04. JIGGER
// Exact local quarter-turn rotation.
// ============================================================

constexpr PROJECTION JIGGER(
    POINT point,
    unsigned quarter_turns
) noexcept {
    if (!VALID(point))
        return {};

    switch (quarter_turns % 4) {

        case 0:
            return {
                point,
                STATUS::PASS
            };

        case 1:
            return {
                {-point.y, point.x, point.z},
                STATUS::PASS
            };

        case 2:
            return {
                {-point.x, -point.y, point.z},
                STATUS::PASS
            };

        default:
            return {
                {point.y, -point.x, point.z},
                STATUS::PASS
            };
    }
}

constexpr unsigned INVERSE_TURN(
    unsigned quarter_turns
) noexcept {
    return (4 - quarter_turns % 4) % 4;
}

// ============================================================
// 05. RIGGER
// Bounded axial translation.
// ============================================================

constexpr PROJECTION RIGGER(
    POINT point,
    I axial
) noexcept {
    if (!VALID(point) || !BOUNDED(axial))
        return {};

    const POINT candidate{
        point.x,
        point.y,
        point.z + axial
    };

    if (!VALID(candidate))
        return {{}, STATUS::CAPACITY};

    return {
        candidate,
        STATUS::PASS
    };
}

// ============================================================
// 06. SOURCE CUSTODY
// ============================================================

struct CUSTODY {
    U source_id{};
    U geometry_id{};
    U revision{};
    U protocol_id{};
};

constexpr bool VALID(CUSTODY custody) noexcept {
    return custody.source_id != 0
        && custody.geometry_id != 0
        && custody.protocol_id != 0;
}

constexpr bool SAME(
    CUSTODY a,
    CUSTODY b
) noexcept {
    return a.source_id == b.source_id
        && a.geometry_id == b.geometry_id
        && a.revision == b.revision
        && a.protocol_id == b.protocol_id;
}

// ============================================================
// 07. RIFLING OPERATION
// ============================================================

struct OPERATION {
    RATIONAL_PHASE phase{};
    I axial{};
};

constexpr bool VALID(
    OPERATION operation
) noexcept {
    return VALID(operation.phase)
        && BOUNDED(operation.axial)
        && QUARTER_PHASE(operation.phase).status
            == STATUS::PASS;
}

constexpr bool SAME(
    OPERATION a,
    OPERATION b
) noexcept {
    return a.phase.numerator
            == b.phase.numerator
        && a.phase.denominator
            == b.phase.denominator
        && a.axial == b.axial;
}

// ============================================================
// 08. REVERSIBLE STATE
// ============================================================

struct STATE {
    CUSTODY custody{};
    POINT point{};
};

constexpr bool VALID(
    STATE state
) noexcept {
    return VALID(state.custody)
        && VALID(state.point);
}

constexpr bool SAME(
    STATE a,
    STATE b
) noexcept {
    return SAME(a.custody, b.custody)
        && SAME(a.point, b.point);
}

struct WITNESS {
    STATE before{};
    STATE after{};
    OPERATION operation{};
    STATUS status{STATUS::INVALID};
};

// ============================================================
// 09. FORWARD
// No source mutation.
// ============================================================

constexpr WITNESS FORWARD(
    STATE source,
    OPERATION operation
) noexcept {
    if (!VALID(source) || !VALID(operation))
        return {};

    const PHASE_RESULT phase =
        QUARTER_PHASE(operation.phase);

    const PROJECTION rotated =
        JIGGER(
            source.point,
            phase.quarter_turns
        );

    if (rotated.status != STATUS::PASS) {
        WITNESS failure{};
        failure.status = rotated.status;
        return failure;
    }

    const PROJECTION translated =
        RIGGER(
            rotated.point,
            operation.axial
        );

    if (translated.status != STATUS::PASS) {
        WITNESS failure{};
        failure.status = translated.status;
        return failure;
    }

    return {
        source,
        {
            source.custody,
            translated.point
        },
        operation,
        STATUS::PASS
    };
}

// ============================================================
// 10. INTEGRITY
// Recompute against externally supplied source and operation.
// Identifier matching is not cryptographic authentication.
// ============================================================

constexpr STATUS VERIFY(
    const WITNESS& witness,
    STATE source,
    OPERATION expected
) noexcept {
    if (witness.status != STATUS::PASS
        || !VALID(source)
        || !VALID(expected)
        || !VALID(witness.before)
        || !VALID(witness.after)
        || !VALID(witness.operation))
        return STATUS::INVALID;

    if (!SAME(witness.before, source)
        || !SAME(witness.operation, expected))
        return STATUS::CUSTODY_MISMATCH;

    const WITNESS recomputed =
        FORWARD(source, expected);

    if (recomputed.status != STATUS::PASS)
        return recomputed.status;

    if (!SAME(
        recomputed.after,
        witness.after
    ))
        return STATUS::CUSTODY_MISMATCH;

    return STATUS::PASS;
}

// ============================================================
// 11. REVERSE
// Undo translation before undoing rotation.
// Commit only after complete reconciliation.
// ============================================================

constexpr STATUS REVERSE(
    STATE& current,
    const WITNESS& witness,
    STATE source,
    OPERATION expected
) noexcept {
    const STATUS verified =
        VERIFY(witness, source, expected);

    if (verified != STATUS::PASS)
        return verified;

    if (!SAME(current, witness.after))
        return STATUS::CUSTODY_MISMATCH;

    const PROJECTION translated =
        RIGGER(
            current.point,
            -expected.axial
        );

    if (translated.status != STATUS::PASS)
        return translated.status;

    const PHASE_RESULT phase =
        QUARTER_PHASE(expected.phase);

    const PROJECTION rotated =
        JIGGER(
            translated.point,
            INVERSE_TURN(phase.quarter_turns)
        );

    if (rotated.status != STATUS::PASS)
        return rotated.status;

    const STATE candidate{
        current.custody,
        rotated.point
    };

    if (!SAME(candidate, source))
        return STATUS::CUSTODY_MISMATCH;

    current = candidate;

    return STATUS::PASS;
}

// ============================================================
// 12. REGRESSION FIXTURES
// ============================================================

constexpr bool FIXTURES() noexcept {
    bool integrity = true;

    constexpr CUSTODY custody{
        23, 5, 1, 1
    };

    constexpr STATE source{
        custody,
        {2, 3, 4}
    };

    constexpr OPERATION operation{
        {1, 4},
        5
    };

    const WITNESS witness =
        FORWARD(source, operation);

    integrity = integrity
        && witness.status == STATUS::PASS
        && SAME(
            witness.after.point,
            POINT{-3, 2, 9}
        );

    // Exact source recovery.

    STATE current = witness.after;

    integrity = integrity
        && REVERSE(
            current,
            witness,
            source,
            operation
        ) == STATUS::PASS
        && SAME(current, source);

    // Seventeen signed rational-phase fixtures.

    for (I n = -8; n <= 8; ++n) {

        const OPERATION rotation{
            {n, 4},
            -2
        };

        const WITNESS result =
            FORWARD(source, rotation);

        STATE restored = result.after;

        integrity = integrity
            && result.status == STATUS::PASS
            && REVERSE(
                restored,
                result,
                source,
                rotation
            ) == STATUS::PASS
            && SAME(restored, source);
    }

    // Equivalent rational phase representation.

    integrity = integrity
        && QUARTER_PHASE({2, 8}).status
            == STATUS::PASS
        && QUARTER_PHASE({2, 8}).quarter_turns
            == 1;

    // Negative phase.

    integrity = integrity
        && QUARTER_PHASE({-1, 4}).quarter_turns
            == 3;

    // Unsupported angular fraction.

    integrity = integrity
        && FORWARD(
            source,
            {{1, 3}, 0}
        ).status == STATUS::INVALID;

    // Division by zero prevention.

    integrity = integrity
        && FORWARD(
            source,
            {{1, 0}, 0}
        ).status == STATUS::INVALID;

    // Numerator capacity.

    integrity = integrity
        && FORWARD(
            source,
            {{LIMIT + 1, 4}, 0}
        ).status == STATUS::INVALID;

    // Axial coordinate capacity.

    constexpr STATE edge{
        custody,
        {0, 0, LIMIT}
    };

    integrity = integrity
        && FORWARD(
            edge,
            {{0, 1}, 1}
        ).status == STATUS::CAPACITY;

    // Signed integer boundary rejection
    // before any potentially unsafe negation.

    integrity = integrity
        && JIGGER(
            {-9223372036854775807LL - 1, 0, 0},
            2
        ).status == STATUS::INVALID;

    // Modified coordinate witness.

    WITNESS altered = witness;

    altered.after.point.x += 1;

    current = witness.after;

    integrity = integrity
        && REVERSE(
            current,
            altered,
            source,
            operation
        ) == STATUS::CUSTODY_MISMATCH
        && SAME(current, witness.after);

    // Modified rational phase provenance.
    // Same final orientation does not imply same operation.

    altered = witness;
    altered.operation.phase = {5, 4};

    integrity = integrity
        && REVERSE(
            current,
            altered,
            source,
            operation
        ) == STATUS::CUSTODY_MISMATCH
        && SAME(current, witness.after);

    // Modified custody revision.

    altered = witness;
    altered.after.custody.revision += 1;

    integrity = integrity
        && REVERSE(
            current,
            altered,
            source,
            operation
        ) == STATUS::CUSTODY_MISMATCH
        && SAME(current, witness.after);

    // Invalid source identifier.

    constexpr STATE invalid{
        {0, 5, 1, 1},
        {2, 3, 4}
    };

    integrity = integrity
        && FORWARD(
            invalid,
            operation
        ).status == STATUS::INVALID;

    return integrity;
}

static_assert(
    FIXTURES(),
    "GLONASS RIFLING rational-phase custody failure"
);

} // namespace GLONASS::RIFLING
