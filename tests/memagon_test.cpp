// SPDX-License-Identifier: 0BSD
#include "../shared/MEMAGON.hpp"

constexpr bool exercise_memagon() noexcept {
    using namespace MEMAGON;
    constexpr MEMORY_NAT::HANDLE h{1u,7u,3u,42u};
    constexpr POINTER p{h,99u,GENERATION::GEN2};

    constexpr MEMORY_BGP::PATH<3> route{{2u,3u,4u},3u};
    if(ROUTE(route,1u,99u)!=STATUS::GATEWAY)return false;

    constexpr MEMORY_BGP::PATH<3> loop{{2u,99u,4u},3u};
    if(ROUTE(loop,1u,99u)!=STATUS::LOOP)return false;

    constexpr auto live=RECLAIM(p,true,false,true);
    if(live.status!=STATUS::LIVE||live.tpm_attestation_requested)return false;

    constexpr auto dead=RECLAIM(p,true,true,true);
    if(dead.status!=STATUS::RECLAIMED)return false;
    if(!dead.owner_destroyed||!dead.nat_withdrawn)return false;
    if(!dead.tpm_attestation_requested)return false;
    if(dead.audit_digest==0u)return false;

    return GATEWAY_OF_LAST_RESORT &&
           !RAW_POINTER_SERIALIZED &&
           !GARBAGE_BYTES_STORED_IN_TPM &&
           !GARBAGE_BYTES_COUNT_AS_ENTROPY &&
           TPM_IS_OPTIONAL_ATTESTATION_BOUNDARY &&
           !TPM_HARDWARE_IO_IMPLEMENTED &&
           !FAILURE_BECOMES_POLICY;
}

static_assert(exercise_memagon());
int main(){return exercise_memagon()?0:1;}
