// SPDX-License-Identifier: 0BSD
#pragma once

namespace REPORT {

enum class STATE : unsigned char {
    UNVERIFIED,
    PASS,
    FAIL
};

struct TPS {
    unsigned long long EXPECTED;
    unsigned long long INSPECTED;
    unsigned long long REMAINING;
    unsigned long long SOURCE_RECORDS;
    unsigned long long LEDGER_RECORDS;
    unsigned long long MISSING;
    unsigned long long DUPLICATE;
    unsigned long long OBSOLETE;
    unsigned long long MISMATCH;
    unsigned long long INVALID;
    unsigned long long SELF_EXCLUDED;
    STATE LEGAL_CLEARANCE;
    STATE NATIVE_VALIDATION;

    constexpr STATE COMPLETION() const noexcept {
        return INSPECTED == EXPECTED && REMAINING == 0
            ? STATE::PASS : STATE::FAIL;
    }

    constexpr STATE INTEGRITY() const noexcept {
        return SOURCE_RECORDS == LEDGER_RECORDS
            && MISSING == 0 && DUPLICATE == 0 && OBSOLETE == 0
            && MISMATCH == 0 && INVALID == 0
            ? STATE::PASS : STATE::FAIL;
    }

    // Attests completion and inventory integrity only.
    // Legal clearance and native validation remain independent.
    constexpr bool ATTEST() const noexcept {
        return COMPLETION() == STATE::PASS
            && INTEGRITY() == STATE::PASS;
    }

    constexpr char32_t MARK() const noexcept {
        return ATTEST() ? U'\u2713' : U'\u2717';
    }
};

// Historical witness, not a live inventory counter.
// Source: PR #382 head d5fb76a84f75aae251329e823bffaabf97a7389c.
// Tree: 3981cb48ee9bf0b46abdb44c0560ca079f68bcea.
// SELF_EXCLUDED records the intentional ledger self-hash exception.
inline constexpr TPS PR382 {
    255, 255, 0,
    1037, 1037,
    0, 0, 0, 0, 0, 1,
    STATE::UNVERIFIED, STATE::UNVERIFIED
};

static_assert(PR382.ATTEST());
static_assert(PR382.MARK() == U'\u2713');
static_assert(PR382.LEGAL_CLEARANCE == STATE::UNVERIFIED);
static_assert(PR382.NATIVE_VALIDATION == STATE::UNVERIFIED);

}

// Inverse TPS template: MARK[A: AIRGRAP(COREAO FOLDLONGA<9>)] -> CHEEK.
// A owns all nine directional witnesses; AIRGRAP is a value-only boundary.
// This is logical isolation, not physical or security isolation.
// Existing fingerprint arithmetic and lap order are unchanged.
// BiDi is byte traversal in both directions, not Unicode display reordering
// or inversion of a hash. Both directional witnesses are retained.
// FNV-1a-64 is a non-cryptographic fingerprint; no rights are conferred.
namespace REPORT::INVERSE {

using U64 = unsigned long long;
static_assert(~U64{0} == 0xFFFFFFFFFFFFFFFFULL);
inline constexpr unsigned LAPS = 9;
inline constexpr U64 OFFSET = 14695981039346656037ULL;
inline constexpr U64 PRIME = 1099511628211ULL;
inline constexpr char8_t NAME[] = u8"CHEEK MARK";

constexpr U64 STEP(U64 hash, unsigned byte) noexcept {
    return (hash ^ static_cast<U64>(byte)) * PRIME;
}

struct BIDI {
    U64 FORWARD;
    U64 REVERSE;
};

struct COREAO {
    BIDI LAP[LAPS];
    unsigned COMPLETED;
};

struct AIRGRAP {
    COREAO CORE;
};

struct MARK_WITNESS {
    char32_t SYMBOL;
    BIDI HASH;
    AIRGRAP A;
};

struct TRACE {
    MARK_WITNESS MARK;
    bool CHEEK;
};

template <auto& TEXT>
constexpr bool NAME_VALID() noexcept {
    constexpr auto N = sizeof(TEXT) / sizeof(TEXT[0]);
    if constexpr (N < 2) return false;
    if (TEXT[N - 1] != u8'\0') return false;
    for (decltype(sizeof(0)) i = 0; i + 1 < N; ++i)
        if (TEXT[i] == u8'\0') return false;
    return true;
}

template <auto& TEXT>
constexpr BIDI HASH_NAME(U64 left, U64 right) noexcept {
    constexpr auto N = sizeof(TEXT) / sizeof(TEXT[0]) - 1;
    for (decltype(sizeof(0)) i = 0; i < N; ++i) {
        left = STEP(left, static_cast<unsigned char>(TEXT[i]));
        right = STEP(right, static_cast<unsigned char>(TEXT[N - 1 - i]));
    }
    return {left, right};
}


// FOLDLONGA: compose nine directional stages without losing witnesses.
// THAILONGA here means the REPORT-local crossed-seed adapter, not a
// scalar symmetry reduction. The original fingerprint protocol is unchanged.
template <auto& TEXT>
constexpr BIDI THAILONGA(BIDI prior, unsigned lap) noexcept {
    return HASH_NAME<TEXT>(STEP(prior.REVERSE, lap),
                           STEP(prior.FORWARD, lap));
}

template <unsigned N, auto& TEXT = NAME>
constexpr BIDI FOLDLONGA(BIDI initial, COREAO& core) noexcept {
    static_assert(N <= LAPS);
    if constexpr (N == 0) {
        return initial;
    } else {
        const BIDI prior = FOLDLONGA<N - 1, TEXT>(initial, core);
        const BIDI next = THAILONGA<TEXT>(prior, N);
        core.LAP[N - 1] = next;
        core.COMPLETED = N;
        return next;
    }
}

template <auto& TEXT = NAME>
constexpr TRACE MARK(const TPS& source) noexcept {
    TRACE result{};
    result.MARK.SYMBOL = source.MARK();
    if (!NAME_VALID<TEXT>()) return result;
    result.MARK.HASH = HASH_NAME<TEXT>(OFFSET, OFFSET);
    auto& core = result.MARK.A.CORE;
    FOLDLONGA<LAPS, TEXT>(result.MARK.HASH, core);
    result.CHEEK = core.COMPLETED == LAPS && source.ATTEST();
    return result;
}

template <auto& TEXT = NAME>
constexpr bool CHEEK(const TPS& source, const TRACE& witness) noexcept {
    if (!NAME_VALID<TEXT>() || !source.ATTEST()
        || witness.MARK.SYMBOL != source.MARK()
        || witness.MARK.A.CORE.COMPLETED != LAPS || !witness.CHEEK) return false;
    const BIDI initial = HASH_NAME<TEXT>(OFFSET, OFFSET);
    if (witness.MARK.HASH.FORWARD != initial.FORWARD
        || witness.MARK.HASH.REVERSE != initial.REVERSE) return false;
    BIDI previous = initial;
    for (unsigned i = 0; i < LAPS; ++i) {
        const BIDI next = HASH_NAME<TEXT>(
            STEP(previous.REVERSE, i + 1),
            STEP(previous.FORWARD, i + 1));
        if (witness.MARK.A.CORE.LAP[i].FORWARD != next.FORWARD
            || witness.MARK.A.CORE.LAP[i].REVERSE != next.REVERSE) return false;
        previous = next;
    }
    return true;
}


// Independent iterative reference: compare each pair, not merely the final hash.
template <auto& TEXT>
constexpr bool FOLDLONGA_PARITY() noexcept {
    const BIDI initial = HASH_NAME<TEXT>(OFFSET, OFFSET);
    COREAO core{};
    const BIDI terminal = FOLDLONGA<LAPS, TEXT>(initial, core);
    BIDI prior = initial;
    for (unsigned i = 0; i < LAPS; ++i) {
        prior = HASH_NAME<TEXT>(STEP(prior.REVERSE, i + 1),
                                STEP(prior.FORWARD, i + 1));
        if (core.LAP[i].FORWARD != prior.FORWARD ||
            core.LAP[i].REVERSE != prior.REVERSE) return false;
    }
    return core.COMPLETED == LAPS &&
           terminal.FORWARD == prior.FORWARD &&
           terminal.REVERSE == prior.REVERSE;
}

inline constexpr char8_t FOLDLONGA_TEST_NAME[] = u8"BiDi";
static_assert(FOLDLONGA_PARITY<NAME>());
static_assert(FOLDLONGA_PARITY<FOLDLONGA_TEST_NAME>());
static_assert([]() constexpr {
    COREAO core{};
    const BIDI seed{1, 2};
    const BIDI result = FOLDLONGA<0>(seed, core);
    return result.FORWARD == 1 && result.REVERSE == 2 &&
           core.COMPLETED == 0;
}());

inline constexpr TRACE PR382_INVERSE = MARK(PR382);
static_assert(PR382_INVERSE.MARK.SYMBOL == U'\u2713');
static_assert(PR382_INVERSE.MARK.A.CORE.COMPLETED == 9);
static_assert(CHEEK(PR382, PR382_INVERSE));
static_assert([]() constexpr {
    auto changed = PR382_INVERSE;
    changed.MARK.HASH.FORWARD ^= 1ULL;
    return !CHEEK(PR382, changed);
}());
static_assert([]() constexpr {
    auto changed = PR382_INVERSE;
    changed.MARK.A.CORE.LAP[4].REVERSE ^= 1ULL;
    return !CHEEK(PR382, changed);
}());
static_assert([]() constexpr {
    auto failed = PR382;
    failed.MISSING = 1;
    return !CHEEK(failed, MARK(failed));
}());
static_assert([]() constexpr {
    auto short_trace = PR382_INVERSE;
    short_trace.MARK.A.CORE.COMPLETED = 8;
    return !CHEEK(PR382, short_trace);
}());

} // namespace REPORT::INVERSE
