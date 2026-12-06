// SPDX-License-Identifier: 0BSD
#pragma once
#include "NEAT.hpp"
namespace SWE::standardization {
using U=SWE::neat::U;
enum class STATUS : unsigned char { HOLD, REVIEWABLE };
struct COVERAGE {
    U total_files, archive_excluded, unscreened, screened;
    U discovered_claims, reviewed_claims, unresolved_claims;
    bool frozen_inventory_verified, topic_discovery_complete;
};
inline constexpr char INVENTORY_REVISION[]="b4938088f160f24b33699137d2102589072332d4";
inline constexpr COVERAGE INITIAL{1147,36,1111,0,0,0,0,true,false};
constexpr STATUS REVIEW(COVERAGE c) noexcept {
    if(!c.total_files||c.archive_excluded>c.total_files||
       c.unscreened>c.total_files-c.archive_excluded||
       c.screened!=c.total_files-c.archive_excluded-c.unscreened||
       c.reviewed_claims>c.discovered_claims||
       c.unresolved_claims!=c.discovered_claims-c.reviewed_claims)
        return STATUS::HOLD;
    return c.frozen_inventory_verified&&c.topic_discovery_complete&&
           c.screened&&c.discovered_claims&&!c.unscreened&&!c.unresolved_claims
        ?STATUS::REVIEWABLE:STATUS::HOLD;
}
// No aggregate disposition overrides a claim-level review or human rights.
inline constexpr bool RELEASE_AUTHORIZED=false;
static_assert(REVIEW(INITIAL)==STATUS::HOLD);
static_assert(REVIEW({1,0,0,1,1,1,0,true,true})==STATUS::REVIEWABLE);
static_assert(REVIEW({1,0,0,1,0,0,0,true,true})==STATUS::HOLD);
}
