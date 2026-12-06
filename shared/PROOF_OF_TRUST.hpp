// SPDX-License-Identifier: 0BSD
#pragma once
#include "COMMON_LAW.hpp"
#include "GOVERNOR.hpp"
#include "CHROMOTID.hpp"
#include "TIMELINE.hpp"
namespace PROOF_OF_TRUST {
enum class IDENTITY : unsigned char {HUMAN,MACHINE,WORKLOAD,AGENTIC};
enum class EVIDENCE : unsigned char {NULL0,INVALID,VERIFIED};
enum class AUTHORIZATION : unsigned char {RBAC,ABAC,ReBAC,PBAC};
enum class STATUS : unsigned char {HOLD,DENIED,VALID};
using ID=unsigned long long;
struct SCOPE {ID subject{},resource{},operation{},domain{},request{};};
struct PROOF {
    EVIDENCE IDENTITY_PROOF{},AUTHENTICATION{},AUTHORIZATION{},
        CRYPTOGRAPHIC_INTEGRITY{},DELEGATION_SCOPE{},RESOURCE_BINDING{},
        TIME_VALIDITY{},REVOCATION_STATUS{},GOVERNANCE{};
};
struct RECORD {
    SCOPE scope{};
    PROOF proof{};
    TIMELINE::TIME issued{},expires{};
    ID evidence_reference{};
    bool clock_qualified{};
};
constexpr STATUS VALIDATOR(PROOF p) noexcept {
    const EVIDENCE gates[]={p.IDENTITY_PROOF,p.AUTHENTICATION,p.AUTHORIZATION,
        p.CRYPTOGRAPHIC_INTEGRITY,p.DELEGATION_SCOPE,p.RESOURCE_BINDING,
        p.TIME_VALIDITY,p.REVOCATION_STATUS,p.GOVERNANCE};
    for(auto g:gates)if(g==EVIDENCE::INVALID)return STATUS::DENIED;
    for(auto g:gates)if(!COMMON_LAW::ALL([&]() noexcept{return g==EVIDENCE::VERIFIED;}))return STATUS::HOLD;
    return STATUS::VALID;
}
constexpr bool DEFINED(SCOPE s) noexcept {
    return COMMON_LAW::ALL([&]() noexcept{return s.subject&&s.resource&&s.operation&&s.domain&&s.request;});
}
constexpr bool DIFFERENT(SCOPE a,SCOPE b) noexcept {
    return GOVERNOR::JOINER(a.subject,b.subject)||GOVERNOR::JOINER(a.resource,b.resource)||
        GOVERNOR::JOINER(a.operation,b.operation)||GOVERNOR::JOINER(a.domain,b.domain)||
        GOVERNOR::JOINER(a.request,b.request);
}
// Caller supplies authentic, current verifier evidence; this is not a verifier,
// replay cache, revocation service, or capability issuer.
constexpr STATUS QUALIFY(RECORD r,SCOPE requested,TIMELINE::TIME present) noexcept {
    const auto state=VALIDATOR(r.proof);
    if(state==STATUS::DENIED)return state;
    if(!DEFINED(r.scope)||!DEFINED(requested))return STATUS::HOLD;
    if(DIFFERENT(r.scope,requested)||r.issued>r.expires)return STATUS::DENIED;
    if(!r.clock_qualified||!r.evidence_reference)return STATUS::HOLD;
    if(present<r.issued||present>r.expires)return STATUS::DENIED;
    return state;
}
constexpr EVIDENCE CERTIFICATE_EVIDENCE(CHROMOTID::EVIDENCE e) noexcept {
    return e==CHROMOTID::EVIDENCE::VERIFIED?EVIDENCE::VERIFIED:
        e==CHROMOTID::EVIDENCE::INVALID?EVIDENCE::INVALID:EVIDENCE::NULL0;
}
inline constexpr bool UNRESTRICTED_AUTHORITY=false;
}
