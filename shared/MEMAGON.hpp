// SPDX-License-Identifier: 0BSD
#pragma once
#include "MEMORY_BGP.hpp"

// MEMAGON C++20
//
// Project-local reclamation gateway layered over MEMORY_NAT / MEMORY_BGP.
// Inspired by generational GC topology, but this header does not replace an
// allocator, discover reachability, erase memory, call a TPM, or implement BGP.
//
// A dead object's scoped MEMORY_NAT handle is routed to one logical gateway of
// last resort. Reclamation is explicit: the owner still performs destruction
// and WITHDRAW(). MEMAGON preserves an audit witness; it never serializes or
// hashes a raw pointer.
//
// A real TPM, when integrated by a platform adapter, is an optional attestation
// boundary only. Reclaimed bytes are NOT TPM NV storage and are NOT credited as
// entropy. TPM RNG/PCR operations remain outside this pure constexpr model.
namespace MEMAGON {
using U64=MEMORY_NAT::U64;

enum class GENERATION : unsigned char { GEN0,GEN1,GEN2 };
enum class STATUS : unsigned char {
    INVALID, LOOP, LIVE, GATEWAY, RECLAIMED
};

struct POINTER final {
    MEMORY_NAT::HANDLE source{};
    U64 gateway_realm{};
    GENERATION generation{GENERATION::GEN0};
};

struct RECEIPT final {
    POINTER pointer{};
    U64 audit_digest{};
    STATUS status{STATUS::INVALID};
    bool owner_destroyed{};
    bool nat_withdrawn{};
    bool tpm_attestation_requested{};
};

// Non-cryptographic project audit mixer. This is provenance, not entropy.
[[nodiscard]] constexpr U64 MIX(U64 h,U64 x) noexcept {
    h^=x+0x9e3779b97f4a7c15ULL+(h<<6u)+(h>>2u);
    return h;
}

[[nodiscard]] constexpr U64 AUDIT(POINTER p) noexcept {
    U64 h=0xcbf29ce484222325ULL;
    h=MIX(h,p.source.realm);
    h=MIX(h,p.source.epoch);
    h=MIX(h,p.source.generation);
    h=MIX(h,static_cast<U64>(p.source.slot));
    h=MIX(h,p.gateway_realm);
    h=MIX(h,static_cast<U64>(p.generation));
    return h;
}

template<unsigned N>
[[nodiscard]] constexpr STATUS ROUTE(
    MEMORY_BGP::PATH<N> path,U64 local,U64 gateway) noexcept {
    if(!local||!gateway||!path.count||path.count>N)return STATUS::INVALID;
    for(unsigned i=0u;i<path.count;++i) {
        if(!path.realm[i])return STATUS::INVALID;
        if(path.realm[i]==local||path.realm[i]==gateway)return STATUS::LOOP;
        for(unsigned j=0u;j<i;++j)
            if(path.realm[i]==path.realm[j])return STATUS::LOOP;
    }
    return STATUS::GATEWAY;
}

[[nodiscard]] constexpr RECEIPT RECLAIM(
    POINTER p,bool owner_destroyed,bool nat_withdrawn,
    bool request_tpm_attestation=false) noexcept {
    if(!p.source.realm||!p.source.epoch||!p.source.generation||
       !p.gateway_realm)return {p,0u,STATUS::INVALID,false,false,false};
    if(!owner_destroyed||!nat_withdrawn)
        return {p,AUDIT(p),STATUS::LIVE,owner_destroyed,nat_withdrawn,false};
    return {p,AUDIT(p),STATUS::RECLAIMED,true,true,request_tpm_attestation};
}

inline constexpr bool GATEWAY_OF_LAST_RESORT=true;
inline constexpr bool RECLAMATION_REQUIRES_OWNER_DESTRUCTION=true;
inline constexpr bool RECLAMATION_REQUIRES_NAT_WITHDRAWAL=true;
inline constexpr bool RAW_POINTER_SERIALIZED=false;
inline constexpr bool GARBAGE_BYTES_STORED_IN_TPM=false;
inline constexpr bool GARBAGE_BYTES_COUNT_AS_ENTROPY=false;
inline constexpr bool TPM_IS_OPTIONAL_ATTESTATION_BOUNDARY=true;
inline constexpr bool TPM_HARDWARE_IO_IMPLEMENTED=false;
inline constexpr bool BGP_NETWORK_PROTOCOL_IMPLEMENTED=false;
inline constexpr bool AUTOMATIC_REACHABILITY_DISCOVERY_IMPLEMENTED=false;
inline constexpr bool FAILURE_BECOMES_POLICY=false;
inline constexpr bool RELEASE_AUTHORIZED=false;

} // namespace MEMAGON
