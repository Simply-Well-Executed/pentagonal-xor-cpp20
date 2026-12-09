// SPDX-License-Identifier: 0BSD
#include "../shared/TOPAZ_NATIVE_CHECKPOINT.hpp"
#include "../shared/TOPAZ_HYDRATION.hpp"
#include "../shared/EMCLIP.hpp"
namespace T=NETWORK_PRIME::INTEGRITY_ROLLUP::GLONASS::CLEO::TOPAZ;
namespace A=T::THAIZARKEEPERS::ACK_CUSTODY;
namespace H=T::HYDRATION;
namespace L=T::LASAGNA;
namespace N=T::THAIZARKEEPERS::NATIVE_TOPAZ;
namespace B=T::BUDGET_CUSTODY;
// No assert macro: Release /DNDEBUG must not suppress test evaluation.
int main() {
    if(!B::fixture())return 1;
    if(!A::fixture())return 2;
    if(!L::fixture())return 3;
    B::OWNER budget;
    L::U32 seed=104;
    if(budget.reset(&seed,1)!=B::STATUS::READY)return 4;
    N::REPORT r=N::save(nullptr,nullptr,0,nullptr,0,nullptr,nullptr,budget);
    if(r.status!=N::STATUS::INVALID||r.acknowledgement!=A::STATUS::PENDING)return 5;
    if(r.durability!=A::EVIDENCE::UNKNOWN||r.provenance!=A::EVIDENCE::UNKNOWN)return 6;
    H::ALLOCATOR unavailable;
    H::OWNER owner(unavailable);
    if(owner.restore(nullptr,0,budget)!=H::STATUS::INVALID||owner.has_checkpoint())return 7;
    if(!GLONASS::EMCLIP::VALIDATION::IDENTITY_FIXTURE())return 8;
    if(!GLONASS::EMCLIP::VALIDATION::BIDI_FIXTURE())return 9;
    return 0;
}
// This target qualifies selected runtime and negative admission fixtures.
// Actual filesystem publication, hydration failure injection, device power
// loss, authenticated bootstrap and full ACK evidence require separate tests.
