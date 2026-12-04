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
