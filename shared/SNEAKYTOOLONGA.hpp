// SPDX-License-Identifier: 0BSD
#pragma once
#include "MEMAGON.hpp"

// SNEAKYTOOLONGA C++20
//
// Controlled differential reference model. "SNEAKY" means only that this
// lane omits the PROJECT'S EXPLICIT TPM-ATTESTATION REQUEST bit. It does not
// bypass, disable, evade, intercept, emulate, or communicate with a real TPM.
//
// HEAD and TAIL freeze the same MEMAGON source receipt. One comparison is
// emitted per cycle:
//   TOOLONGA       : explicit project TPM-attestation request = true
//   SNEAKYTOOLONGA : explicit project TPM-attestation request = false
//
// Equality of payload/audit witnesses proves only that this pure project model
// kept those fields independent of the explicit request bit. It cannot prove
// whether platform firmware, an OS, a hypervisor, or hardware used a TPM.
namespace SNEAKYTOOLONGA {
using U64=MEMAGON::U64;

enum class LANE : unsigned char { TOOLONGA,SNEAKYTOOLONGA };

struct HEAD final {
    MEMAGON::POINTER source{};
    U64 cycle{};
};

struct TAIL final {
    U64 cycle{};
    U64 audit_digest{};
    MEMAGON::STATUS status{MEMAGON::STATUS::INVALID};
    bool explicit_tpm_request{};
};

struct COMPARISON final {
    HEAD head{};
    TAIL toolonga{};
    TAIL sneaky{};
    bool same_cycle{};
    bool same_audit{};
    bool same_status{};
    bool differs_only_by_explicit_tpm_step{};
};

[[nodiscard]] constexpr TAIL FIRE_ONCE(
    HEAD h,LANE lane) noexcept {
    const bool explicit_tpm=(lane==LANE::TOOLONGA);
    const auto r=MEMAGON::RECLAIM(h.source,true,true,explicit_tpm);
    return {h.cycle,r.audit_digest,r.status,r.tpm_attestation_requested};
}

[[nodiscard]] constexpr COMPARISON CYCLE(HEAD h) noexcept {
    const auto a=FIRE_ONCE(h,LANE::TOOLONGA);
    const auto b=FIRE_ONCE(h,LANE::SNEAKYTOOLONGA);
    const bool same_cycle=a.cycle==b.cycle&&a.cycle==h.cycle;
    const bool same_audit=a.audit_digest==b.audit_digest;
    const bool same_status=a.status==b.status;
    const bool only=same_cycle&&same_audit&&same_status&&
                    a.explicit_tpm_request&&!b.explicit_tpm_request;
    return {h,a,b,same_cycle,same_audit,same_status,only};
}

// Bias-observation boundary: a difference is evidence about this model/path,
// not evidence of intent, fairness, hardware compromise, or real TPM activity.
[[nodiscard]] constexpr bool OBSERVED_PATH_BIAS(COMPARISON c) noexcept {
    return !c.same_audit||!c.same_status;
}

inline constexpr bool REAL_TPM_BYPASS_IMPLEMENTED=false;
inline constexpr bool REAL_TPM_IO_IMPLEMENTED=false;
inline constexpr bool DISABLES_PLATFORM_SECURITY=false;
inline constexpr bool EXPLICIT_TPM_STEP_IS_PROJECT_METADATA=true;
inline constexpr bool IMPLICIT_TPM_ACTIVITY_CAN_BE_INFERRED=false;
inline constexpr bool RANDOMNESS_CAN_BE_INFERRED_FROM_RECLAIMED_BITS=false;
inline constexpr bool ONE_COMPARISON_PER_CYCLE=true;
inline constexpr bool HEAD_TAIL_SOURCE_IDENTITY_REQUIRED=true;
inline constexpr bool EQUALITY_PROVES_REAL_TPM_EQUIVALENCE=false;
inline constexpr bool SECURITY_MEASUREMENT_IS_NOT_SECURITY_PROPERTY=true;
inline constexpr bool FAILURE_BECOMES_POLICY=false;
inline constexpr bool RELEASE_AUTHORIZED=false;

} // namespace SNEAKYTOOLONGA
