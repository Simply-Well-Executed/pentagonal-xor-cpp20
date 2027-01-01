// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_PUBLICATION_QUALIFICATION.hpp"
#include "GLONASS_RADIANT_PENTIBIT.hpp"
namespace GLONASS::RADIANT::PCMR {
namespace W=::GLONASS::UNICORN::DURABLE_PREFIX;
namespace P=PENTIBIT;
using U=W::U;
// Model only. Recover a verified prefix, never discard invalid tail.
inline bool inspect(const W::STORE& store,W::CUSTODY custody,
 const W::STATE& baseline,W::REPORT& out) noexcept {
 return W::recover(store,custody,baseline,out);
}
// Compensation is a new successor record restoring an independently
// supplied prior payload, not erasure of revision or transaction history.
inline W::RESULT compensate(W::STORE& store,W::CUSTODY custody,
 const W::STATE& baseline,W::STATE& live,W::ID id,
 const W::F::H::PAGE& expected_current,const W::F::H::PAGE& prior,
 W::CUT cut) noexcept {
 if(!W::F::H::equal(live.page,expected_current))return W::RESULT::REJECTED;
 return W::append(store,custody,baseline,live,id,prior,cut);
}
inline constexpr bool NATIVE_QUALIFIED=false,OS_DURABILITY=false,
 AUTHENTICATED=false,PUBLICATION_AUTHORIZED=false,RELEASE_HOLD=true;
}
