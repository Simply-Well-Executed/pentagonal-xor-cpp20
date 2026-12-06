// SPDX-License-Identifier: 0BSD
#include "../shared/SNEAKYTOOLONGA.hpp"

constexpr bool exercise_sneakytoolonga() noexcept {
    using namespace SNEAKYTOOLONGA;
    constexpr MEMORY_NAT::HANDLE handle{7u,11u,13u,17u};
    constexpr MEMAGON::POINTER source{handle,19u,MEMAGON::GENERATION::GEN2};
    constexpr HEAD head{source,1u};
    constexpr auto c=CYCLE(head);

    return c.same_cycle &&
           c.same_audit &&
           c.same_status &&
           c.differs_only_by_explicit_tpm_step &&
           c.toolonga.explicit_tpm_request &&
           !c.sneaky.explicit_tpm_request &&
           !OBSERVED_PATH_BIAS(c) &&
           !REAL_TPM_BYPASS_IMPLEMENTED &&
           !REAL_TPM_IO_IMPLEMENTED &&
           !IMPLICIT_TPM_ACTIVITY_CAN_BE_INFERRED &&
           !EQUALITY_PROVES_REAL_TPM_EQUIVALENCE &&
           ONE_COMPARISON_PER_CYCLE &&
           !FAILURE_BECOMES_POLICY;
}

static_assert(exercise_sneakytoolonga());
int main(){return exercise_sneakytoolonga()?0:1;}
